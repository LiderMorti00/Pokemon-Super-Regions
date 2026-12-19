#!/usr/bin/env python3
"""Super Emerald: integration checks that the build doesn't catch.
Run from the repo root:  python3 tools/sfr/se/check_project.py
 - layouts without border size (Porymap with 'Custom Border Size' off)
 - heal locations without respawn map/NPC (Porymap with 'Respawn Map/NPC' off)
 - warps to missing or excluded maps, invalid warp ids, and conflicting destinations on the same tile
 - connections to missing maps / not mirrored
 - objects with unknown graphics
 - duplicate named local object ids and event scripts that do not exist
 - movement/object commands that name an unknown local id
 - unknown visibility flags on map objects
 - duplicated flag / var numbers among the Super Emerald constants
 - Hoenn-only things (secret bases...) outside Hoenn
 - silent Center/Mart music and lamppost halos on their entrances
 - direct trainer battles without a corresponding party
 - PWT: enough different rivals for every cup, generated roster up to date
 - alternate layouts (setmaplayoutindex) drifting away from the map's own layout
 - Super Emerald Pokemon (legendaries...) that the player cannot stand next to
 - script writes to vars that are 0 in this project (FRLG-only vars such as VAR_TEXT_COLOR)
 - double-battle trainers started with a single-battle command
 - key items and HMs followed by an unconditional flag change without a bag-space check
 - gift Pokemon that can go to the PC without telling the player
 - cycling-bridge rails whose end can't be reached (elevation step at the end of the rail)
 - step-on warps (cave entrances, arrow warps) on tiles the player can't step on
 - walkable cells, reachable from a warp, that draw nothing (the player walks into the void)
 - static wild encounters that stay on the map after they are caught (audit_statics.py)
"""
import json, re, glob, os, sys
from collections import defaultdict

bad = []
def err(kind, msg): bad.append((kind, msg))

maps = {}
for f in glob.glob('data/maps/*/map.json'):
    j = json.load(open(f)); maps[j['id']] = j

# Symbols bound by the event assembler. Map JSON references these directly, so
# a typo otherwise survives until a full ROM build (or, for some event kinds,
# until the player enters the map).
event_labels = set()
for f in glob.glob('data/**/*.inc', recursive=True) + glob.glob('data/**/*.s', recursive=True):
    with open(f) as event_file:
        event_labels.update(re.findall(r'^([A-Za-z_]\w*)::?', event_file.read(), re.M))

# Named local ids are generated from map JSON. Unnamed objects receive numeric
# ids and are intentionally ignored here.
all_local_ids = set()
for j in maps.values():
    named_ids = [str(o['local_id']) for o in (j.get('object_events') or []) if o.get('local_id')]
    all_local_ids.update(named_ids)
    counts = defaultdict(int)
    for local_id in named_ids:
        counts[local_id] += 1
    for local_id, count in counts.items():
        if count > 1:
            err('object', '%s defines local id %s %d times' % (j['name'], local_id, count))

# Object, coordinate and background events all carry assembler symbols in the
# same `script` field. Numeric zero is the valid no-script value.
NO_SCRIPT = {'0', '0x0', '0x00', 'NULL'}
for j in maps.values():
    for event_kind, key in (('object', 'object_events'), ('coordinate', 'coord_events'), ('background', 'bg_events')):
        for index, event in enumerate(j.get(key) or []):
            script = str(event.get('script', '0'))
            if script in NO_SCRIPT or script.startswith(('0x', '(')):
                continue
            if script not in event_labels:
                err('script', '%s %s event %d references missing %s' % (j['name'], event_kind, index, script))

# Catch misspelled named ids in the common commands that address map objects.
# A few ids are created at runtime rather than stored in map JSON.
runtime_local_ids = {
    'LOCALID_PLAYER', 'LOCALID_FOLLOWER', 'LOCALID_CAMERA',
    'LOCALID_DAYCARE_MON_0', 'LOCALID_DAYCARE_MON_1',
}
object_commands = r'applymovement|turnobject|removeobject|addobject|setobjectxy|setobjectxyperm|copyobjectxytoperm|setobjectmovementtype'
referenced_local_ids = set()
for f in glob.glob('data/maps/*/scripts.inc') + glob.glob('data/scripts/*.inc'):
    with open(f) as event_file:
        referenced_local_ids.update(re.findall(
            r'^\s*(?:%s)\s+(LOCALID_[A-Z0-9_]+)\b' % object_commands,
            event_file.read(), re.M))
for local_id in sorted(referenced_local_ids - all_local_ids - runtime_local_ids):
    err('object', 'event scripts reference unknown local id %s' % local_id)

# Visibility flags are data rather than assembler operands, so validate them
# independently of the script-symbol pass.
known_flags = set()
for f in glob.glob('include/constants/*.h'):
    with open(f) as constants_file:
        known_flags.update(re.findall(r'^#define\s+(FLAG_\w+)', constants_file.read(), re.M))
for j in maps.values():
    for obj in j.get('object_events') or []:
        flag = str(obj.get('flag', '0'))
        if flag.startswith('FLAG_') and flag not in known_flags:
            err('object', '%s uses unknown visibility flag %s' % (j['name'], flag))

groups = json.load(open('data/maps/map_groups.json'))
in_groups = {m for g in groups['group_order'] for m in groups[g]}
names = {j['name']: j for j in maps.values()}
for n in in_groups:
    if n not in names: err('map', 'map_groups.json lists %s but it has no map.json' % n)

# layouts
lay = json.load(open('data/layouts/layouts.json'))['layouts']
for l in lay:
    if 'id' not in l: continue
    if l.get('layout_version') == 'frlg' and ('border_width' not in l or 'border_height' not in l):
        err('porymap', '%s has no border size (Porymap: Maps > Enable Custom Border Size)' % l['id'])
    tiles = l.get('primary_tileset', '') + l.get('secondary_tileset', '')
    if ('_Hns' in tiles or 'Frlg' in tiles) and l.get('layout_version') != 'frlg':
        err('porymap', '%s uses HnS/FRLG tilesets but has no "layout_version": "frlg" (it will look garbled)' % l['id'])
    for k in ('blockdata_filepath', 'border_filepath'):
        if not os.path.exists(l[k]): err('layout', '%s: missing %s' % (l['id'], l[k]))

# heal locations
for h in json.load(open('src/data/heal_locations.json'))['heal_locations']:
    if 'respawn_map' not in h or 'respawn_npc' not in h:
        if not h['id'].endswith(('_2F',)):
            err('porymap', '%s has no respawn map/NPC (Porymap: Events > Respawn Map/NPC)' % h['id'])
    elif h['respawn_map'] not in maps:
        err('heal', '%s respawns in missing map %s' % (h['id'], h['respawn_map']))

