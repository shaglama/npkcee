#!/usr/bin/env python3
"""Writes src/pp/normal_tables.npk from what Python knows of Unicode: what it takes to say whether a name is in its normal form, NFC."""
import os, unicodedata

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EVERY = [c for c in range(128, 0x110000) if not 0xD800 <= c < 0xE000]

def ranges(of):
    """[first, last, class] of the characters next to each other for which `of` has the same to say."""
    found = []
    for c in EVERY:
        k = of(chr(c))
        if not k: continue
        if found and found[-1][1] == c - 1 and found[-1][2] == k: found[-1][1] = c
        else: found.append([c, c, k])
    return found

never = "".join(f"{a:05x}{b:05x}" for a, b, _ in ranges(lambda c: not unicodedata.is_normalized("NFC", c)))
classes = "".join(f"{a:05x}{b:05x}{k:02x}" for a, b, k in ranges(unicodedata.combining))
pairs = []
for c in EVERY:
    parts = unicodedata.decomposition(chr(c)).split()
    if len(parts) == 2 and parts[0][0] != "<" and not 0xAC00 <= c <= 0xD7A3 and unicodedata.is_normalized("NFC", chr(c)): pairs.append((int(parts[0], 16), int(parts[1], 16)))
pairs = "".join(f"{a:05x}{b:05x}" for a, b in sorted(pairs))

def table(name, text, size, says):
    wide = 140 // size * size
    lines = [text[i:i + wide] for i in range(0, len(text), wide)]
    return f"// {says}\npub fixed int64:{name}_IN_LINE = {wide // size}i64;\npub fixed int64:{name}_COUNT = {len(text) // size}i64;\npub fixed string[{len(lines)}]:{name} = [\n" + ",\n".join(f'    "{l}"' for l in lines) + " ];\n"

with open(ROOT + "/src/pp/normal_tables.npk", "w") as f:
    f.write(f"// Written by scripts/normal_tables.py, from Unicode {unicodedata.unidata_version}. All numbers are hexadecimal, and the entries are in order.\n\nmod:normal_tables;\n\n"
        + table("NEVER", never, 10, "Characters that are never in NFC, because it has another for them: the first and the last of each run, with five digits each.") + "\n"
        + table("CLASSES", classes, 12, "The combining class of what goes with the character before it: the first and the last of a run, and two digits for the class.") + "\n"
        + table("PAIRS", pairs, 10, "Two characters that NFC has one for, with five digits each."))
