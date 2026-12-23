#!/usr/bin/env python3
"""blit_test.py [EXE] [ROUNDS]: the C drawing routines (Source/crt/this_cod_native.hpp) against the original code.

Runs random sprites, clip spans, stipples and lines through both: the original in an emulator (unicorn), ours
as a shared library. Every pixel of the frame must agree. EXE defaults to $AOE_BIN, then reference/AOE2.EXE."""
import ctypes, os, random, struct, subprocess, sys
import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UcError
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = sys.argv[1] if len(sys.argv) > 1 else os.environ.get("AOE_BIN") or ROOT + "/reference/AOE2.EXE"
ROUNDS = int(sys.argv[2]) if len(sys.argv) > 2 else 4000
OUT = ROOT + "/build/matched"
W, H = 160, 48
HEAP, STACK, STOP = 0x10000000, 0x20000000, 0x30000000
FRAME, ROWS, HEAD, TAIL, NODES, SHADE, DATA, MASK = (HEAP + i * 0x10000 for i in range(8))
P = ctypes.c_void_p


def library():
    src = OUT + "/blit_test.cpp"
    with open(src, "w") as f:
        f.write('#include "ptrint.h"\nextern "C" {\nPTRINT g_774000, g_774004, g_774008, g_77401C;\nint g_774040, g_774060, g_774064,'
                ' g_774068, g_77406c, g_774070, g_774074, g_774078, g_77407c, g_774080, g_774084, g_774088, g_77408c;\n'
                '#include "crt/this_cod_native.hpp"\n}\nextern "C" void State(long* p, int* v) {\n'
                ' g_774000 = p[0]; g_774004 = p[1]; g_774008 = p[2]; g_77401C = p[3];\n'
                ' g_774080 = v[0]; g_774084 = v[1]; g_774088 = v[2]; g_77408c = v[3]; }\n')
    lib = OUT + "/blit_test.so"
    subprocess.check_call([os.environ.get("CC", "clang++"), "-std=c++98", "-w", "-O1", "-DMATCHED_NATIVE", "-shared", "-fPIC",
                           "-fno-strict-aliasing", "-I" + ROOT + "/Source", src, "-o", lib])
    return ctypes.CDLL(lib)


class Original:
    def __init__(self):
        pe = pefile.PE(EXE, fast_load=True)
        self.uc = uc = Uc(UC_ARCH_X86, UC_MODE_32)
        base = pe.OPTIONAL_HEADER.ImageBase
        uc.mem_map(base, (pe.OPTIONAL_HEADER.SizeOfImage + 0xFFFF) & ~0xFFFF)
        uc.mem_write(base, pe.get_memory_mapped_image())
        assert bytes(uc.mem_read(0x614784, 3)) == b"\xc1\xeb\x10"
        uc.mem_write(0x614785, b"\xea")          # shr edx for shr ebx: see "Known difference" there
        uc.mem_map(HEAP, 0x100000)
        uc.mem_map(STACK, 0x10000)
        uc.mem_map(STOP, 0x1000)

    def call(self, va, *args):
        sp = STACK + 0x8000
        self.uc.mem_write(sp, struct.pack("<%dI" % (len(args) + 1), STOP, *(a & 0xFFFFFFFF for a in args)))
        self.uc.reg_write(UC_X86_REG_ESP, sp)
        try:
            self.uc.emu_start(va, STOP, count=2000000)
        except UcError as e:
            raise SystemExit("original stopped at 0x%X: %s" % (self.uc.reg_read(UC_X86_REG_EIP), e))
        assert self.uc.reg_read(UC_X86_REG_EIP) == STOP, "the original did not return"


