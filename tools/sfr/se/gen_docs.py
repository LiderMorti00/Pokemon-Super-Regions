#!/usr/bin/env python3
"""Generate docs/se/pokedex.html: a searchable Pokédex for Super Emerald.

Run from the repo root:  python3 tools/sfr/se/gen_docs.py

Reads the game's own data through the C preprocessor (species, moves,
abilities, learnsets, evolutions) and src/data/wild_encounters.json, so the
page matches what the ROM was built from. Only the wild-encounter headers the
game actually reads are listed (the first header per map; FireRed tables in
Kanto; time-of-day variants per header; the Sinnoh *_PostLeague_Sinnoh tables
that replace the first one after the Sinnoh League, as 'After Sinnoh League').
"""
import json, os, re, subprocess, sys, html
from collections import defaultdict

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')
os.chdir(ROOT)
OUT = 'docs/se/pokedex.html'
CPP = ['arm-none-eabi-cpp', '-iquote', 'include', '-iquote', '.', '-Wno-trigraphs', '-DMODERN=1',
       '-DTESTING=0', '-DEMERALD', '-std=gnu17']

def preprocess(path):
    return subprocess.run(CPP + [path], capture_output=True, text=True, check=True).stdout

def c_eval(expr):
    """Evaluate a small preprocessed C integer expression (ternaries, comparisons)."""
    e = expr.strip().rstrip(',')
    e = re.sub(r'\(\s*(u8|u16|u32|s8|s16|s32)\s*\)', '', e)
    # a ? b : c  ->  (b if a else c), innermost first
    for _ in range(20):
        m = re.search(r'([^?:()]+)\?([^?:()]+):([^?:()]+)', e)
        if not m:
            break
        e = e[:m.start()] + '(%s if %s else %s)' % (m.group(2), m.group(1), m.group(3)) + e[m.end():]
    e = e.replace('&&', ' and ').replace('||', ' or ').replace('!=', '__NE__').replace('!', ' not ').replace('__NE__', '!=')
    try:
        return int(eval(e, {}, {}))
    except Exception:
        return None

def blocks(text, start_marker, key_re):
    """Yield (key, body) for top-level [KEY] = { ... } entries after start_marker."""
    i = text.find(start_marker)
    if i < 0:
        return
    i = text.find('{', i) + 1
    depth = 1
    pat = re.compile(key_re)
    while i < len(text) and depth > 0:
        m = pat.search(text, i)
        if not m:
            return
        j = text.find('{', m.end())
        d, k = 1, j + 1
        while d and k < len(text):
            c = text[k]
            if c == '{': d += 1
            elif c == '}': d -= 1
            elif c == '"':
                k = text.find('"', k + 1)
                while text[k - 1] == '\\':
                    k = text.find('"', k + 1)
            k += 1
        yield m.group(1), text[j:k]
        i = k
        nxt = re.match(r'\s*,?\s*(#[^\n]*\n\s*)*\}', text[i:])
        if nxt:
            return

def strlit(body, field):
    m = re.search(r'\.%s\s*=\s*(?:_|COMPOUND_STRING)?\(\s*((?:"(?:[^"\\]|\\.)*"\s*)+)\)' % field, body)
    if not m:
        return None
    parts = re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(1))
    return ''.join(parts).replace('\\n', ' ').replace('\\', '')

def field(body, name):
    # values end at the next ", .field" or at the end of the line (macro-made
    # entries put a whole species on one line)
    m = re.search(r'\.%s\s*=\s*(.+?)\s*,?\s*(?=,\s*\.\w+\s*=|\n|\}\s*,)' % name, body)
    return m.group(1).strip().rstrip(',') if m else None

def pretty(const, prefix):
    s = const[len(prefix):] if const.startswith(prefix) else const
    return s.replace('_', ' ').title()

