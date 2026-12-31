#!/usr/bin/env bash
# .github/ci/setup-tools.sh TOOLS_DIR
#
# Gets what scripts/test.sh needs onto a GitHub-hosted Ubuntu 26.04 runner, from the pins in pins.env and in scripts/, and
# writes TOOLS_DIR/env.sh for the next step to source. Whatever isn't as it's pinned stops it, also when it's from the cache.
# So does what would make the tests skip something without a word: that's no pass.
#
# NPKCEE_CI_SKIP_APT=1 is for a trial on one's own machine, without root. It fetches and checks the packages but installs
# none, and what's there already has to be of the same versions.
set -euo pipefail

T="$(mkdir -p "$1" && cd "$1" && pwd)"
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$HERE/../.."
# shellcheck source=pins.env
source "$HERE/pins.env"
SKIP_APT="${NPKCEE_CI_SKIP_APT:-0}"

say() { echo "[setup, $SECONDS s] $*"; }
die() { echo "[setup] error: $*" >&2; exit 1; }
sha_of() { sha256sum "$1" | cut -d' ' -f1; }
check_sha() { # FILE SHA256
    local got
    got="$(sha_of "$1")"
    [[ "$got" == "$2" ]] || die "$1: its sha256 is $got and not $2"
}
fetch() { # PATH FILE SHA256: from the first mirror that has it, unless a good copy is there
    local from
    if [[ -f "$2" && "$(sha_of "$2")" == "$3" ]]; then return 0; fi
    rm -f "$2" "$2.part"
    for from in $UBUNTU_MIRRORS; do
        if curl -fsSL --retry 3 --connect-timeout 15 -o "$2.part" "$from/$1"; then break; fi
    done
    [[ -f "$2.part" ]] || die "no mirror has $1"
    check_sha "$2.part" "$3"
    mv "$2.part" "$2"
}
unchanged() { # DIRECTORY: a checkout whose files are its commit's
    [[ -d "$1/.git" ]] || die "$1 is no checkout"
    [[ -z "$(git -C "$1" status --porcelain)" ]] || die "$1 has other files than its commit"
}

# 1. LLVM, lld, Clang, gdb and musl
mkdir -p "$T/debs"
debs=()
while read -r sha path; do
    [[ -n "$sha" ]] || continue
    fetch "$path" "$T/debs/${path##*/}" "$sha"
    debs+=("$T/debs/${path##*/}")
done <<< "$DEBS"
say "${#debs[@]} packages fetched and checked"
if [[ "$SKIP_APT" != 1 ]]; then
    sudo apt-get update -qq
    # Clang is on the image already: what's in the checked packages takes its place, also if the image's is newer.
    sudo apt-get install -y -qq --no-install-recommends --reinstall --allow-downgrades "${debs[@]}" > /dev/null
    [[ -f /usr/lib/x86_64-linux-musl/crti.o ]] || die "musl isn't there, and tests/command.py would skip it"
    # What -m32 needs is as old or new as the image's GCC, which gets updates too.
    sudo apt-get install -y -qq --no-install-recommends gcc-multilib > /dev/null
    say "installed"
fi
for tool in opt-20 llc-20 llvm-mc-20 llvm-dwarfdump-20 llvm-objcopy-20 ld.lld-20 clang-20; do
    [[ "$("$tool" --version)" == *" $LLVM_VERSION"* ]] || die "$tool isn't of LLVM $LLVM_VERSION"
done
[[ "$(gdb --version)" == *" $GDB_VERSION"* ]] || die "gdb isn't $GDB_VERSION"
[[ "$(gcc -dumpversion)" == "$GCC_MAJOR" ]] || die "gcc is version $(gcc -dumpversion) and not $GCC_MAJOR: the image has changed"
dpkg-query -W -f '    ${Package} ${Version}\n' clang-20 llvm-20 lld-20 gdb gcc-15 libc6-dev binutils linux-libc-dev tzdata python3
echo "    gcc compiles for $(gcc -Q --help=target | awk '$1 == "-march=" { print $2 }')"

if [[ "$SKIP_APT" != 1 ]]; then
    printf '#include <stdio.h>\nint main(void) { puts("-m32 works"); }\n' > "$T/low.c"
    gcc -m32 "$T/low.c" -o "$T/low" && [[ "$("$T/low")" == "-m32 works" ]] || die "gcc can't make a program with -m32, and the tests for that would be skipped"
fi

# 2. A user namespace, in which tests/command.py makes a small disk and fills it. Ubuntu lets no program do that at first.
if ! unshare -Urm mount -t tmpfs none /mnt 2> /dev/null && [[ "$SKIP_APT" != 1 ]]; then
    sudo sysctl -q -w kernel.apparmor_restrict_unprivileged_userns=0
fi
unshare -Urm mount -t tmpfs none /mnt || die "there's no mounting in a user namespace, and tests/command.py would skip its full disks"

# 3. The Nitpick compiler, by the repository's own script: from the cache, or built from source in about two minutes
pin() { sed -n "s/^$1=//p" scripts/common.sh; }
scripts/toolchain.sh
[[ "$(git -C .nitpick rev-parse HEAD)" == "$(pin NITPICK_COMMIT)" ]] || die ".nitpick isn't at $(pin NITPICK_COMMIT)"
unchanged .nitpick
check_sha .nitpick/build/npkc.ll "$(pin NITPICK_IR_SHA256)"
check_sha .nitpick/build/npkc "$NPKC_SHA256"
check_sha .nitpick/build/npkc.fast "$NPKC_FAST_SHA256"
check_sha .nitpick/build/npkrt.o "$NPKRT_O_SHA256"
# The cache can do without what only the build of the compiler needed. (A link leads to somebody's own checkout.)
[[ -L .nitpick ]] || rm -f .nitpick/build/builder .nitpick/build/builder.o .nitpick/build/npkc.o
say "the Nitpick compiler is the pinned one: $(pin NITPICK_COMMIT)"

# 4. The test suites, at the commits that the repository's own script has
scripts/suites.sh
for suite in build/suites/*/; do
    [[ "$suite" == */freedoom/ ]] || unchanged "$suite"         # a package's file, for a test that isn't run here
done
say "the test suites are at their commits"

# 5. z3 for the proofs, in a fresh venv
rm -rf "$T/venv"
python3 -m venv "$T/venv"
"$T/venv/bin/pip" install -q --disable-pip-version-check --no-deps --only-binary=:all: --require-hashes -r "$HERE/requirements.txt"
"$T/venv/bin/python3" -c 'import z3; print("    z3", z3.get_version_string())'

echo "export PATH=\"$T/venv/bin:\$PATH\"" > "$T/env.sh"
say "ready: source $T/env.sh"