# warps
DYN = {'WARP_ID_DYNAMIC', '0x7F', '127', 'WARP_ID_SECRET_BASE'}
_inc = set(re.findall(r'\.4byte (\w+)', open('data/maps/groups.inc').read())) if os.path.exists('data/maps/groups.inc') else None
# The unused FireRed Navel Rock interiors have no entrance from the playable maps.
unreachable_navel_rock_warps = {
    ('NavelRock_1F_Frlg', 'NavelRock_B1F_Frlg'),
    ('NavelRock_1F_Frlg', 'NavelRock_Exterior_Frlg'),
    ('NavelRock_BasePath_B1F_Frlg', 'NavelRock_Fork_Frlg'),
    ('NavelRock_SummitPath_2F_Frlg', 'NavelRock_Fork_Frlg'),
}
for mid, j in maps.items():
    warp_destinations = {}
    for i, w in enumerate(j.get('warp_events') or []):
        d = w['dest_map']
        wid = str(w['dest_warp_id'])
        tile = (w['x'], w['y'], w['elevation'])
        previous = warp_destinations.setdefault(tile, (d, wid))
        if previous != (d, wid):
            err('warp', '%s warp %d conflicts with another destination at %s' % (j['name'], i, tile))
        if d in ('MAP_DYNAMIC', 'MAP_UNDEFINED'): continue
        if d not in maps:
            err('warp', '%s warp %d (%d,%d) -> missing map %s' % (j['name'], i, w['x'], w['y'], d)); continue
        dest_name = maps[d]['name']
        if _inc is not None and j['name'] in _inc and dest_name not in _inc:
            if (j['name'], dest_name) not in unreachable_navel_rock_warps:
                err('warp', '%s warp %d -> %s, which is excluded from the build' % (j['name'], i, dest_name))
        if wid in DYN: continue
        try: n = int(wid, 0)
        except ValueError: continue
        if not 0 <= n < len(maps[d].get('warp_events') or []):
            err('warp', '%s warp %d (%d,%d) -> %s warp %d, which doesn\'t exist' % (j['name'], i, w['x'], w['y'], d, n))

# one-way warps: A -> B[n] but B[n] leads somewhere else (you appear at the wrong door).
# Mazes and puzzle maps do this on purpose; they're listed here.
ONEWAY_OK = ('LostCave', 'TrickHouse', 'SeafoamIslands', 'DottedHole', 'CaveOfOrigin', 'SeafloorCavern', 'RuinsOfAlph',
             'RocketHideout', 'TurnbackCave', 'LakeVerity', 'LakeValor', 'NationalPark', 'AquaHideout', 'SSAqua',
             'MtSilver', 'BattleDome', 'WorldTournament', 'Lighthouse', 'NewBarkTown', 'EcruteakCity')
for mid, j in maps.items():
    if any(k in j['name'] for k in ONEWAY_OK): continue
    for i, w in enumerate(j.get('warp_events') or []):
        d = w['dest_map']
        if d not in maps: continue
        try: n = int(str(w['dest_warp_id']), 0)
        except ValueError: continue
        ws = maps[d].get('warp_events') or []
        if not 0 <= n < min(len(ws), 127): continue
        if ws[n]['dest_map'] not in (mid, 'MAP_DYNAMIC'):
            err('warp', '%s warp %d -> %s warp %d, but that one leads to %s (wrong door?)' % (j['name'], i, d, n, ws[n]['dest_map']))

# connections
OPP = {'up': 'down', 'down': 'up', 'left': 'right', 'right': 'left', 'dive': 'emerge', 'emerge': 'dive'}
for mid, j in maps.items():
    for c in j.get('connections') or []:
        if c['map'] not in maps:
            err('connection', '%s connects to missing %s' % (j['name'], c['map'])); continue
        back = [x for x in (maps[c['map']].get('connections') or []) if x['map'] == mid and x['direction'] == OPP.get(c['direction'])]
        if not back:
            err('connection', '%s -> %s (%s) is not mirrored' % (j['name'], c['map'], c['direction']))

# object graphics
gfx = set(re.findall(r'\b(OBJ_EVENT_GFX_\w+)', open('include/constants/event_objects.h').read()))
for mid, j in maps.items():
    for o in j.get('object_events') or []:
        g = o.get('graphics_id', '')
        if g.startswith('OBJ_EVENT_GFX_') and g not in gfx and '+' not in g and '(' not in g:
            err('object', '%s: unknown graphics %s' % (j['name'], g))

# duplicated SE flags / vars
for files, pre in ((glob.glob('include/constants/flags_se*.h'), 'FLAG_'), (['include/constants/vars.h'], 'VAR_SE_')):
    seen = defaultdict(set)
    for f in files:
        for name, val in re.findall(r'#define\s+(%s\w+)\s+(0x[0-9A-Fa-f]+)\b' % pre, open(f).read()):
            seen[int(val, 16)].add(name)
    for v, ns in seen.items():
        ns = [n for n in ns if not n.endswith(('_START', '_END'))]
        if len(ns) > 1: err('constants', '%s share 0x%X' % (', '.join(sorted(ns)), v))

# Campaign IDs share the primary save tables with the inherited engine.
from audit_campaign_ids import main as audit_campaign_ids
for problem in audit_campaign_ids():
    err('constants', problem)

# Hoenn-only things outside Hoenn
HOENN_ONLY = r'secretbase|SecretBase|SECRET_BASE'
for mid, j in maps.items():
    reg = j.get('region', '')
    if reg in ('', 'REGION_HOENN') and not mid.endswith(('_SINNOH', '_HNS', '_FRLG')): continue
    for ev in (j.get('object_events') or []) + (j.get('bg_events') or []):
        t = json.dumps(ev)
        if re.search(HOENN_ONLY, t): err('hoenn', '%s: %s' % (j['name'], ev.get('script', ev.get('type'))))

# Music for Pokémon Centers and Marts, including the legacy IDs.
indoor_tracks = {'MUS_POKE_CENTER', 'MUS_RG_POKE_CENTER', 'MUS_DPP_PC', 'MUS_POKE_MART', 'MUS_DPP_MART'}
song_ids = {name: int(number) for name, number in re.findall(
    r'^#define (MUS_\w+)\s+(\d+)\b', open('include/constants/songs.h').read(), re.M
)}
song_table = re.findall(r'^\s*song (\w+),', open('sound/song_table.inc').read(), re.M)
for track in sorted(indoor_tracks):
    index = song_ids[track]
    if index >= len(song_table) or song_table[index] == 'mus_dummy':
        err('music', '%s has no playable song in the table' % track)

