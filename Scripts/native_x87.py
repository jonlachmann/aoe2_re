#!/usr/bin/env python3
"""native_x87.py FILE.ll...: float results travel as the x87's st(0) did, unrounded (Scripts/build_matched.sh, before the
optimiser).

A VC6 function declared float returns whatever is in st(0). Where the original computes last and returns, its callers go on with
53 bits; clang would round at the return. So every game function that returns float returns double in the IR, in all files and
through all class views at once. In the functions below the value goes out as computed; all others round first, as the original
does by storing it. A caller that uses the result in an expression takes the double; one that stores it rounds there.
Inline functions (no address in their name) never round: VC6 has them inside their caller."""
import re, sys

# declared float, and the original leaves an unrounded value in st(0) at a return
UNROUNDED = """414AD0 4356F0 436B50 436BA0 465860 48CBC0 48E2D0 48F860 491CA0 4C2A00 4CB3A0 52B2C0 52B460 52B480 52B510 531400
531F60 534700 5371A0 537D90 566A50 567BF0 5AFDB0 5CFF30 5DDCF0 5EE9F0""".split()

GAME = re.compile(r'^@"?(_Z|\w*_[0-9A-F]{6})')   # not libm's C functions, not llvm's
STD = re.compile(r"^@_ZN?K?St")   # the C++ library's inline sin(float) etc.: under a name of their own, other files keep the old
MATH = re.compile(r'^  (%[\w.]+) = (?:tail )?call float @llvm\.(sqrt|sin|cos|fabs|floor|atan2|acos)\.f32\((.*)\)(.*)$')
STDMATH = re.compile(r'^  (%[\w.]+) = call (?:noundef )?float @_ZNSt3__16__math\d+(sqrt|sin|cos|fabs|floor|atan2|acos)B\w+E(?:f|ff)\((.*)\)(.*)$')
FCMP = re.compile(r'^  (%[\w.]+) = fcmp (\w+) float (\S+), ([^\s,]+)(.*)$')
INVOKE = re.compile(r'^  (%[\w.]+) = invoke ([^@%]*?)float (@[\w.$]+|%[\w.]+)\(')
HEAD = re.compile(r'^((?:define|declare)\b[^@]*? |define |declare )float (@[\w.$]+)\(')
CALL = re.compile(r'^(\s+)(%[\w.]+) = ((?:tail |musttail |notail )?call )([^@%]*?)float ((?:\([^)]*\) )?)(@[\w.$]+|%[\w.]+)\((.*)$')


def renamed(f):
    return f + ".x87" if STD.match(f) else f


def quoted(v):
    return '%%"%s.x87"' % v[1:]