def sprite(rnd, w, h, colours_change):
    """a random frame: (data, offset of the command table, offset of the outline table)"""
    edges, rows = [], []
    for _ in range(h):
        if rnd.random() < .05:
            edges.append((0x8000, 0x8000))
            rows.append(b"\x0f")
            continue
        left, right = rnd.randrange(w // 3 + 1), rnd.randrange(w // 3 + 1)
        edges.append((left, right))
        room, out = w - left - right, bytearray()
        while room > 0 and rnd.random() < .95:
            k = rnd.choice([0, 0, 1, 2, 3, 6, 6, 7, 10, 11, 14, 14, 14])
            n = rnd.randint(1, min(room, rnd.choice([4, 15, 63, 200])))
            px = bytes(rnd.randrange(256) for _ in range(n))
            if k == 0:
                n = min(n, 63); out += bytes([n << 2]) + px[:n]
            elif k == 1:
                n = min(n, 63); out += bytes([n << 2 | 1])
            elif k == 2:
                out += bytes([(n >> 8) << 4 | 2, n & 255]) + px
            elif k == 3:
                out += bytes([(n >> 8) << 4 | 3, n & 255])
            elif k in (6, 7, 10, 11):
                out += bytes([n << 4 | k] if n < 16 and rnd.random() < .7 else [k, n])
                out += px if k == 6 else b"" if k == 11 else px[:1]
            else:
                e = rnd.choice([4, 5, 6, 7] + ([1, 2, 3] if colours_change else []))
                if e == 1:                       # hides one command
                    n = min(n, 63); out += b"\x1e" + rnd.choice([bytes([n << 2]) + px[:n], bytes([n >> 4 and 7 or n << 4 | 7]) + (bytes([n]) if n >> 4 else b"") + px[:1]])
                elif e in (4, 6):
                    n = 1; out += bytes([e << 4 | 14])
                elif e in (5, 7):
                    out += bytes([e << 4 | 14, n])
                else:
                    n = 0; out += bytes([e << 4 | 14])
            room -= n
        rows.append(bytes(out) + b"\x0f")
    outline = 0x40
    cmds = outline + 4 * h
    at, table, body = cmds + 4 * h, b"", b""
    for r in rows:
        table += struct.pack("<i", at + len(body))
        body += r
    return b"\0" * 0x40 + b"".join(struct.pack("<HH", *e) for e in edges) + table + body, cmds, outline


def spans(rnd, whole):
    out = []
    for _ in range(H):
        if whole:
            out.append([(0, W - 1)])
            continue
        row, x = [], rnd.randrange(40)
        while x < W and rnd.random() < .85:
            e = min(W - 1, x + rnd.randrange(60))
            row.append((x, e))
            x = e + 2 + rnd.randrange(20)
        out.append(row)
    return out


def main():
    ours, orig, rnd, bad = library(), Original(), random.Random(1), 0
    count = {}
    for t in range(ROUNDS):
        whole = rnd.random() < .4
        clip = spans(rnd, whole)
        before = bytes(rnd.randrange(256) for _ in range(64)) * (W * H // 64)
        shade = bytes(rnd.randrange(256) for _ in range(256))
        box = [rnd.choice([0, rnd.randrange(H)]), H - 1, 0, W - 1]
        # both sides: rows, span lists
        frame = (ctypes.c_uint32 * (W * H // 4)).from_buffer_copy(before)
        base = ctypes.addressof(frame)
        shade_c = ctypes.create_string_buffer(shade, 256)

        class Node(ctypes.Structure):
            _fields_ = [("next", P), ("prev", P), ("left", ctypes.c_int), ("right", ctypes.c_int)]
        nodes = (Node * sum(map(len, clip)))()
        rows_c, head_c, tail_c = (P * H)(*[base + y * W for y in range(H)]), (P * H)(), (P * H)()
        heads, tails, guest, k = [], [], b"", 0
        for y, row in enumerate(clip):
            heads.append(NODES + k * 16 if row else 0)
            for i, (a, b) in enumerate(row):
                nx, pv = i + 1 < len(row), i > 0
                nodes[k] = Node(ctypes.addressof(nodes) + (k + 1) * ctypes.sizeof(Node) if nx else None,
                                ctypes.addressof(nodes) + (k - 1) * ctypes.sizeof(Node) if pv else None, a, b)
                guest += struct.pack("<IIii", NODES + (k + 1) * 16 if nx else 0, NODES + (k - 1) * 16 if pv else 0, a, b)
                if i == 0:
                    head_c[y] = ctypes.addressof(nodes) + k * ctypes.sizeof(Node)
                tail_c[y] = ctypes.addressof(nodes) + k * ctypes.sizeof(Node)
                k += 1
            tails.append(NODES + (k - 1) * 16 if row else 0)
        w32 = lambda at, v: orig.uc.mem_write(at, struct.pack("<%dI" % len(v), *v))
        orig.uc.mem_write(FRAME, before)
        orig.uc.mem_write(SHADE, shade)
        if guest:
            orig.uc.mem_write(NODES, guest)
        w32(ROWS, [FRAME + y * W for y in range(H)])
        w32(HEAD, heads)
        w32(TAIL, tails)
        orig.call(0x619820, ROWS, HEAD, TAIL, box[2], box[0], box[3], box[1])
        orig.call(0x6199C0, SHADE)
        ours.State((ctypes.c_long * 4)(*map(ctypes.addressof, (rows_c, head_c, tail_c, shade_c))), (ctypes.c_int * 4)(*box))

        def both(name, *args, data=None, blob=None):
            va = int(name[-6:], 16)
            orig.call(va, *([DATA] if data is not None else []), *args)
            getattr(ours, name)(*([blob] if data is not None else []), *args)
        words = [rnd.getrandbits(16) * 0x10001 for _ in range(8)]      # see "Known difference" there
        w32(DATA, words)
        orig.call(0x6197C0, DATA)
        ours.Asm_6197C0((ctypes.c_uint32 * 8)(*words))
        both("Asm_619860", rnd.randrange(256))
        if rnd.random() < .5:
            both("Asm_6198A0", rnd.randrange(256), rnd.randrange(256))
        both("Asm_619940", rnd.randrange(256), rnd.randrange(256))
        both("Asm_619980", rnd.randrange(2), rnd.randrange(2))
        w, h = rnd.randint(1, 120), rnd.randint(1, 40)
        x, y = rnd.randint(-60, W), rnd.randint(-20, H)
        flags = rnd.randrange(4)
        kind = rnd.choice(["sprite", "sprite", "sprite", "line", "mask"])
        if whole and kind == "sprite" and rnd.random() < .7:      # inside the frame: the unclipped loops
            x, y = rnd.randint(0, W - w), rnd.randint(0, H - h)
        if kind == "line":
            for _ in range(20):
                both("Asm_619A00", rnd.randint(-20, W + 20), rnd.randint(-20, W + 20), rnd.randint(-3, H + 3), rnd.randrange(256))
        else:
            # the original handles 1e, 2e and 3e in its unclipped loop only: clipped, 1e loses the rest of the row and
            # the other two are breakpoints
            data, cmds, outline = sprite(rnd, w, h, kind == "sprite" and whole and not flags & 2 and 0 <= x <= W - w)
            blob = ctypes.create_string_buffer(data, len(data))
            orig.uc.mem_write(DATA, data)
            if kind == "mask":
                mh = rnd.randint(1, 40)
                pairs, start = [], []
                for _ in range(mh):
                    start.append(len(pairs))
                    pairs.append((-1, -1))
                    a = rnd.randrange(20)
                    while a < 100 and rnd.random() < .8:
                        e = a + rnd.randrange(30)
                        pairs.append((a, e))
                        a = e + 2 + rnd.randrange(20)
                start.append(len(pairs))
                pairs.append((-1, -1))
                w32(MASK, [100, mh, len(pairs), MASK + 0x100])
                w32(MASK + 0x100, [MASK + 0x1000 + 8 * s for s in start])
                orig.uc.mem_write(MASK + 0x1000, b"".join(struct.pack("<ii", *q) for q in pairs))
                flat = (ctypes.c_int * (2 * len(pairs)))(*[v for q in pairs for v in q])
                table = (P * len(start))(*[ctypes.addressof(flat) + 8 * s for s in start])

                class Mask(ctypes.Structure):
                    _fields_ = [("w", ctypes.c_int), ("h", ctypes.c_int), ("n", ctypes.c_int), ("rows", P)]
                mask = Mask(100, mh, len(pairs), ctypes.addressof(table))
                mx, my = x + rnd.randint(-20, 20), y + rnd.randint(-10, 10)
                orig.call(0x61B1A0, MASK, mx, my)
                ours.Asm_61B1A0(ctypes.byref(mask), mx, my)
            both("Asm_61B1E0" if kind == "mask" else "Asm_619BC0", x, y, w, h, cmds, outline, flags, data=data, blob=blob)
        a, b = bytes(orig.uc.mem_read(FRAME, W * H)), bytes(frame)
        key = kind + ("" if kind == "line" else " flags %d%s" % (flags, " unclipped" if whole else ""))
        c = count.setdefault(key, [0, 0, 0])
        c[0] += 1
        c[1] += a != before
        if a != b:
            c[2] += 1
            bad += 1
            if bad <= 5:
                i = next(i for i in range(len(a)) if a[i] != b[i])
                print("round %d %s: %d pixels differ, first at (%d, %d): original %02x, ours %02x, before %02x"
                      % (t, key, sum(p != q for p, q in zip(a, b)), i % W, i // W, a[i], b[i], before[i]))
    for key in sorted(count):
        print("  %-28s %5d run, %5d drew something, %d differ" % (key, *count[key]))
    print("blit test: %d rounds, %d failed" % (ROUNDS, bad))
    return bad != 0


if __name__ == "__main__":
    sys.exit(main())
