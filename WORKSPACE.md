# Workspace

What npkcee is built with, and what was found out about building it.

## Pins

| | |
|---|---|
| Nitpick | commit `2165e9add77dfcb881ee70b976468a9aaa153e56` of [alternative-intelligence-cp/nitpick](https://github.com/alternative-intelligence-cp/nitpick) |
| its `build/npkc.ll` | sha256 `820ee6253cfe4bed2972d26ae8a7d919dcf63b08515a592924347f57cb56213b`, checked by `scripts/toolchain.sh` |
| its `build/npkc` | sha256 starts `3bb3aa68c437f421`, the same as in [SEED_RESULTS.md](research/round2/reviews/SEED_RESULTS.md) |
| its `build/npkc.fast` | the same `npkc.ll`, optimized by `opt -O2` and `llc -O2`: sha256 starts `bc0bda86aba5a435` |
| LLVM | 20.1.8 (`llc`, `opt`, `ld.lld`) |
| Z3 | 4.16.0, for the proofs only |

`scripts/toolchain.sh` fetches and builds the compiler into `.nitpick/`, about two minutes, once. `build/npkc` is what Nitpick's own build makes, without any optimization. `build/npkc.fast` is the same IR with it, and reads npkcee in 21 seconds where the other one takes 110. Both write the same, to the byte: that was tried on npkcee. The libraries npkcee uses (`nio`, `nfs`, `nproc`) are read from there, at the same commit, so there are no copies of them here. An upgrade of the pin is a commit of its own, with every gate run again.

The CI on GitHub reads the commit from the same place as `scripts/toolchain.sh`. Its own pins are in [.github/ci/pins.env](.github/ci/pins.env): the sha256 of `npkc`, of `npkc.fast`, of `npkrt.o` and of each package it installs. The first three change with the commit, and as long as they don't fit, the CI stops before it builds npkcee.

## npkg can't build npkcee yet

Tried on the seed on 2026-12-25, with `npkg` built from the pinned commit:

- With no `nitpick.lock` it stops, and `npkg update` won't write one ("there is nothing to resolve in a single-repository world"). An empty lock made by hand gets past that.
- Then `build`, `test`, `verify` and `verify --record` all stop with "runtime/npkrt.ll could not be read for the allowlist". `npkg` expects to stand in Nitpick's own tree.

So `scripts/build.sh` is the build of record, and there's no `nitpick.toml`. The plan's `--elide` build (Stage 5) needs a file that only `npkg verify --record` writes, so it needs another way, or a change to Nitpick.
