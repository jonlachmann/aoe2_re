#!/usr/bin/env python3
"""splitcases.py in out [form]: rewrite `case 2: case 3: case 56: X = 0x248; break;` into one case
body per label (form e2), the DropId duplicate-case-body lever."""
import re, sys
t = open(sys.argv[1]).read()
pat = re.compile(r'(?P<i>[ \t]*)case 2:\n(?P=i)case 3:\n(?P=i)case 56:\n(?P<b>(?:(?P=i)[ \t]+.*\n)+?(?P=i)[ \t]+break;\n)')
def rep(m):
    i, b = m.group('i'), m.group('b')
    return ''.join('%scase %d:\n%s' % (i, c, b) for c in (2, 3, 56))
t, n = pat.subn(rep, t)
open(sys.argv[2], 'w').write(t)
print(n, 'sites')
