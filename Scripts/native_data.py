"""Global data for the native build, laid out for the host. Used by native_bind.py.

The exe's .data and .rdata hold 32-bit pointers and longs, so copying their bytes under a
64-bit struct gives garbage. The IR says what type each global has; this writes each one as an
LLVM initializer in host layout, with every pointer resolved: to another named global, to the
native body of a function, to the import of that name, or to a copy of the unnamed bytes it
points at (string literals).

The generated file contains bytes of the user's exe: it stays under build/, never commit it.
"""
import bisect, collections, re, struct

LO, HI = 0x401000, 0x790000
TEXT = (0x401000, 0x61C000)
SPAN = 0x1000      # storage given to a global whose size nobody declares
SCALAR = {"i1": (1, 1), "i8": (1, 1), "i16": (2, 2), "i32": (4, 4), "float": (4, 4), "i64": (8, 4), "double": (8, 8),
          "ptr": (8, 4)}   # host size, guest size (i64 is VC6's long)
ADDR = re.compile(r"_([0-9A-Fa-f]{6})$")


def parse(t):
    """IR type text (named structs written out) -> scalar name | ('a', n, elem) | ('s', packed, [elems])"""
    pos = 0

    def skip():
        nonlocal pos
        while pos < len(t) and t[pos] in " ,":
            pos += 1

    def one():
        nonlocal pos
        skip()
        if t[pos] == "[":
            m = re.compile(r"\[(\d+) x ").match(t, pos)
            pos = m.end()
            e = one()
            pos = t.index("]", pos) + 1
            return ("a", int(m.group(1)), e)
        packed = t.startswith("<{", pos)
        if packed or t[pos] == "{":
            pos += 2 if packed else 1
            out = []
            skip()
            while t[pos] != "}":
                out.append(one())
                skip()
            pos += 2 if packed else 1
            return ("s", packed, out)
        m = re.compile(r"[a-z]\w*").match(t, pos)
        if not m or m.group(0) not in SCALAR:
            raise ValueError(t[pos:pos + 30])
        pos = m.end()
        return m.group(0)
    return one()


def align(t):
    if isinstance(t, str):
        return SCALAR[t][0]
    if t[0] == "a":
        return align(t[2])
    return 1 if t[1] else max([align(e) for e in t[2]] or [1])


def size(t, guest):
    if isinstance(t, str):
        return SCALAR[t][guest]
    if t[0] == "a":
        return t[1] * size(t[2], guest)
    at = 0
    for e in t[2]:
        a = 1 if t[1] else min(align(e), 4) if guest else align(e)
        at = (at + a - 1) // a * a + size(e, guest)
    a = 1 if t[1] else min(align(t), 4) if guest else align(t)
    return (at + a - 1) // a * a


def offset(t, at):
    """where the element at guest offset `at` of a t is in the host layout; None when it is inside a scalar"""
    if at == 0:
        return 0
    if isinstance(t, str):
        return None
    if t[0] == "a":
        n = size(t[2], True)
        o = offset(t[2], at % n) if n and at // n < t[1] else None
        return None if o is None else at // n * size(t[2], False) + o
    g = h = 0
    for e in t[2]:
        ag, ah = (1, 1) if t[1] else (min(align(e), 4), align(e))
        g, h = (g + ag - 1) // ag * ag, (h + ah - 1) // ah * ah
        if g <= at < g + size(e, True):
            o = offset(e, at - g)
            return None if o is None else h + o
        g, h = g + size(e, True), h + size(e, False)
    return None