# A ball light belongs to a lamppost. Glass doors are illuminated by their palette.
for j in maps.values():
    doors = {
        (w['x'], w['y']) for w in j.get('warp_events', []) or []
        if '_POKEMON_CENTER_' in w['dest_map'] or w['dest_map'].endswith('_MART')
    }
    for obj in j.get('object_events', []) or []:
        if (obj.get('graphics_id') == 'OBJ_EVENT_GFX_LIGHT_SPRITE'
                and str(obj.get('trainer_sight_or_berry_tree_id')) in ('LIGHT_TYPE_BALL', '0')
                and (obj['x'], obj['y']) in doors):
            err('light', '%s has a lamp halo over the shop or center door at (%d,%d)'
                % (j['name'], obj['x'], obj['y']))

# Check direct trainer battles referenced by map and shared event scripts.
trainer_parties = set()
for f in glob.glob('src/data/trainers*.party'):
    with open(f) as party_file:
        trainer_parties.update(re.findall(r'^=== (TRAINER_\w+) ===$', party_file.read(), re.M))

for f in glob.glob('data/maps/*/scripts.inc') + glob.glob('data/scripts/*.inc'):
    with open(f) as scripts:
        trainers = set(re.findall(r'^\s*trainerbattle_\w+\s+(TRAINER_\w+)\b', scripts.read(), re.M))
    for trainer in sorted(trainers - trainer_parties):
        err('trainer', '%s references %s without a party' % (f, trainer))

# An immediate flag change must not mark a failed key item or HM delivery as complete.
# Mystery Gift scripts can preflight the same item and quantity instead.
with open('src/data/items.h') as item_file:
    key_items = set(re.findall(
        r'^    \[(ITEM_\w+)\] =\n    \{(?:(?!^    \},).)*?\.pocket = POCKET_KEY_ITEMS\b',
        item_file.read(), re.M | re.S))

item_command = r'\s+(ITEM_\w+)(?:\s*,\s*(\w+))?'
for f in glob.glob('data/maps/*/scripts.inc') + glob.glob('data/scripts/*.inc'):
    with open(f) as script_file:
        commands = [
            (line_number, command)
            for line_number, line in enumerate(script_file, 1)
            if (command := line.partition('@')[0].strip())
        ]
    for index, (line_number, command) in enumerate(commands[:-1]):
        gift = re.fullmatch('giveitem' + item_command, command)
        if not gift or not (gift[1] in key_items or gift[1].startswith('ITEM_HM_')):
            continue
        following = index + 1
        while following < len(commands) and re.fullmatch(r'[A-Za-z_]\w*::?', commands[following][1]):
            following += 1
        if following == len(commands) or not re.match(r'(?:setflag|clearflag)\s', commands[following][1]):
            continue
        if index >= 2:
            preflight = re.fullmatch('checkitemspace' + item_command, commands[index - 2][1])
            failure_branch = re.match(r'v?goto_if_eq\s+VAR_RESULT,\s*FALSE,', commands[index - 1][1])
            if preflight and preflight[1] == gift[1] and (preflight[2] or '1') == (gift[2] or '1') and failure_branch:
                continue
        err('item', '%s:%d changes a flag after giving %s without checking delivery' % (f, line_number, gift[1]))

# PWT cups: 7 rivals for the LEADERS cups and the CHAMPIONS CUP, 15 for the WORLD CUP
sys.path.insert(0, 'tools/sfr/se')
import importlib
pwt_roster = importlib.import_module('pwt_roster')
pwt_variants = importlib.import_module('pwt_variants')
leaders = {}
for r in pwt_roster.R:
    regs = (r[5] if r[6] == 'L' else '') + pwt_variants.EXTRA_LEADERS.get(r[0], '')
    for c in regs:
        leaders.setdefault(c, set()).add(r[0])
for region, name in (('K', 'KANTO'), ('J', 'JOHTO'), ('H', 'HOENN'), ('S', 'SINNOH'), ('X', 'KALOS')):
    if len(leaders.get(region, ())) < 7:
        err('pwt', '%s LEADERS cup: only %d leaders' % (name, len(leaders.get(region, ()))))
if len(set(pwt_variants.CHAMPIONS_CUP)) < 7:
    err('pwt', 'CHAMPIONS CUP: %d champions' % len(set(pwt_variants.CHAMPIONS_CUP)))
world = {r[0] for r in pwt_roster.R if r[6] in 'LECG'} | set(pwt_variants.EXTRA_LEADERS)
if len(world) < 15:
    err('pwt', 'WORLD CUP: only %d trainers' % len(world))
# The trainer enum and the facility classes follow the roster order (SE_PwtFacilityClassGfx relies on it)
_keys = [r[0] for r in pwt_roster.R]
if re.findall(r'SE_PWT_TRAINER_(\w+),', open('include/constants/se_pwt.h').read()) != _keys:
    err('pwt', 'include/constants/se_pwt.h: SE_PWT_TRAINER_* enum differs from pwt_roster.py')
if re.findall(r'FACILITY_CLASS_SE_(\w+),', open('include/constants/trainers.h').read()) != _keys:
    err('pwt', 'include/constants/trainers.h: FACILITY_CLASS_SE_* differ from pwt_roster.py')
import subprocess, tempfile, shutil
gen = 'src/data/battle_frontier/se_pwt.h'
before = open(gen).read()
r = subprocess.run([sys.executable, 'tools/sfr/se/pwt_gen_data.py'], capture_output=True, text=True)
after = open(gen).read()
if r.returncode != 0:
    err('pwt', 'pwt_gen_data.py failed: ' + (r.stderr or r.stdout).strip())
elif after != before:
    open(gen, 'w').write(before)
    err('pwt', '%s is out of date: run tools/sfr/se/pwt_gen_data.py' % gen)

