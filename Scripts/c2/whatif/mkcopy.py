#!/usr/bin/env python3
"""mkcopy.py Source/<mod>/<file>.cpp <name>  -> build/study/<name>.cpp
Rewrites same-directory #include "X" to "<mod>/X" so the copy compiles from build/study."""
import os, re, sys
src, name = sys.argv[1], sys.argv[2]
root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
mod = os.path.dirname(os.path.relpath(os.path.join(root, src) if not os.path.isabs(src) else src, os.path.join(root, 'Source')))
text = open(os.path.join(root, src)).read()
def fix(m):
    inc = m.group(1)
    if os.path.exists(os.path.join(root, 'Source', mod, inc)):
        return '#include "%s/%s"' % (mod, inc)
    return m.group(0)
text = re.sub(r'#include "([^"]+)"', fix, text)
out = os.path.join(root, 'build/study', name + '.cpp')
open(out, 'w').write(text)
print(out)
