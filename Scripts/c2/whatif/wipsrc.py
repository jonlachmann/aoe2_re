#!/usr/bin/env python3
"""wipsrc.py 0xADDR [file]: print the comment block + body of the WIP/MATCH at ADDR."""
import json, re, sys, os
root = os.path.dirname(os.path.abspath(__file__)) + '/../../..'
a = sys.argv[1].upper().replace('0X', '0x')
f = sys.argv[2] if len(sys.argv) > 2 else json.load(open(root + '/data/parked.json'))[a]['file']
L = open(os.path.join(root, f)).read().split('\n')
for i, l in enumerate(L):
    if re.search(r'_FUNC\(\s*' + a + r'\s*\)', l, re.I):
        s = i
        while s > 0 and (L[s-1].startswith('//') or L[s-1].strip() == '' and L[s-2].startswith('//')): s -= 1
        e = i + 1
        while e < len(L) and not L[e].startswith('}'): e += 1
        print(f + ':%d' % (s + 1)); print('\n'.join(L[s:e+1])); break