# ---------------------------------------------------------------- moves and abilities
mv = preprocess('src/move.c')
moves = {}
for key, body in blocks(mv, 'gMovesInfo[', r'\[(MOVE_\w+)\]\s*='):
    name = strlit(body, 'name')
    if not name:
        continue
    t = field(body, 'type') or 'TYPE_NONE'
    cat = field(body, 'category') or ''
    power = c_eval(field(body, 'power') or '0') or 0
    acc = c_eval(field(body, 'accuracy') or '0') or 0
    moves[key] = {'n': name, 't': pretty(t, 'TYPE_'), 'c': pretty(cat, 'DAMAGE_CATEGORY_')[:4], 'p': power, 'a': acc}

pk = preprocess('src/pokemon.c')
abilities = {}
for key, body in blocks(pk, 'gAbilitiesInfo[', r'\[(ABILITY_\w+)\]\s*='):
    name = strlit(body, 'name')
    if name:
        abilities[key] = {'n': name, 'd': strlit(body, 'description') or ''}

# ---------------------------------------------------------------- learnsets
levelup = {}
for m in re.finditer(r'(s\w+LevelUpLearnset)\[\]\s*=\s*\{(.*?)\n\};', pk, re.S):
    levelup[m.group(1)] = [(int(l), mvk) for mvk, l in re.findall(r'\.move\s*=\s*(MOVE_\w+),\s*\.level\s*=\s*(\d+)', m.group(2))]
teach = {}
for m in re.finditer(r'(s\w+TeachableLearnset)\[\]\s*=\s*\{(.*?)\};', pk, re.S):
    teach[m.group(1)] = [x for x in re.findall(r'MOVE_\w+', m.group(2)) if x not in ('MOVE_UNAVAILABLE', 'MOVE_NONE')]

# ---------------------------------------------------------------- species
species = {}
for key, body in blocks(pk, 'gSpeciesInfo[] =', r'\[(SPECIES_\w+)\]\s*='):
    if key == 'SPECIES_NONE' or key == 'SPECIES_EGG':
        continue
    # resolve simple config ternaries such as (8 >= 5 ? TYPE_FAIRY : TYPE_PSYCHIC)
    tern = re.compile(r'\(\s*(\d+)\s*(>=|<=|==|!=|>|<)\s*(\d+)\s*\?\s*(\w+)\s*:\s*(\w+)\s*\)')
    for _ in range(5):
        body = tern.sub(lambda m: m.group(4) if eval(m.group(1) + m.group(2) + m.group(3)) else m.group(5), body)
    name = strlit(body, 'speciesName')
    stats = [c_eval(field(body, f) or '0') or 0 for f in ('baseHP', 'baseAttack', 'baseDefense', 'baseSpAttack', 'baseSpDefense', 'baseSpeed')]
    if not name or not any(stats):
        continue
    flags = {f: bool(re.search(r'\.%s\s*=\s*(1|TRUE)' % f, body)) for f in ('isMegaEvolution', 'isGigantamax', 'isPrimalReversion', 'isTeraForm', 'isUltraBurst', 'isTotem', 'isCosplayPikachu', 'isCapPikachu')}
    if any(flags.values()):
        continue
    types = re.search(r'\.types\s*=\s*\{\s*(TYPE_\w+)\s*,\s*(TYPE_\w+)\s*\}', body)
    abl = re.search(r'\.abilities\s*=\s*\{([^}]*)\}', body)
    dex = field(body, 'natDexNum') or ''
    lu = field(body, 'levelUpLearnset'); tl = field(body, 'teachableLearnset')
    evos = re.findall(r'\{\s*(EVO_\w+)\s*,\s*([^,]+?)\s*,\s*(SPECIES_\w+)', body.split('.evolutions', 1)[1]) if '.evolutions' in body else []
    species[key] = {
        'n': name,
        'dex': dex,
        's': stats,
        't': sorted(set([pretty(types.group(1), 'TYPE_'), pretty(types.group(2), 'TYPE_')]), key=[pretty(types.group(1), 'TYPE_'), pretty(types.group(2), 'TYPE_')].index) if types else [],
        'ab': [a.strip() for a in abl.group(1).split(',') if a.strip() and a.strip() != 'ABILITY_NONE'] if abl else [],
        'lu': levelup.get(lu, []),
        'tm': teach.get(tl, []),
        'ev': [(e, p.strip(), s) for e, p, s in evos],
        'cat': strlit(body, 'categoryName') or '',
        'desc': strlit(body, 'description') or '',
    }