# Alternate layouts swapped in by setmaplayoutindex keep the map's own tiles outside the part that
# changes. When the main layout is edited and the alternate isn't, the old tiles come back
# (Route 111 without the Mirage Tower showed vanilla sand edges and a blue block over the Desert
# Ruins). The number of differing tiles is pinned; re-sync the alternate and update it here.
ALT_LAYOUT_DIFFS = {
    ('LAYOUT_ROUTE111', 'LAYOUT_ROUTE111_NO_MIRAGE_TOWER'): 18,
    ('LAYOUT_ROUTE130', 'LAYOUT_ROUTE130_MIRAGE_ISLAND'): 955,
    ('LAYOUT_ROUTE131', 'LAYOUT_ROUTE131_SKY_PILLAR'): 332,
    ('LAYOUT_SOOTOPOLIS_CITY', 'LAYOUT_SOOTOPOLIS_CITY_LEGENDS_BATTLE'): 637,
    ('LAYOUT_SEAFOAM_ISLANDS_B3F', 'LAYOUT_SEAFOAM_ISLANDS_B3F_CURRENT_STOPPED'): 92,
    ('LAYOUT_SEAFOAM_ISLANDS_B4F', 'LAYOUT_SEAFOAM_ISLANDS_B4F_CURRENT_STOPPED'): 176,
    ('LAYOUT_SKY_PILLAR_1F', 'LAYOUT_SKY_PILLAR_1F_CLEAN'): 21,
    ('LAYOUT_SKY_PILLAR_2F', 'LAYOUT_SKY_PILLAR_2F_CLEAN'): 51,
    ('LAYOUT_SKY_PILLAR_3F', 'LAYOUT_SKY_PILLAR_3F_CLEAN'): 16,
    ('LAYOUT_SKY_PILLAR_4F', 'LAYOUT_SKY_PILLAR_4F_CLEAN'): 42,
    ('LAYOUT_SKY_PILLAR_5F', 'LAYOUT_SKY_PILLAR_5F_CLEAN'): 15,
    ('LAYOUT_SKY_PILLAR_TOP', 'LAYOUT_SKY_PILLAR_TOP_CLEAN'): 155,
    ('LAYOUT_SHOAL_CAVE_LOW_TIDE_INNER_ROOM', 'LAYOUT_SHOAL_CAVE_HIGH_TIDE_INNER_ROOM'): 772,
    ('LAYOUT_SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM', 'LAYOUT_SHOAL_CAVE_HIGH_TIDE_ENTRANCE_ROOM'): 565,
    ('LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB', 'LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB_WITH_TABLE'): 8,
    ('LAYOUT_SOOTOPOLIS_CITY_MYSTERY_EVENTS_HOUSE_1F', 'LAYOUT_SOOTOPOLIS_CITY_MYSTERY_EVENTS_HOUSE_1F_STAIRS_UNBLOCKED'): 15,
    ('LAYOUT_SEVEN_ISLAND_HOUSE_ROOM1', 'LAYOUT_SEVEN_ISLAND_HOUSE_ROOM1_DOOR_OPEN'): 17,
    ('LAYOUT_THREE_ISLAND_DUNSPARCE_TUNNEL', 'LAYOUT_THREE_ISLAND_DUNSPARCE_TUNNEL_DUG_OUT'): 152,
    ('LAYOUT_LAKE_OF_RAGE_HNS', 'LAYOUT_LAKE_OF_RAGE_LOW_TIDE_HNS'): 1178,
}
layouts_by_id = {l['id']: l for l in lay if 'id' in l}
for d in glob.glob('data/maps/*/scripts.inc'):
    j = json.load(open(os.path.join(os.path.dirname(d), 'map.json')))
    for alt in set(re.findall(r'^\s*setmaplayoutindex\s+(LAYOUT_\w+)', open(d).read(), re.M)):
        base = j['layout']
        if alt == base: continue
        b, a = layouts_by_id.get(base), layouts_by_id.get(alt)
        if not b or not a: continue
        if (b['width'], b['height']) != (a['width'], a['height']):
            err('layout', '%s and %s have different sizes' % (base, alt)); continue
        bb = open(b['blockdata_filepath'], 'rb').read(); ab = open(a['blockdata_filepath'], 'rb').read()
        n = sum(1 for i in range(0, len(bb), 2) if bb[i:i + 2] != ab[i:i + 2])
        want = ALT_LAYOUT_DIFFS.get((base, alt))
        if want is None:
            err('layout', '%s -> %s: %d tiles differ, add the pair to ALT_LAYOUT_DIFFS' % (base, alt, n))
        elif n != want:
            err('layout', '%s and %s differ in %d tiles (expected %d): edit both layouts together' % (base, alt, n, want))

