#!/usr/bin/env python3
"""List calls that reach a small accessor of another class.

The original linker folded equal accessors, so one address serves several classes. Natively the
field can sit elsewhere in the other class; those calls need an entry in data/folded.json and a
body in Source/host/matched_folded.cpp. Needs build/matched/bind.json (Scripts/build_matched.sh).

Usage: ./venv/bin/python Scripts/check_folded.py [-v]   (-v: also calls whose class is known to be right)
"""
import glob, json, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PLAIN = re.compile(r'(return (\(\w+\*?\))?(this->)?\w+(\.\w+)?;|(this->)?\w+ = \S+;|(\+\+|--)?(this->)?\w+(\+\+|--)?;)')
load = lambda p: json.load(open(os.path.join(ROOT, p)))


def base_map():
    base = {}
    for p in glob.glob(ROOT + '/Source/**/*.?pp', recursive=True):
        for c, b in re.findall(r'^\s*(?:class|struct)\s+(\w+)\s*:\s*(?:public\s+)?(\w+)',
                               open(p, encoding='latin1').read(), re.M):
            base.setdefault(c, set()).add(b)
    return base


def bodies():
    """address -> text, for bodies of at most three statements that touch a member"""
    out = {}
    pat = re.compile(r'^MATCH_FUNC\(0x([0-9A-F]+)\)\n([^\n{;]*\n?[^\n{;]*)\n\{\n((?:[^\n}][^\n]*\n){1,3})\}', re.M)
    for p in glob.glob(ROOT + '/Source/**/*.cpp', recursive=True):
        for a, sig, body in pat.findall(open(p, encoding='latin1').read()):
            if '(' not in body.replace('(int)', '').replace('return (', 'return ').split(';')[0] or 'this' in body:
                out[a.lstrip('0')] = ' '.join(body.split())
    return out


def main():
    verbose = '-v' in sys.argv
    base, views, small = base_map(), load('data/types/view_classes.json'), bodies()

    def up(c, seen=None):
        seen = seen if seen is not None else set()
        if c in seen:
            return seen
        seen.add(c)
        for b in base.get(c, ()):
            up(b, seen)
        if isinstance(views.get(c), str):
            up(views[c], seen)
        return seen

    rows = {}
    for sym, e in sorted(load('build/matched/bind.json').items(), key=lambda x: str(x[1].get('body'))):
        body, name = e.get('body'), e.get('name') or ''
        if not body or '::' not in body or '::' not in name or body.startswith('Fold_'):
            continue
        m = re.search(r'_([0-9A-F]{6})(?:_\w+)?\(', body)
        if not m or m.group(1) not in small:
            continue
        a, b = name.split('::')[0], body.split('::')[0]
        if a == b:
            continue
        ok = up(a) & up(b)
        if ok and not verbose:
            continue
        text = small[m.group(1)]
        if not PLAIN.match(text):
            continue
        rows.setdefault((body.split('(')[0], text), set()).add(a)
    for (b, text), who in rows.items():
        print('%s { %s } %s' % (b, text[:50], ' '.join(sorted(who))))
    print('%d accessors to look at' % len(rows))

main()