nat = {}
for m in re.finditer(r'\b(NATIONAL_DEX_\w+)\s*(?:=\s*(\d+))?\s*,', open('include/constants/pokedex.h').read()):
    pass
# National numbers: enum order in include/constants/pokedex.h
enum = open('include/constants/pokedex.h').read()
nd = re.search(r'enum\s+NationalDexOrder\s*\{(.*?)\}', enum, re.S)
if nd:
    for idx, k in enumerate(re.findall(r'\b(NATIONAL_DEX_\w+)', nd.group(1))):
        nat[k] = idx

# ---------------------------------------------------------------- wild locations
maps = {}
for d in os.listdir('data/maps'):
    p = 'data/maps/%s/map.json' % d
    if os.path.exists(p):
        j = json.load(open(p))
        maps[j['id']] = (d, j.get('region_map_section', ''))
secnames = {}
for s in json.load(open('src/data/region_map/region_map_sections.json'))['map_sections']:
    secnames[s['id']] = s.get('name', s['id'])

def region_of(mapdir):
    if mapdir.endswith('_sinnoh'): return 'Sinnoh'
    if mapdir.endswith('_hns'): return 'Johto'
    if mapdir.endswith('_Frlg'):
        return 'Sevii Islands' if re.match(r'(One|Two|Three|Four|Five|Six|Seven)Island|Navel|Birth|Tanoby|MtEmber|Sevault|Water|Resort|Kindle|Bond|Ruin|Pattern|Altering|Lost|Dotted|Trainer|Outcast|Canyon|Tanoby|Green|Memorial|Icefall', mapdir) else 'Kanto'
    return 'Hoenn'

def place_name(mapconst):
    d, sec = maps.get(mapconst, (mapconst, ''))
    base = secnames.get(sec, '').replace('{AQUA}', 'Aqua').replace('{MAGMA}', 'Magma')
    sub = re.sub(r'_(sinnoh|hns|Frlg)$', '', d)
    sub = re.sub(r'([a-z])([A-Z0-9])', r'\1 \2', sub).replace('_', ' ')
    return (base or sub), sub, region_of(d)

# Species aliases (SPECIES_SHELLOS = SPECIES_SHELLOS_WEST...): the tables use either name.
_num, _alias = {}, {}
for m in re.finditer(r'\b(SPECIES_\w+)\s*=\s*(\d+|SPECIES_\w+)\s*,', open('include/constants/species.h').read()):
    (_num if m.group(2).isdigit() else _alias)[m.group(1)] = int(m.group(2)) if m.group(2).isdigit() else m.group(2)
_first = {}
for k, n in _num.items():
    _first.setdefault(n, k)
def canon(k):
    for _ in range(10):
        if k in _alias:
            k = _alias[k]
    return _first.get(_num.get(k), k)

wild = json.load(open('src/data/wild_encounters.json'))['wild_encounter_groups'][0]
TIMES = ('_Morning', '_Day', '_Evening', '_Night')
seen_header = {}
locs = defaultdict(list)   # species -> [ [region, place, map, method, lmin, lmax, time] ]
METHOD = {'land_mons': 'Grass/Cave', 'water_mons': 'Surfing', 'rock_smash_mons': 'Rock Smash', 'hidden_mons': 'Hidden', 'fishing_mons': 'Fishing'}
ROD = {}
SLOTS = {f['type']: len(f['encounter_rates']) for f in wild['fields']}
for f in wild['fields']:
    if f['type'] == 'fishing_mons':
        for rod, idx in f.get('groups', {}).items():
            for i in idx:
                ROD[i] = rod.replace('_', ' ').title()
