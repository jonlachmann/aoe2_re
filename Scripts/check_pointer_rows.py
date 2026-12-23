#!/usr/bin/env python3
"""List view fields typed int* (short*, float*) where the real class has a table of pointers.

field[i] then reads half a pointer of the wrong element natively. Views are mapped to classes with
data/types/view_classes.json; a field is found by the offset at the end of its name.

Usage: ./venv/bin/python Scripts/check_pointer_rows.py
"""
import glob, json, os, re

os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HEAD = re.compile(r'^\s*(?:class|struct)\s+(\w+)[^;{]*\{', re.M)
FIELD = re.compile(r'^\s*(?:class |struct |const )?([\w ]+?)\s*(\*+)\s*(\w+_([0-9a-fA-F]{2,4}));', re.M)
PLAIN = ('int', 'unsigned int', 'unsigned', 'short', 'unsigned short', 'char', 'float')


def main():
    views, rows = json.load(open('data/types/view_classes.json')), []
    for p in glob.glob('Source/**/*.?pp', recursive=True):
        s = open(p, encoding='latin1').read()
        for m in HEAD.finditer(s):
            depth, i = 1, m.end()
            while depth and i < len(s):
                depth += (s[i] == '{') - (s[i] == '}')
                i += 1
            real = views.get(m.group(1), m.group(1))
            if isinstance(real, str):
                for f in FIELD.finditer(s[m.end():i]):
                    rows.append((real, int(f.group(4), 16), f.group(1).strip(), len(f.group(2)), m.group(1), f.group(3), p))
    tables = {(r[0], r[1]) for r in rows if r[3] > 1}
    bad = [r for r in rows if r[:2] in tables and r[3] == 1 and r[2] in PLAIN]
    for r in bad:
        print('%s: %s* %s::%s, a table of pointers in %s (+0x%X)' % (r[6], r[2], r[4], r[5], r[0], r[1]))
    print('%d fields' % len(bad))


main()
