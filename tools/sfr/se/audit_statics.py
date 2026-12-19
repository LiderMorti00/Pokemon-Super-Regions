#!/usr/bin/env python3
"""Super Emerald: static wild encounters (legendaries, Snorlax, Electrode...)
that stay on the map after they are caught.

A map object that starts a wild battle must disappear when it is caught,
either in its own script (removeobject after B_OUTCOME_CAUGHT) or in the map's
ON_RESUME script (the FLAG_SYS_CTRL_OBJ_DELETE pattern). Otherwise the player
can talk to it again and catch it as many times as they like until they leave
the map.

Run from the repo root:  python3 tools/sfr/se/audit_statics.py
"""
import glob, json, os, re

LABEL = re.compile(r'^([A-Za-z0-9_]+):{1,2}$')


def load_scripts():
    files, where = {}, {}
    for f in glob.glob('data/**/*.inc', recursive=True) + glob.glob('data/*.s'):
        lines = [l.split('@')[0].strip() for l in open(f, errors='ignore')]
        files[f] = lines
        for i, l in enumerate(lines):
            m = LABEL.match(l)
            if m:
                where[m.group(1)] = (f, i + 1)
    return files, where


FILES, WHERE = load_scripts()


def run(pos, outcome, depth=0):
    """Follow the script from pos with VAR_RESULT == outcome.
    True when it reaches a removeobject."""
    if pos is None or depth > 12:
        return False
    f, i = pos
    lines = FILES[f]
    while i < len(lines):
        l = lines[i]
        i += 1
        if not l or LABEL.match(l):
            continue
        op, _, rest = l.partition(' ')
        args = [a.strip() for a in rest.split(',')] if rest else []
        if op == 'removeobject':
            return True
        if op in ('end', 'return'):
            return False
        if op == 'goto':
            return run(WHERE.get(args[0]), outcome, depth + 1)
        if op == 'call':
            if run(WHERE.get(args[0]), outcome, depth + 1):
                return True
            continue
        m = re.match(r'^(goto|call)_if_(eq|ne)$', op)
        if m and len(args) == 3 and args[0] == 'VAR_RESULT' and args[1].startswith('B_OUTCOME'):
            taken = (args[1] == outcome) == (m.group(2) == 'eq')
            if taken:
                r = run(WHERE.get(args[2]), outcome, depth + 1)
                if m.group(1) == 'goto' or r:
                    return r
    return False


def after_wild_battle(label, depth=0):
    """Position just after GetBattleOutcome when the script starts a wild battle."""
    if label not in WHERE or depth > 6:
        return None
    f, i = WHERE[label]
    lines = FILES[f]
    wild = False
    for j in range(i, min(i + 80, len(lines))):
        l = lines[j]
        if l.startswith(('setwildbattle', 'seteventmon', 'dowildbattle')):
            wild = True
        if 'GetBattleOutcome' in l:
            return (f, j + 1) if wild else None
        if l == 'end':
            return None
        m = re.match(r'^(goto|call)\s+(\w+)$', l)
        if m:
            r = after_wild_battle(m.group(2), depth + 1)
            if r or m.group(1) == 'goto':
                return r
    return None


def resume_removes(mapdir):
    path = os.path.join(mapdir, 'scripts.inc')
    if not os.path.exists(path):
        return False
    for label in re.findall(r'map_script MAP_SCRIPT_ON_RESUME,\s*(\w+)', open(path).read()):
        pos = WHERE.get(label)
        if run(pos, 'B_OUTCOME_CAUGHT'):
            return True
        # ON_RESUME scripts usually do call_if_set FLAG_SYS_CTRL_OBJ_DELETE, <remover>
        todo = [pos]
        for _ in range(3):
            nxt = []
            for p in todo:
                if not p:
                    continue
                f, i = p
                for l in FILES[f][i:i + 12]:
                    m = re.match(r'^(?:call|goto)(?:_if_set FLAG_SYS_CTRL_OBJ_DELETE,|)\s+(\w+)$', l)
                    if m:
                        if run(WHERE.get(m.group(1)), 'B_OUTCOME_CAUGHT'):
                            return True
                        nxt.append(WHERE.get(m.group(1)))
                    if l in ('end', 'return'):
                        break
            todo = nxt
    return False


def main(verbose=True):
    problems = []
    for mj in sorted(glob.glob('data/maps/*/map.json')):
        mapdir = os.path.dirname(mj)
        objs = json.load(open(mj)).get('object_events', [])
        resume = None
        for o in objs:
            script = o.get('script')
            if not script or o.get('flag') in (None, '0'):
                continue
            pos = after_wild_battle(script)
            if not pos or run(pos, 'B_OUTCOME_CAUGHT'):
                continue
            if resume is None:
                resume = resume_removes(mapdir)
            if not resume:
                problems.append('%s: %s stays on the map after it is caught (no removeobject in the script or ON_RESUME)'
                                % (os.path.basename(mapdir), script))
    if verbose:
        for p in problems:
            print(p)
    return problems


if __name__ == '__main__':
    main()