for e in wild['encounters']:
    lab = e['base_label']
    if 'LeafGreen' in lab:
        continue
    time = 'Any'
    for t in TIMES:
        if lab.endswith(t):
            lab = lab[:-len(t)]; time = t[1:]
    m = e['map']
    post_league = '_PostLeague_' in lab
    if m in seen_header and seen_header[m] != lab and 'ALTERING' not in m and 'PAL_PARK' not in m and not post_league:
        continue  # the game only reads the first header for a map
    if not post_league:
        seen_header[m] = lab
    region_place = place_name(m)
    for kind, label in METHOD.items():
        if kind not in e:
            continue
        for i, mon in enumerate(e[kind]['mons'][:SLOTS[kind]]):
            if mon['species'] == 'SPECIES_NONE':
                continue
            meth = label if kind != 'fishing_mons' else ROD.get(i, 'Fishing')
            sp = canon(mon['species'])
            t = 'After Sinnoh League' if post_league else time
            locs[sp].append([region_place[2], region_place[0], region_place[1], meth, mon['min_level'], mon['max_level'], t, m])

# ---------------------------------------------------------------- output
def compact_locs(rows):
    agg = {}
    for r, place, sub, meth, lo, hi, time, mapc in rows:
        post_league = time == 'After Sinnoh League'
        k = (r, place, sub, meth, mapc, post_league)
        a = agg.setdefault(k, [lo, hi, set()])
        a[0] = min(a[0], lo); a[1] = max(a[1], hi); a[2].add(time)
    out = []
    for (r, place, sub, meth, mapc, post_league), (lo, hi, times) in sorted(agg.items()):
        other = agg.get((r, place, sub, meth, mapc, not post_league))
        if post_league and other is not None and other[:2] == [lo, hi]:
            continue
        tt = '' if 'Any' in times or len(times) >= 3 else '/'.join(sorted(times))
        if not post_league and other is not None and other[:2] != [lo, hi]:
            tt = f'Before Sinnoh League ({tt})' if tt else 'Before Sinnoh League'
        out.append([r, place, sub, meth, lo, hi, tt, mapc])
    return out

data = {'species': [], 'moves': moves, 'abilities': abilities}
for key, sp in species.items():
    num = nat.get(sp['dex'], 0)
    data['species'].append({
        'k': key, 'n': sp['n'], 'num': num, 't': sp['t'], 's': sp['s'],
        'ab': [abilities.get(a, {'n': pretty(a, 'ABILITY_')})['n'] for a in sp['ab']],
        'abk': sp['ab'],
        'lu': [[l, m] for l, m in sp['lu'] if m in moves],
        'tm': [m for m in sp['tm'] if m in moves],
        'ev': [[pretty(e, 'EVO_'), p, s] for e, p, s in sp['ev']],
        'cat': sp['cat'], 'desc': sp['desc'],
        'loc': compact_locs(locs.get(key, [])),
    })
data['species'].sort(key=lambda x: (x['num'] or 99999, x['k']))
names = {s['k']: s['n'] for s in data['species']}
for s in data['species']:
    for e in s['ev']:
        e[2] = names.get(e[2], pretty(e[2], 'SPECIES_'))
        if e[1].startswith('ITEM_'):
            e[1] = pretty(e[1], 'ITEM_')
        elif e[1].startswith('MOVE_') and e[1] in moves:
            e[1] = moves[e[1]]['n']

tpl = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'docs_template.html')).read()
commit = subprocess.run(['git', 'rev-parse', '--short=10', 'HEAD'], capture_output=True, text=True).stdout.strip()
page = tpl.replace('/*DATA*/null', json.dumps(data, separators=(',', ':'))).replace('{{COMMIT}}', html.escape(commit))
os.makedirs(os.path.dirname(OUT), exist_ok=True)
open(OUT, 'w').write(page)
print('%s: %d species, %d with wild locations, %d moves' % (OUT, len(data['species']), sum(1 for s in data['species'] if s['loc']), len(moves)))
