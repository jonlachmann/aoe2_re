#!/usr/bin/env python3
"""List file reads and writes of whole structs whose size differs in a 64-bit build.

The file formats are the memory of the 32-bit game: `read(fd, recs, n * 16)`. If the struct holds a
pointer it is larger natively, and everything read into it is shifted. For every call of the read and
write functions with a length of 4 or more, clang gives sizeof the thing pointed to in both builds.
That also finds 4-byte reads into a pointer-sized variable, whose upper half then stays unset.
Fix with READ_RECS / WRITE_RECS or READ_PTRS / WRITE_PTRS (Source/ptrint.h).

  check_io.py            # exit 1 if any are left
"""
import glob
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import view_pads as V

VC98 = glob.glob(os.environ.get("VC6_ROOT", V.R + "/refs/gta2_re_compile_tools") + "/**/[Ss][Tt][Rr][Ii][Nn][Gg].[Hh]", recursive=True)

CALL = re.compile(r"\b(sub_4BE980|sub_4BEBD0|Read_4BEEB0|Write_4BEEF0)\(")


def split(s):
    out, d, a = [], 0, 0
    for i, c in enumerate(s):
        d += (c in "([{") - (c in ")]}")
        if c == "," and d == 0:
            out.append(s[a:i])
            a = i + 1
    return out + [s[a:]]


def calls(s):
    """(start, end, buffer, length) of the calls"""
    for m in CALL.finditer(s):
        d, i = 1, m.end()
        while d:
            d += (s[i] == "(") - (s[i] == ")")
            i += 1
        a = split(s[m.end():i - 1])
        if len(a) >= 2 and not re.match(r"\s*(int|void|char|PTRINT)\b", a[0]):
            yield m.start(), i, a[-2].strip(), a[-1].strip()


def check(p):
    s = open(p, encoding="latin1").read()
    t, at = [], 0
    for a, b, buf, n in calls(s):
        if re.fullmatch(r"[1-3]", n) or a < at:
            continue
        t += [s[at:a], "(Sz<sizeof(*(%s)), __LINE__>::f(), %s)" % (buf.replace("\n", " "), s[a:b])]
        at = b
    if not t:
        return []
    src = "template <int N, int L> struct Sz;\n#line 1 \"%s\"\n" % p + "".join(t) + s[at:]
    size = []
    for fl in (V.G32 + ["-isystem", os.path.dirname(VC98[0])], V.G64):
        r = subprocess.run(["clang++", "-x", "c++", "-std=c++98", "-w", "-fms-extensions", "-fsyntax-only", "-ferror-limit=0"]
                           + V.INC + ["-I" + os.path.dirname(p)] + fl + ["-"], input=src.encode("latin1"), capture_output=True, cwd=V.R)
        size.append([(int(l), int(n)) for n, l in re.findall(r"undefined template 'Sz<(\d+), (\d+)>'", r.stderr.decode("latin1"))])
    if not size[0]:
        return [os.path.relpath(p, V.R) + ": the 32-bit side does not compile"]
    x, y = ({l: sorted(n for k, n in z if k == l) for l, _ in z} for z in size)
    lines = s.split("\n")
    return ["%s:%d: %s -> %s bytes: %s" % (os.path.relpath(p, V.R), l, x.get(l), y[l], lines[l - 1].strip()[:110])
            for l in sorted(y) if l in x and x[l] != y[l] and not harmless(lines[l - 1], y[l])]


def harmless(line, size):
    """4 bytes out of a pointer-sized variable, or the first 4 of an object: only reading 4 bytes INTO such a variable leaves half of it unset"""
    return re.search(r", 4\)", line) and (size != [8] or not re.search(r"4BE980|Read_4BEEB0", line))


def main():
    files = [p for p in glob.glob(V.R + "/Source/**/*.cpp", recursive=True)
             if not re.search("/(lifted|host|platform|crt|lib)/", p) and CALL.search(open(p, encoding="latin1").read())]
    with ThreadPoolExecutor(8) as ex:
        out = [l for r in ex.map(check, sorted(files)) for l in r]
    print("\n".join(out))   # calls inside READ_RECS etc. name the function without a bracket, so CALL skips them
    print("%d reads or writes of structs whose size differs, %d files looked at" % (len(out), len(files)))
    sys.exit(1 if out else 0)


if __name__ == "__main__":
    main()