class Data:
    def __init__(self, exe, types, func_at):
        """types: name -> IR type text; func_at: address -> native function symbol or None"""
        import pefile
        pe = pefile.PE(exe, fast_load=True)
        img = bytearray(HI - 0x400000)
        for s in pe.sections:
            d = s.get_data()[:s.Misc_VirtualSize]
            img[s.VirtualAddress:s.VirtualAddress + len(d)] = d
        self.img, self.func_at = bytes(img[:HI - 0x400000]), func_at
        self.types, self.at = types, {}
        for n in sorted(types):
            m = ADDR.search(n)
            if m and LO <= int(m.group(1), 16) < HI:
                self.at.setdefault(int(m.group(1), 16), n)
        self.sorted = sorted(self.at)
        # files declare what they need of a global: the largest declaration has its real layout
        for n in types:
            m = ADDR.search(n)
            va = int(m.group(1), 16) if m else 0
            if va in self.at and self.at[va] != n and size(parse(types[n]), True) > size(parse(types[self.at[va]]), True):
                self.types[self.at[va]] = types[n]
        # a name for a field inside a larger object: the same storage, where the host layout has it
        self.inside, end, base = {}, 0, None
        for va in self.sorted:
            t = parse(self.types[self.at[va]])
            if va < end:
                o = offset(parse(self.types[self.at[base]]), va - base)
                if o is not None and va + size(t, True) <= end:
                    self.inside[va] = (self.at[base], o)
                    continue
            if isinstance(t, tuple) and t[0] == "s" and not self.at[va].startswith(("g_iat_", "g_vt_")):
                base, end = va, va + size(t, True)
        self.blobs, self.funcs, self.imports, self.out = {}, set(), set(), []
        self.unknown, self.notes = collections.Counter(), []

    def raw(self, va, n):
        return self.img[va - 0x400000:va - 0x400000 + n].ljust(n, b"\0")

    def dword(self, va):
        return struct.unpack("<I", self.raw(va, 4))[0]

    def next_symbol(self, va):
        i = bisect.bisect_right(self.sorted, va)
        return self.sorted[i] if i < len(self.sorted) else HI

    def pointer(self, d):
        """initializer for a guest pointer value"""
        if d == 0:
            return "ptr null"
        if TEXT[0] <= d < TEXT[1]:
            f = self.func_at(d)
            if f:
                self.funcs.add(f)
                return 'ptr @"%s"' % f
            self.unknown["function"] += 1
            return "ptr inttoptr (i64 %d to ptr)" % d
        if not TEXT[1] <= d < HI:      # a small number or a flag value in a pointer slot
            return "ptr inttoptr (i64 %d to ptr)" % d
        if d in self.at:
            return 'ptr @"%s"' % self.at[d]
        # inside a named global only when it is plain bytes: other layouts have moved
        i = bisect.bisect_right(self.sorted, d) - 1
        if i >= 0:
            base = self.sorted[i]
            t = self.declared(self.at[base])
            if t == "bytes" or (d - base < size(t, True) and size(t, True) == size(t, False)):
                if t != "bytes" or d - base < SPAN and b"\0" not in self.raw(base, d - base):
                    return 'ptr getelementptr (i8, ptr @"%s", i64 %d)' % (self.at[base], d - base)
        self.blobs.setdefault(d, "native_bytes_%06X" % d)
        return "ptr @%s" % self.blobs[d]

    def declared(self, name):
        t = parse(self.types[name])
        if isinstance(t, tuple) and t[0] == "a" and t[1] == 0:
            return "bytes" if t[2] in ("i8", "i1") else ("a", max(1, SPAN // size(t[2], True)), t[2])
        return "bytes" if t == "i8" else t

    def value(self, t, va):
        """typed initializer 'type value' for t read from the exe at va"""
        if isinstance(t, str):
            b = self.raw(va, SCALAR[t][1])
            if t == "ptr":
                return self.pointer(self.dword(va))
            if t in ("float", "double"):   # bits, so that every NaN and rounding survives
                d = struct.unpack("<f", b)[0] if t == "float" else struct.unpack("<d", b)[0]
                return "%s 0x%016X" % (t, struct.unpack("<Q", struct.pack("<d", d))[0])
            v = int.from_bytes(b, "little", signed=True)
            return "%s %d" % (t, v & 1 if t == "i1" else v)
        if t[0] == "a":
            if t[2] == "i8":
                return "[%d x i8] %s" % (t[1], cstr(self.raw(va, t[1])))
            step = size(t[2], True)
            return "%s [%s]" % (text(t), ", ".join(self.value(t[2], va + i * step) for i in range(t[1])))
        at, out = 0, []
        for e in t[2]:
            a = 1 if t[1] else min(align(e), 4)
            at = (at + a - 1) // a * a
            out.append(self.value(e, va + at))
            at += size(e, True)
        return "%s %s" % (text(t), ("<{ %s }>" if t[1] else "{ %s }") % ", ".join(out))

    def slots(self, va):
        """the functions of the vtable at va, as initializers"""
        out, end = [], self.next_symbol(va)
        while (va + len(out) * 4 < end or not out) and TEXT[0] <= self.dword(va + len(out) * 4) < TEXT[1]:
            out.append(self.pointer(self.dword(va + len(out) * 4)))
        return out

    def cxx_vtable(self, name, va):
        """the exe's vtable at va under the name clang gives a class's table: two words, then the slots"""
        s = ["ptr null", "ptr null"] + self.slots(va)
        self.out.append('@"%s" = constant { [%d x ptr] } { [%d x ptr] [%s] }, align 16' % (name, len(s), len(s), ", ".join(s)))

    def emit(self, name):
        va = next((a for a, n in self.at.items() if n == name), None)
        m = ADDR.search(name)
        if va is None and m and LO <= int(m.group(1), 16) < HI:   # a second name for one address
            va = int(m.group(1), 16)
            self.out.append('@"%s" = alias i8, ptr @"%s"' % (name, self.at[va]))
            return
        if va in self.inside:
            self.out.append('@"%s" = alias i8, getelementptr (i8, ptr @"%s", i64 %d)' % (name, *self.inside[va]))
            return
        if name.startswith("g_iat_") and va:
            imp = name[6:-7]
            self.imports.add(imp)
            self.out.append('@"%s" = global ptr @"%s", align 16' % (name, imp))
            return
        if name.startswith("g_vt_") and va:
            slots = self.slots(va)
            self.out.append('@"%s" = global [%d x ptr] [%s], align 16' % (name, len(slots), ", ".join(slots)))
            return
        t = parse(self.types[name])
        if va is None:
            self.out.append('@"%s" = global [%d x i8] zeroinitializer, align 16' % (name, max(SPAN, size(t, False))))
            return
        t = self.declared(name)
        if t == "bytes":
            self.out.append('@"%s" = global [%d x i8] %s, align 16' % (name, SPAN, cstr(self.raw(va, SPAN))))
            return
        # declared size, then room to spare for uses past it (still typed as declared)
        over = [a for a in self.sorted if va < a < va + size(t, True) and a not in self.inside]
        if over and parse(self.types[name])[:2] != ("a", 0):
            self.notes.append("%s (%d bytes) contains %s" % (name, size(t, True), ", ".join(self.at[a] for a in over)))
        body = self.value(t, va)
        pad = max(16, SPAN - size(t, False))
        self.out.append('@"%s" = global <{ %s, [%d x i8] }> <{ %s, [%d x i8] zeroinitializer }>, align 16'
                        % (name, text(t), pad, body, pad))

    def finish(self):
        for n in sorted(self.types):
            self.emit(n)
        for d, n in sorted(self.blobs.items()):
            self.out.append("@%s = private global [%d x i8] %s, align 4" % (n, SPAN, cstr(self.raw(d, SPAN))))
        return "\n".join(self.out)


def cstr(b):
    if not any(b):
        return "zeroinitializer"
    return 'c"%s"' % "".join(chr(c) if 32 <= c < 127 and c not in (34, 92) else "\\%02X" % c for c in b)


def text(t):
    if isinstance(t, str):
        return t
    if t[0] == "a":
        return "[%d x %s]" % (t[1], text(t[2]))
    return ("<{ %s }>" if t[1] else "{ %s }") % ", ".join(text(e) for e in t[2])
