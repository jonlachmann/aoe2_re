#!/usr/bin/env python3
"""absolute.py OUT.obj IN.obj...: an object file that defines every name the inputs miss and that ends in _ADDR (as all names
of the matched source do) as that absolute address, so that code in our DLL calls into the running 1999 exe."""
import re, struct, sys


def missing(path):
    b = open(path, "rb").read()
    _, _, _, so, n, _, _ = struct.unpack_from("<HHIIIHH", b, 0)
    st, i = so + n * 18, 0
    while i < n:
        r = b[so + i * 18:so + i * 18 + 18]
        if r[:4] != b"\0\0\0\0":
            name = r[:8].rstrip(b"\0").decode("latin1")
        else:
            name = b[st + struct.unpack("<I", r[4:8])[0]:].split(b"\0", 1)[0].decode("latin1")
        _, sec, _, cls, aux = struct.unpack("<IhHBB", r[8:])
        if cls == 2 and sec == 0:
            yield name
        i += 1 + aux


names = {}
for p in sys.argv[2:]:
    for n in missing(p):
        m = re.match(r"\?\w*?_([0-9A-Fa-f]{6})@", n)
        if m and 0x401000 <= int(m.group(1), 16) < 0x800000:
            names[n] = int(m.group(1), 16)
BASE = 0x20000000   # of our DLL (build.sh): LINK counts a call to an absolute symbol from there, but not a data address
strings, syms = b"", b""
for n, a in sorted(names.items()):
    code = re.search(r"@@[A-Z]*(QAE|UAE|MAE|IAE|SA|YA|YG|QBE)", n) is not None
    syms += struct.pack("<IIIhHBB", 0, 4 + len(strings), (a - BASE) & 0xffffffff if code else a, -1, 0x20 if code else 0, 2, 0)
    strings += n.encode() + b"\0"
open(sys.argv[1], "wb").write(struct.pack("<HHIIIHH", 0x14c, 0, 0, 20, len(names), 0, 0) + syms + struct.pack("<I", 4 + len(strings)) + strings)