# Pokemon placed by Super Emerald (legendaries, gifts) must have a free tile next to them.
for j in maps.values():
    l = layouts_by_id.get(j.get('layout'))
    if not l or not os.path.exists(l.get('blockdata_filepath', '')): continue
    bd = open(l['blockdata_filepath'], 'rb').read(); W, H = l['width'], l['height']
    def passable(x, y):
        return 0 <= x < W and 0 <= y < H and ((int.from_bytes(bd[(y * W + x) * 2:(y * W + x) * 2 + 2], 'little') >> 10) & 3) == 0
    for o in j.get('object_events') or []:
        g = o.get('graphics_id', ''); sc = str(o.get('script', ''))
        if not sc.startswith('SE_') or not ('SPECIES' in g): continue
        if not any(passable(o['x'] + dx, o['y'] + dy) for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
            err('object', '%s: %s at (%d,%d) has no free tile next to it' % (j['name'], sc, o['x'], o['y']))

# Writes to vars whose value is 0 here (FRLG vars Super Emerald doesn't keep) go nowhere, and
# copyvar/copyvarifnotzero into one stops the game with an assertion in debug builds.
import subprocess as _sp
try:
    dm = _sp.run(['cpp', '-dM', '-Iinclude', '-include', 'include/constants/global.h', 'include/constants/vars.h'],
                 capture_output=True, text=True).stdout
except OSError:
    dm = ''
zero_vars = set(re.findall(r'^#define (VAR_\w+) (?:0|0x0+)$', dm, re.M))
if zero_vars:
    for f in glob.glob('data/maps/*/scripts.inc') + glob.glob('data/scripts/*.inc'):
        for n, line in enumerate(open(f), 1):
            m = re.match(r'\s*(setvar|addvar|subvar|copyvar|copyvarifnotzero|specialvar|random|getplayerxy)\s+(VAR_\w+)', line)
            if m and m.group(2) in zero_vars:
                err('var', '%s:%d: %s writes %s, which is 0 in this project' % (f, n, m.group(1), m.group(2)))

# The same TM lying twice in one region (Sinnoh had an ITEM_TM_<MOVE> ball next to each ITEM_TMxx
# ball). Balls hidden with FLAG_SE_DUPLICATE_ITEM_REMOVED and balls sharing one flag don't count.
_tm_src = open('include/constants/tms_hms.h').read()
_tms = re.findall(r'F\((\w+)\)', _tm_src[_tm_src.find('FOREACH_TM'):_tm_src.find('FOREACH_HM')])
_tm_num = {('ITEM_TM_' + m): i + 1 for i, m in enumerate(_tms)}
_tm_num.update({'ITEM_TM%02d' % i: i for i in range(1, 101)})
_seen_tm = {}
for j in maps.values():
    region = j['name'].rsplit('_', 1)[-1] if j['name'].endswith(('_sinnoh', '_hns', '_Frlg')) else 'hoenn'
    for o in j.get('object_events') or []:
        it = str(o.get('trainer_sight_or_berry_tree_id'))
        if 'ITEM_BALL' not in o.get('graphics_id', '') or it not in _tm_num: continue
        if o.get('flag') == 'FLAG_SE_DUPLICATE_ITEM_REMOVED': continue
        key = (region, _tm_num[it])
        prev = _seen_tm.get(key)
        if prev and prev[1] != o.get('flag'):
            err('item', 'TM%02d is in two %s balls: %s and %s (%d,%d)' % (_tm_num[it], region, prev[0], j['name'], o['x'], o['y']))
        _seen_tm.setdefault(key, (j['name'], o.get('flag')))

# The same item in two visible balls of one map, any item. The TM check above misses other items
# written under two names (ITEM_UP_GRADE is ITEM_UPGRADE) and balls whose item is in their script
# (FRLG/HnS finditem). _DUP_OK lists maps where the repeat is a real second reward.
_alias = dict(re.findall(r'^\s+(ITEM_\w+) = (ITEM_\w+),', open('include/constants/items.h').read(), re.M))
_alias.update({k: 'ITEM_TM%02d' % v for k, v in _tm_num.items()})
_ball_item = {}
_empty_pickup_scripts = set()
for f in glob.glob('data/maps/*/scripts.inc') + glob.glob('data/scripts/*.inc'):
    cur = None
    first_command = False
    for line in open(f):
        m = re.match(r'^(\w+)::?', line)
        if m:
            cur = m.group(1)
            first_command = True
            continue
        command = line.strip().split('@', 1)[0].strip()
        if first_command and command:
            first_command = False
            if command in ('end', 'return'):
                _empty_pickup_scripts.add(cur)
        m = re.match(r'\s*finditem (ITEM_\w+)', line)
        if m and cur: _ball_item.setdefault(cur, m.group(1))
_DUP_OK = {('GreatMarsh_sinnoh', 'ITEM_POKE_BALL'), ('GreatMarsh_sinnoh', 'ITEM_GREAT_BALL'),
           ('Route119', 'ITEM_ELIXIR'), ('Route119', 'ITEM_HYPER_POTION'),
           ('Route212_South_sinnoh', 'ITEM_PP_UP'), ('ViridianForest_Frlg', 'ITEM_POTION'),
           ('RuinsOfAlph_PuzzleAndRewardChambers_hns', 'ITEM_HEAL_POWDER')}
for j in maps.values():
    seen = {}
    for o in j.get('object_events') or []:
        graphics = o.get('graphics_id', '')
        if o.get('flag') == 'FLAG_SE_DUPLICATE_ITEM_REMOVED':
            continue
        if (graphics in ('OBJ_EVENT_GFX_ITEM_BALL', 'OBJ_EVENT_GFX_ITEM_BALL_HNS', 'OBJ_EVENT_GFX_POKE_BALL')
                and str(o.get('flag', '')).startswith('FLAG_ITEM_')
                and o.get('script') in _empty_pickup_scripts):
            err('item', '%s (%d,%d): visible item has an empty pickup script' % (j['name'], o['x'], o['y']))
        if 'ITEM_BALL' not in graphics:
            continue
        it = str(o.get('trainer_sight_or_berry_tree_id'))
        if not it.startswith('ITEM_'): it = _ball_item.get(o.get('script'), '')
        it = _alias.get(it, it)
        if not it or (j['name'], it) in _DUP_OK: continue
        prev = seen.get(it)
        if prev and prev[2] != o.get('flag'):
            err('item', '%s: two visible %s balls, (%d,%d) and (%d,%d)' % (j['name'], it, prev[0], prev[1], o['x'], o['y']))
        seen.setdefault(it, (o['x'], o['y'], o.get('flag')))

# A pushable boulder that falls through a hole clears the flag in its trainer_type field and
# so shows the boulder on the floor below. That boulder must exist (Ice Path B2F lost its four).
_flags_used = {o.get('flag') for j in maps.values() for o in (j.get('object_events') or [])}
for j in maps.values():
    for o in j.get('object_events') or []:
        t = str(o.get('trainer_type', ''))
        if t.startswith('FLAG_') and t not in _flags_used:
            err('object', '%s (%d,%d): boulder reveals %s but no object uses that flag' % (j['name'], o['x'], o['y'], t))

# src/se_duplicate_items.c hides the ball that stays when the removed ball's old flag is set, so
# no object may use those old flags any more.
_old_dup = set(re.findall(r'\{ (FLAG_\w+),', open('src/se_duplicate_items.c').read()))
for j in maps.values():
    for o in j.get('object_events') or []:
        if o.get('flag') in _old_dup:
            err('item', '%s (%d,%d) uses %s, the old flag of a removed duplicate ball' % (j['name'], o['x'], o['y'], o['flag']))


# A trainer whose party is a double battle (the HGSS pairs on FireRed spots) must be started with a
# double command: with trainerbattle_single it ignores a player with one usable Pokemon when seen
# and starts a 2-on-1 double when spoken to.
_dbl = set()
for f in glob.glob('src/data/trainers*.party'):
    cur = None
    for line in open(f):
        m = re.match(r'=== (TRAINER_\w+) ===', line)
        if m: cur = m.group(1)
        if cur and re.match(r'Double Battle:\s*Yes', line): _dbl.add(cur)
for f in sorted(glob.glob('data/maps/*/scripts.inc') + glob.glob('data/scripts/*.inc')):
    for n, line in enumerate(open(f), 1):
        m = re.match(r'\s*(trainerbattle\w*)\s+(TRAINER_\w+)', line)
        if m and m.group(2) in _dbl and 'double' not in m.group(1) and 'two_trainers' not in m.group(1):
            err('trainer', '%s:%d: %s is a double battle but uses %s' % (f, n, m.group(2), m.group(1)))

# givemon sends the Pokemon to the PC when the party is full. Each gift must refuse first
# (getpartysize / room checks), handle MON_GIVEN_TO_PC, or call a routine that does.
_gift_ok = ('MON_GIVEN_TO_PC', 'TransferredToPC', 'BaseMonReceived', 'StarterReceived', 'GiftMon', 'ReceivedGift', 'Hitmon', 'ReceiveLapras', 'GetEevee', 'NicknameMon', 'CheckReceivedMon', 'RowanGave')
for f in sorted(glob.glob('data/maps/*/scripts.inc') + glob.glob('data/scripts/*.inc')):
    if f.endswith('debug.inc'): continue
    L = open(f).read().split('\n')
    for i, l in enumerate(L):
        if not re.match(r'\s*givemon\b', l): continue
        before = '\n'.join(L[max(0, i - 14):i]); after = '\n'.join(L[i + 1:i + 12])
        if 'PARTY_SIZE' in before or 'ScriptHasRoomFor' in before or any(k in after for k in _gift_ok): continue
        err('gift', '%s:%d: %s can go to the PC without a message' % (f, i + 1, l.strip()))
for f, label in (('data/scripts/se_quests4.inc', 'SE_EventScript_BaseMonReceived::'),
                 ('data/scripts/se_dexfill.inc', 'SE_EventScript_StarterReceived::'),
                 ('data/scripts/se_sinnoh.inc', 'SE_EventScript_RowanGave::')):
    s = open(f).read(); body = s[s.find(label):s.find(label) + 400]
    if 'MON_GIVEN_TO_PC' not in body.split('return')[0].split('release')[0]:
        err('gift', '%s: %s does not say when the Pokemon went to the PC' % (f, label[:-2]))

# Cycling bridges (Sinnoh): rails on the multi-level elevation are ridden at elevation 4. Where the
# rail ends, the next tile must be walkable at elevation 4 (or 0/15), or the bridge can't be reached
# (Route 228 had a sand row at elevation 3 there after a map edit).
def _attrs(ts):
    for f in glob.glob('src/data/tilesets/headers*.h'):
        pass
    return None
_ts_attr = {}
for f in glob.glob('data/tilesets/*/*/metatile_attributes.bin'):
    _ts_attr[os.path.dirname(f)] = open(f, 'rb').read()
_ts_dir = {}
for f in glob.glob('src/data/tilesets/metatiles.h'):
    for m in re.finditer(r'(gMetatileAttributes_\w+)\[\] = INCBIN_U16\("(data/tilesets/[^"]+)/metatile_attributes.bin"\)', open(f).read()):
        _ts_dir[m.group(1)] = m.group(2)
_ts_hdr = {}
for f in glob.glob('src/data/tilesets/headers*.h'):
    for m in re.finditer(r'const struct Tileset (gTileset_\w+) =\s*\{(.*?)\};', open(f).read(), re.S):
        a = re.search(r'\.metatileAttributes = (gMetatileAttributes_\w+)', m.group(2))
        if a and a.group(1) in _ts_dir: _ts_hdr[m.group(1)] = _ts_dir[a.group(1)]
_layouts = {l['id']: l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if 'id' in l}
for j in maps.values():
    if not j['name'].endswith('_sinnoh'): continue
    l = _layouts.get(j['layout'])
    if not l or l.get('primary_tileset') not in _ts_hdr or l.get('secondary_tileset') not in _ts_hdr: continue
    pa = _ts_attr.get(_ts_hdr[l['primary_tileset']], b''); sa = _ts_attr.get(_ts_hdr[l['secondary_tileset']], b'')
    blk = open(l['blockdata_filepath'], 'rb').read(); W, H = l['width'], l['height']
    def tile(x, y):
        if not (0 <= x < W and 0 <= y < H): return None
        v = int.from_bytes(blk[(y * W + x) * 2:(y * W + x) * 2 + 2], 'little'); mt = v & 0x3ff
        a = pa[mt * 2:mt * 2 + 2] if mt < 512 else sa[(mt - 512) * 2:(mt - 512) * 2 + 2]
        return (a[0] if a else 0, (v >> 10) & 3, v >> 12)
    for y in range(H):
        for x in range(W):
            b, col, el = tile(x, y)
            if b not in (0xD5, 0xD6) or el != 4: continue
            for dx, dy in (((0, 1), (0, -1)) if b == 0xD5 else ((1, 0), (-1, 0))):
                n = tile(x + dx, y + dy)
                if n is None or n[0] in (0xD5, 0xD6) or n[1]: continue
                if n[2] not in (0, 4, 15):
                    err('bridge', '%s: rail (%d,%d) ends next to (%d,%d) at elevation %d' % (j['name'], x, y, x + dx, y + dy, n[2]))


# Cave entrances / non-animated doors (MB 0x60), ladders (0x61) and arrow warps (0x62-0x65) fire
# when the player stands on the tile, so the tile must be passable. (Route 204's Ravaged Path
# entrance, the Pokemon Mansion and Snowpoint Temple doors were solid.) Animated doors (0x69)
# open from the tile in front and are solid on purpose. Emerald-format layouts only.
for j in maps.values():
    if not j.get('warp_events') or (_inc is not None and j['name'] not in _inc): continue
    l = _layouts.get(j['layout'])
    if not l or l.get('primary_tileset') not in _ts_hdr or l.get('secondary_tileset') not in _ts_hdr: continue
    pa = _ts_attr.get(_ts_hdr[l['primary_tileset']], b''); sa = _ts_attr.get(_ts_hdr[l['secondary_tileset']], b'')
    fr = l.get('layout_version') == 'frlg'; ww, npri = (4, 640) if fr else (2, 512)
    blk = open(l['blockdata_filepath'], 'rb').read(); W = l['width']
    for w in j['warp_events']:
        x, y = w['x'], w['y']
        if not (0 <= x < W and 0 <= y < l['height']): continue
        v = int.from_bytes(blk[(y * W + x) * 2:(y * W + x) * 2 + 2], 'little'); mt = v & 0x3ff
        a = pa[mt * ww:mt * ww + ww] if mt < npri else sa[(mt - npri) * ww:(mt - npri) * ww + ww]
        b = (int.from_bytes(a, 'little') & (0x1ff if fr else 0xff)) if a else 0
        if 0x60 <= b <= 0x65 and (v >> 10) & 3:
            err('warp', '%s: warp at (%d,%d) is a step-on warp (behavior 0x%02X) on a solid tile' % (j['name'], x, y, b))

# Exterior shop and Center doors can be displaced by facade edits, and a sign event on the
# door can intercept A. Check both the actual metatile and where the sign is placed.
for j in maps.values():
    if j['map_type'] not in {'MAP_TYPE_TOWN', 'MAP_TYPE_CITY', 'MAP_TYPE_ROUTE', 'MAP_TYPE_OCEAN_ROUTE'}:
        continue
    if _inc is not None and j['name'] not in _inc:
        continue
    layout = _layouts.get(j['layout'])
    if not layout or not all(layout.get(key) in _ts_hdr for key in ('primary_tileset', 'secondary_tileset')):
        continue
    doors = [warp for warp in j.get('warp_events') or []
             if re.search(r'_POKEMON_CENTER_1F(?:_|$)|_MART(?:_|$)', warp['dest_map'])]
    if not doors:
        continue
    signs = {(bg['x'], bg['y']) for bg in j.get('bg_events') or [] if bg['type'] == 'sign'}
    tiles = open(layout['blockdata_filepath'], 'rb').read()
    primary, secondary = (_ts_attr[_ts_hdr[layout[key]]] for key in ('primary_tileset', 'secondary_tileset'))
    frlg = layout.get('layout_version') == 'frlg'
    stride, first_secondary = (4, 640) if frlg else (2, 512)
    for warp in doors:
        x, y = warp['x'], warp['y']
        if not (0 <= x < layout['width'] and 0 <= y < layout['height']):
            continue
        index = 2 * (y * layout['width'] + x)
        metatile = int.from_bytes(tiles[index:index + 2], 'little') & 0x3ff
        attrs = primary if metatile < first_secondary else secondary
        offset = (metatile % first_secondary) * stride
        behavior = int.from_bytes(attrs[offset:offset + stride], 'little') & (0x1ff if frlg else 0xff)
        if behavior not in {0x60, 0x62, 0x63, 0x64, 0x65, 0x69}:
            err('warp', f"{j['name']}: shop/Center warp at ({x},{y}) has no door or entrance behavior")
        if (x, y) in signs:
            err('warp', f"{j['name']}: shop/Center warp at ({x},{y}) overlaps a sign")

# Sinnoh stairs that are plain floor tiles (normal/cave/grass behaviors below 0x0D, passable) never fire their warp: the
# player walks over them. Galactic HQ and Lost Tower had such stairs. They need a coord trigger
# on the tile that runs `warp`. The Pokemon League room entrances are arrival points only
# (no way back during the League run), so warp 0 of those rooms is allowed. The Iceberg Ruins
# entrance (sign script) and the Hall of Origin warp (altar script) are entered by script.
for j in maps.values():
    if not j['name'].endswith('_sinnoh') or not j.get('warp_events') or (_inc is not None and j['name'] not in _inc): continue
    l = _layouts.get(j['layout'])
    if not l or l.get('primary_tileset') not in _ts_hdr or l.get('secondary_tileset') not in _ts_hdr: continue
    pa = _ts_attr.get(_ts_hdr[l['primary_tileset']], b''); sa = _ts_attr.get(_ts_hdr[l['secondary_tileset']], b'')
    blk = open(l['blockdata_filepath'], 'rb').read(); W = l['width']
    trig = {(c['x'], c['y']) for c in j.get('coord_events') or []}
    for i, w in enumerate(j['warp_events']):
        x, y = w['x'], w['y']
        if not (0 <= x < W and 0 <= y < l['height']) or (x, y) in trig: continue
        if i == 0 and re.match(r'PokemonLeague_\w+Room_sinnoh$', j['name']): continue
        if w['dest_map'] in ('MAP_ICEBERG_RUINS_SINNOH', 'MAP_HALL_OF_ORIGIN_SINNOH'): continue
        v = int.from_bytes(blk[(y * W + x) * 2:(y * W + x) * 2 + 2], 'little'); mt = v & 0x3ff
        a = pa[mt * 2:mt * 2 + 2] if mt < 512 else sa[(mt - 512) * 2:(mt - 512) * 2 + 2]
        if a and a[0] < 0x0D and not (v >> 10) & 3:
            err('warp', '%s: warp %d at (%d,%d) is on a plain floor tile and has no trigger, so it never fires' % (j['name'], i, x, y))

# Whiteout respawn (Gen 4+ cutscene): a heal location whose respawn map has a nurse with a local
# id must name that nurse, and the player must appear right in front of her (two tiles below).
# Johto centers had LOCALID_NONE (Porymap dropped the data), so a whiteout left the player
# outside the center without the nurse scene, unlike the other regions.
_hl = json.load(open('src/data/heal_locations.json'))['heal_locations']
_byid = {j['id']: j for j in maps.values()}
for h in _hl:
    rm = _byid.get(h.get('respawn_map'))
    if not rm: continue
    nurses = [o for o in rm.get('object_events') or [] if 'NURSE' in (o.get('local_id') or '')]
    if not nurses: continue
    if h.get('respawn_npc', 'LOCALID_NONE') == 'LOCALID_NONE':
        err('heal', '%s: %s has a nurse but respawn_npc is LOCALID_NONE (no whiteout scene)' % (h['id'], rm['name'])); continue
    n = [o for o in nurses if o.get('local_id') == h['respawn_npc']]
    if not n:
        err('heal', '%s: respawn_npc %s is not an object of %s' % (h['id'], h['respawn_npc'], rm['name'])); continue
    if (h.get('respawn_x', 7), h.get('respawn_y', 4)) != (n[0]['x'], n[0]['y'] + 2):
        err('heal', '%s: respawn point (%d,%d) is not in front of the nurse at (%d,%d)' % (h['id'], h.get('respawn_x', 7), h.get('respawn_y', 4), n[0]['x'], n[0]['y']))

# Alternate layouts (setmaplayoutindex) must exist and have the same size as the map's own
# layout, or the events and connections of the map no longer match the blocks.
_bydir = {}
for f in glob.glob('data/maps/*/map.json'):
    _bydir[os.path.basename(os.path.dirname(f))] = json.load(open(f))
for d, j in _bydir.items():
    p = 'data/maps/%s/scripts.inc' % d
    if not os.path.exists(p): continue
    for lid in re.findall(r'setmaplayoutindex\s+(\w+)', open(p).read()):
        a, b = _layouts.get(j['layout']), _layouts.get(lid)
        if not b: err('layout', '%s: setmaplayoutindex %s does not exist' % (d, lid)); continue
        if a and (a['width'], a['height']) != (b['width'], b['height']):
            err('layout', '%s: %s is %dx%d but the map layout is %dx%d' % (d, lid, b['width'], b['height'], a['width'], a['height']))

def _tilefn(l):
    if not l or l.get('primary_tileset') not in _ts_hdr or l.get('secondary_tileset') not in _ts_hdr: return None
    pa = _ts_attr.get(_ts_hdr[l['primary_tileset']], b''); sa = _ts_attr.get(_ts_hdr[l['secondary_tileset']], b'')
    fr = l.get('layout_version') == 'frlg'; ww, npri = (4, 640) if fr else (2, 512)
    blk = open(l['blockdata_filepath'], 'rb').read(); W, H = l['width'], l['height']
    def tile(x, y):
        if not (0 <= x < W and 0 <= y < H): return None
        v = int.from_bytes(blk[(y * W + x) * 2:(y * W + x) * 2 + 2], 'little'); mt = v & 0x3ff
        a = pa[mt * ww:mt * ww + ww] if mt < npri else sa[(mt - npri) * ww:(mt - npri) * ww + ww]
        return ((int.from_bytes(a, 'little') & (0x1ff if fr else 0xff)) if a else 0, (v >> 10) & 3, v >> 12)
    return tile

# Stair triggers added by Super Emerald must stay on their warp tile. (Mt. Coronet 4F: the exit
# was moved to (47,11) but the trigger stayed in the corridor and warped the player early.)
for d, j in _bydir.items():
    ws = {(w['x'], w['y']) for w in j.get('warp_events') or []}
    for c in j.get('coord_events') or []:
        if 'SEStairs' in (c.get('script') or '') and (c['x'], c['y']) not in ws:
            err('warp', '%s: stair trigger %s at (%d,%d) is not on a warp tile' % (d, c['script'], c['x'], c['y']))

# Sinnoh shallow water at elevation 1 next to walkable shallow water at elevation 3: the player on
# the shallow strip can neither walk onto it nor start Surf there (Route 223, Raja's report).
_MB = re.findall(r'^\s+(MB_\w+)', open('include/constants/metatile_behaviors.h').read(), re.M)
_SH = _MB.index('MB_SHALLOW_WATER')
for d, j in _bydir.items():
    if not d.endswith('_sinnoh') or (_inc is not None and d not in _inc): continue
    tile = _tilefn(_layouts.get(j['layout']))
    if not tile: continue
    l = _layouts[j['layout']]
    for y in range(l['height']):
        for x in range(l['width']):
            b, col, el = tile(x, y)
            if b != _SH or col or el != 1: continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                n = tile(x + dx, y + dy)
                if n and n[0] == _SH and not n[1] and n[2] == 3:
                    err('surf', '%s: shallow water (%d,%d) at elevation 1 next to shallow water at elevation 3' % (d, x, y)); break

# Item balls closed in by solid tiles (hedges, trees, cliffs) with no warp inside: they can't be
# picked up (Valor Lakefront, Raja's report). Objects (cut trees, rocks) count as passable.
_POCKET_OK = {
    ('Route110_TrickHousePuzzle3', 1, 2),     # Trick House: opened by the puzzle doors
    ('PokemonMansion_1F_Frlg', 34, 31),       # behind the gates opened by the statue switch (user's layout, Dec 2026)
}
for d, j in _bydir.items():
    if _inc is not None and d not in _inc: continue
    balls = [o for o in j.get('object_events') or [] if 'ITEM_BALL' in o.get('graphics_id', '')]
    if not balls: continue
    tile = _tilefn(_layouts.get(j['layout']))
    if not tile: continue
    warps = {(w['x'], w['y']) for w in j.get('warp_events') or []}
    for o in balls:
        if (d, o['x'], o['y']) in _POCKET_OK: continue
        seen = {(o['x'], o['y'])}; todo = [(o['x'], o['y'])]; opened = False
        while todo and len(seen) <= 40 and not opened:
            x, y = todo.pop()
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                n = (x + dx, y + dy); a = tile(*n)
                if a is None or (a[1] and a[0] != 0): opened = True; break
                if n in seen or a[1]: continue
                seen.add(n); todo.append(n)
        if not opened and len(seen) <= 40 and not (seen & warps):
            err('item', '%s: item ball at (%d,%d) is closed in (%d tiles, no way in)' % (d, o['x'], o['y'], len(seen)))

# Rails drawn over a path or water that the player crosses underneath (multi-level elevation 15)
# must be on the top layer, or a walking or surfing player is drawn on top of the bridge
# (Route 212 South, Raja/LiderMorti00 review). Rails used only on the bridge level don't matter.
_mtfile = {}
for f in glob.glob('src/data/tilesets/metatiles.h'):
    for m in re.finditer(r'(gMetatiles_\w+)\[\] = INCBIN_U16\("(data/tilesets/[^"]+)/metatiles.bin"\)', open(f).read()):
        _mtfile[m.group(1)] = m.group(2)
_ts_mt = {}
for f in glob.glob('src/data/tilesets/headers*.h'):
    for m in re.finditer(r'const struct Tileset (gTileset_\w+) =\s*\{(.*?)\};', open(f).read(), re.S):
        a = re.search(r'\.metatiles = (gMetatiles_\w+)', m.group(2))
        if a and a.group(1) in _mtfile: _ts_mt[m.group(1)] = _mtfile[a.group(1)]
_railseen = set()
for d, j in _bydir.items():
    if not d.endswith('_sinnoh'): continue
    l = _layouts.get(j['layout'])
    if not l or l.get('layout_version') == 'frlg' or l.get('primary_tileset') not in _ts_mt or l.get('secondary_tileset') not in _ts_mt: continue
    tile = _tilefn(l)
    if not tile: continue
    blk = open(l['blockdata_filepath'], 'rb').read()
    for i in range(0, len(blk), 2):
        v = int.from_bytes(blk[i:i + 2], 'little')
        if v >> 12 != 15: continue
        x, y = (i // 2) % l['width'], (i // 2) // l['width']
        if tile(x, y)[0] not in (0xD5, 0xD6): continue
        mt = v & 0x3ff; ts = l['primary_tileset'] if mt < 512 else l['secondary_tileset']; k = mt if mt < 512 else mt - 512
        if (ts, k) in _railseen: continue
        _railseen.add((ts, k))
        raw = open(_ts_mt[ts] + '/metatiles.bin', 'rb').read()[k * 24:k * 24 + 24]
        top = [int.from_bytes(raw[16 + 2 * n:18 + 2 * n], 'little') & 0x3ff for n in range(4)]
        if not any(top):
            err('rail', '%s: rail metatile 0x%x at (%d,%d) passes over the player but has nothing on the top layer' % (d, mt, x, y))

import io, contextlib, importlib.util
_spec = importlib.util.spec_from_file_location('audit_void', 'tools/sfr/se/audit_void.py')
_av = importlib.util.module_from_spec(_spec)
_buf = io.StringIO()
with contextlib.redirect_stdout(_buf):
    _spec.loader.exec_module(_av)
    _av.main(False)
for line in _buf.getvalue().splitlines():
    err('void', line)

_spec = importlib.util.spec_from_file_location('audit_statics', 'tools/sfr/se/audit_statics.py')
_as = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(_as)
for line in _as.main(False):
    err('static', line)

for k, m in sorted(bad): print('[%s] %s' % (k, m))
print('%d problems' % len(bad))
sys.exit(1 if bad else 0)
