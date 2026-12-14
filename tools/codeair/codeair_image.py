#!/usr/bin/env python3
"""Find the flight controller firmware inside a CodeAIR image and compare it with a build.

A CodeAIR firmware image (the whole-flash file written to the drone's ESP32-S3) carries
this repository's firmware for the STM32 flight controller as a gzip stream named
codeair_b.bin. The drone writes it to the STM32 when the version it reports differs.

    python3 tools/codeair/codeair_image.py extract codeair_12092026.bin -o shipped.bin
    python3 tools/codeair/codeair_image.py compare codeair_12092026.bin build/codeair_b.bin

compare reports whether the two are identical byte for byte and, if not, every differing
byte range with the strings around it, so a difference in the build's version stamp
(git revision, tag, branch) can be told from a difference in code.
"""

import argparse
import gzip
import hashlib
import sys
import zlib

NAME = b"codeair_b.bin\x00"


def extract(image):
    """The firmware bytes inside a CodeAIR image."""
    found = []
    start = 0
    while True:
        i = image.find(b"\x1f\x8b\x08", start)
        if i < 0:
            break
        start = i + 1
        flags = image[i + 3]
        if flags & 0x08 and image[i + 10 : i + 10 + len(NAME)] == NAME:
            d = zlib.decompressobj(-zlib.MAX_WBITS)
            found.append(d.decompress(image[i + 10 + len(NAME) :]))
    if len(found) != 1:
        sys.exit(f"expected one gzip stream named codeair_b.bin, found {len(found)}")
    return found[0]


def version_name(fw):
    i = fw.find(b"CodeAIR 1.")
    return fw[i : fw.index(b"\x00", i)].decode() if i >= 0 else "unknown"


def context(fw, a, b):
    lo, hi = max(0, a - 24), min(len(fw), b + 24)
    return "".join(chr(c) if 32 <= c < 127 else "." for c in fw[lo:hi])


def compare(shipped, built):
    print(f"image:  {len(shipped)} bytes, sha256 {hashlib.sha256(shipped).hexdigest()}, {version_name(shipped)}")
    print(f"build:  {len(built)} bytes, sha256 {hashlib.sha256(built).hexdigest()}, {version_name(built)}")
    if shipped == built:
        print("IDENTICAL")
        return 0
    runs, i, n = [], 0, min(len(shipped), len(built))
    while i < n:
        if shipped[i] != built[i]:
            j = i
            while j < n and shipped[j] != built[j]:
                j += 1
            runs.append((i, j))
            i = j
        else:
            i += 1
    print(f"DIFFERENT: {len(runs)} byte ranges, {sum(b - a for a, b in runs)} bytes" +
          (f", lengths differ by {len(built) - len(shipped)}" if len(built) != len(shipped) else ""))
    for a, b in runs[:40]:
        print(f"  0x{a:06x}-0x{b:06x}  image: {context(shipped, a, b)}")
        print(f"  {'':17} build: {context(built, a, b)}")
    return 1


def main():
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    e = sub.add_parser("extract")
    e.add_argument("image")
    e.add_argument("-o", "--output", required=True)
    c = sub.add_parser("compare")
    c.add_argument("image")
    c.add_argument("build")
    a = p.parse_args()
    fw = extract(open(a.image, "rb").read())
    if a.cmd == "extract":
        open(a.output, "wb").write(fw)
        print(f"{a.output}: {len(fw)} bytes, {version_name(fw)}")
        return 0
    return compare(fw, open(a.build, "rb").read())


if __name__ == "__main__":
    sys.exit(main())