def function(lines, own):
    """one define ... }: `own` is its name when it returns float"""
    wide, out = {}, []   # float value -> the double it was rounded from
    keep = own and not (re.search(r"_([0-9A-F]{6})", own) and re.search(r"_([0-9A-F]{6})", own).group(1) not in UNROUNDED)
    slots = set()
    if keep:             # the variables that only carry the result
        text = "\n".join(lines)
        for v in re.findall(r"^  ret float (%[\w.]+)", text, re.M):
            m = re.search(r"^  %s = load float, ptr (%%[\w.]+)," % re.escape(v), text, re.M)
            if m and re.search(r"^  %s = alloca float," % re.escape(m.group(1)), text, re.M):
                uses = re.findall(r"^.*%s(?![\w.]).*$" % re.escape(m.group(1)), text, re.M)
                if all(re.match(r"  (%%[\w.]+ = (alloca|load) float,|store float \S+, ptr %s,)" % re.escape(m.group(1)), u) for u in uses):
                    slots.add(m.group(1))
    n, late, k = 0, {}, 0
    while k < len(lines):   # the result of an invoke exists in the block after it
        m = INVOKE.match(lines[k])
        if m and (m.group(3)[0] == "%" or GAME.match(m.group(3))):
            q, to = '%%"%s.f"' % m.group(1)[1:], re.search(r"to label %([\w.]+)", lines[k + 1]).group(1)
            lines[:] = [lines[i] if i == k else re.sub(r"%s(?![\w.])" % re.escape(m.group(1)), lambda _: q, lines[i]) for i in range(len(lines))]
            lines[k] = lines[k].replace("float %s(" % m.group(3), "double %s(" % renamed(m.group(3)), 1)
            at = next(i for i, l in enumerate(lines) if re.match(r"%s:" % re.escape(to), l)) + 1
            lines.insert(at, "  %s = fptrunc double %s to float" % (q, m.group(1)))
        k += 1
    for l in lines:
        m = MATH.match(l) or STDMATH.match(l)   # the wrapper too: its float parameter would round the argument
        if m:            # sin(float) and the like: the overload is inline there, so not rounded either
            args = []
            for a in m.group(3).split(", "):
                v = a.split()[-1]
                if v not in wide:
                    n += 1
                    out.append('  %%"math%d.x87" = fpext float %s to double' % (n, v))
                args.append("double " + (wide.get(v) or '%%"math%d.x87"' % n))
            q = quoted(m.group(1))
            out.append("  %s = call double @llvm.%s.f64(%s)" % (q, m.group(2), ", ".join(args)))
            out.append("  %s = fptrunc double %s to float" % (m.group(1), q))
            wide[m.group(1)] = q
            math.add(m.group(2))
            continue
        m = FCMP.match(l)
        if m and (m.group(3) in wide or m.group(4) in wide):   # fcomp compares st(0) as it is
            v = []
            for a in m.group(3), m.group(4):
                if a in wide:
                    v.append(wide[a])
                elif a[0] == "%":
                    n += 1
                    v.append('%%"cmp%d.x87"' % n)
                    out.append("  %s = fpext float %s to double" % (v[-1], a))
                else:
                    v.append(a)      # float constants are written as doubles
            out.append("  %s = fcmp %s double %s, %s%s" % (m.group(1), m.group(2), v[0], v[1], m.group(5)))
            continue
        m = CALL.match(l)
        if m and (m.group(6)[0] == "%" or GAME.match(m.group(6))):
            q = quoted(m.group(2))
            out.append("%s%s = %s%sdouble %s%s(%s" % (m.group(1), q, m.group(3), m.group(4), m.group(5), renamed(m.group(6)), m.group(7)))
            out.append("  %s = fptrunc double %s to float" % (m.group(2), q))
            wide[m.group(2)] = q
            continue
        m = re.match(r'  (%[\w.]+|%"[^"]+") = fptrunc double (\S+) to float', l)
        if m:
            wide[m.group(1)] = m.group(2)
        m = re.match(r"  (%[\w.]+) = fpext float (%[\w.]+|%\"[^\"]+\") to double(.*)$", l)
        if m and m.group(2) in wide and ('.x87"' in wide[m.group(2)] or '.f"' in m.group(2)):
            out.append("  %s = fadd double %s, -0.0%s" % (m.group(1), wide[m.group(2)], m.group(3)))   # a copy
            continue
        m = re.match(r"  (%[\w.]+) = alloca float, align 4$", l)
        if m and m.group(1) in slots:
            out.append("  %s = alloca double, align 8" % m.group(1))
            continue
        m = re.match(r"  (%[\w.]+) = load float, ptr (%[\w.]+), align 4(.*)$", l)
        if m and m.group(2) in slots:
            q = quoted(m.group(1))
            out += ["  %s = load double, ptr %s, align 8%s" % (q, m.group(2), ""), "  %s = fptrunc double %s to float" % (m.group(1), q)]
            wide[m.group(1)] = q
            continue
        m = re.match(r"  store float (\S+), ptr (%[\w.]+), align 4", l)
        if m and m.group(2) in slots:
            v = wide.get(m.group(1))
            if not v:
                n += 1
                v = '%%"slot%d.x87"' % n
                out.append("  %s = fpext float %s to double" % (v, m.group(1)))
            out.append("  store double %s, ptr %s, align 8" % (v, m.group(2)))
            continue
        m = re.match(r"  ret float (\S+?)(,.*)?$", l)
        if m and own:
            v = wide.get(m.group(1)) if keep else None
            if not v:
                n += 1
                v = '%%"ret%d.x87"' % n
                out.append("  %s = fpext float %s to double" % (v, m.group(1)))
            out.append("  ret double %s%s" % (v, m.group(2) or ""))
            continue
        out.append(l)
    return out


for path in sys.argv[1:]:
    lines, out, i, math = open(path, encoding="utf-8", errors="surrogateescape").read().split("\n"), [], 0, set()
    if any("; x87" == l for l in lines[-3:]):
        continue   # done already
    while i < len(lines):
        l = lines[i]
        m = HEAD.match(l)
        own = m.group(2) if m and GAME.match(m.group(2)) else None
        if own:
            l = re.sub(r"\b(nofpclass\([^)]*\) )", "", l[:m.end()]).replace("float %s(" % own, "double %s(" % renamed(own)) + l[m.end():]
        if l.startswith("define"):
            j = i + 1
            while lines[j] != "}":
                j += 1
            out += [l] + function(lines[i + 1:j], own)
            i = j
        else:
            out.append(l)
            i += 1
    text = "\n".join(out)
    for f in sorted(math):
        if "declare double @llvm.%s.f64(" % f not in text:
            out.append("declare double @llvm.%s.f64(double%s)" % (f, ", double" if f == "atan2" else ""))
    out.append("; x87")
    open(path, "w", encoding="utf-8", errors="surrogateescape").write("\n".join(out) + "\n")
