"""Trainers tab: the FireRed/LeafGreen trainers in src/data/trainers_frlg.party.

The .party file is the Showdown-style text trainerproc turns into src/data/trainers_frlg.h
at build time (see the comment at the top of src/data/trainers.party for the format).
Saving only rewrites the trainers you changed: every other trainer, comment and blank
line is written back exactly as it was, and in a changed trainer each unchanged line
keeps its original spelling.

Gyms are an editor-only grouping kept in tools/editor/gyms_frlg.json: each gym has a
type, and every Pokemon of its trainers should share that type.
"""

import glob
import json
import os
import re

from shared import (MAPS_DIR, ROOT, ai_flags, aliases, const_of, define_value, items, kanto_maps, label_of, load_json,
                    moves, read_text,
                    species, species_aliases, trainer_constants, type_names, write_text_atomic)

TITLE = 'Trainers'
ORDER = 20

DATA_FILE = os.path.join(ROOT, 'src', 'data', 'trainers_frlg.party')
GYMS_FILE = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'gyms_frlg.json')
GLOBAL_H = os.path.join(ROOT, 'include', 'constants', 'global.h')
DATA_H = os.path.join(ROOT, 'include', 'data.h')

MAX_MOVES = 4
GYMS_README = ("Editor-only gym groups for the Trainers tab of tools/editor (not used by the build). "
               "Every Pokemon of a gym's trainers should share the gym's type.")

# Header keys the editor writes, in this order, when a trainer gets a key it lacked.
CANON_HEADER = ['Name', 'Class', 'Pic', 'Gender', 'Music', 'Items', 'Double Battle', 'AI']
KNOWN_MON = ['Level', 'IVs']
STATS = ['HP', 'Atk', 'Def', 'SpA', 'SpD', 'Spe']


# ---------------------------------------------------------------------------
# Reading

def split_blocks(text):
    """(prefix, [(trainer_id, raw_block)]): the text before the first trainer, then one
    block per '=== ID ===' up to the next one, trailing blank lines included."""
    lines = text.split('\n')
    starts = [i for i, l in enumerate(lines) if l.startswith('===')]
    if not starts:
        return text, []
    prefix = ''.join(line + '\n' for line in lines[:starts[0]])
    blocks = []
    for n, start in enumerate(starts):
        end = starts[n + 1] if n + 1 < len(starts) else len(lines)
        raw = '\n'.join(lines[start:end])
        if n + 1 < len(starts):
            raw += '\n'
        m = re.match(r'===\s*(\S+)\s*===', lines[start])
        blocks.append((m.group(1) if m else lines[start], raw))
    return prefix, blocks


def _strip_comments(raw):
    """Removes /* */ comments (keeping line breaks) the way the C preprocessor would."""
    return re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group(0).count('\n'), raw, flags=re.S)


def _split_list(value):
    return [v.strip() for v in value.split('/') if v.strip()]


def parse_mon_header(line):
    """'Nick (Species) (F) @ Item' -> {'nickname', 'species', 'gender', 'item'} (constants)."""
    body, _, item = line.partition(' @ ')
    if not _ and '@' in line:
        body, item = line.split('@', 1)
    body = body.strip()
    gender = ''
    m = re.match(r'^(.*?)\s*\((M|F)\)$', body)
    if m:
        body, gender = m.group(1), m.group(2)
    nickname = ''
    m = re.match(r'^(.*\S)\s*\(([^()]+)\)$', body)
    if m:
        nickname, body = m.group(1), m.group(2)
    sp = const_of(body, 'SPECIES_')
    return {'nickname': nickname, 'species': species_aliases().get(sp, sp), 'gender': gender,
            'item': _item(item) if item.strip() else ''}


def _item(text):
    c = const_of(text, 'ITEM_')
    return aliases('items.h', 'ITEM_').get(c, c)


def _move(text):
    c = const_of(text, 'MOVE_')
    return aliases('moves.h', 'MOVE_').get(c, c)


def _fields(lines):
    out = []
    for line in lines:
        key, sep, value = line.partition(':')
        out.append((key.strip(), value.strip()) if sep else (line.strip(), None))
    return out


def parse_block(tid, raw):
    """One trainer as the editor sees it, plus the raw lines it came from."""
    text = _strip_comments(raw)
    lines = text.split('\n')[1:]
    # Paragraphs separated by blank lines: the header first, then one per Pokemon.
    paras, cur = [], []
    for line in lines:
        if line.strip():
            cur.append(line.rstrip())
        elif cur:
            paras.append(cur)
            cur = []
    if cur:
        paras.append(cur)
    # trainerproc requires the header (Name, Pic, ...) before any Pokemon.
    header, mons = (paras[0], paras[1:]) if paras else ([], [])

    t = {'id': tid, 'name': '', 'class': '', 'pic': '', 'gender': '', 'music': '', 'items': [],
         'double': False, 'ai': [], 'extra': [], 'order': [], 'party': []}
    for key, value in _fields(header):
        t['order'].append(key)
        if key == 'Name':
            t['name'] = value or ''
        elif key == 'Class':
            t['class'] = const_of(value, 'TRAINER_CLASS_')
        elif key == 'Pic':
            t['pic'] = const_of(value, 'TRAINER_PIC_')
        elif key == 'Gender':
            t['gender'] = value
        elif key == 'Music':
            t['music'] = const_of(value, 'TRAINER_ENCOUNTER_MUSIC_')
        elif key == 'Items':
            t['items'] = [_item(v) for v in _split_list(value)]
        elif key == 'Double Battle':
            t['double'] = value == 'Yes'
        elif key == 'Battle Type':
            t['double'] = value in ('Double', 'Doubles')
        elif key == 'AI':
            t['ai'] = [const_of(v, 'AI_FLAG_') for v in _split_list(value)]
        else:
            t['extra'].append([key, value])
    for para in mons:
        mon = parse_mon_header(para[0])
        mon.update({'level': None, 'ivs': '', 'moves': [], 'extra': [], 'order': []})
        for line in para[1:]:
            if line.startswith('-'):
                mon['moves'].append(_move(line[1:]))
                continue
            key, value = _fields([line])[0]
            mon['order'].append(key)
            if key == 'Level' and value and value.isdigit():
                mon['level'] = int(value)
            elif key == 'IVs':
                mon['ivs'] = format_ivs(value)
            else:
                mon['extra'].append([key, value])
        t['party'].append(mon)
    return t


def parse_ivs(text):
    """'31' or '0 HP / 31 Atk ...' -> {stat: value}, None when it can't be read."""
    text = (text or '').strip()
    if re.fullmatch(r'\d+', text):
        return {s: int(text) for s in STATS}
    out = {s: 31 for s in STATS}
    for part in _split_list(text):
        m = re.fullmatch(r'(\d+)\s+(\w+)', part)
        if not m or m.group(2) not in STATS:
            return None
        out[m.group(2)] = int(m.group(1))
    return out


def format_ivs(text):
    """The editor shows uniform IVs as one number."""
    ivs = parse_ivs(text)
    if ivs is None:
        return text
    values = set(ivs.values())
    return str(values.pop()) if len(values) == 1 else ' / '.join('%d %s' % (ivs[s], s) for s in STATS)


def trainer_locations():
    """{'TRAINER_X': 'Route 3'}: the map whose scripts battle each trainer.

    A trainer's map is the one with an object event running a script that battles them, or
    whose scripts.inc names them. Shared scripts (data/scripts/trainers_frlg.inc) are matched
    to a map by their label prefix (Route3_EventScript_Ben -> Route3_Frlg). Rematch trainers
    (TRAINER_X_2, _3, ...) go with TRAINER_X."""
    maps = {m['name']: m['label'] for m in kanto_maps()}
    label_trainers = {}
    files = glob.glob(os.path.join(MAPS_DIR, '*', 'scripts.inc')) + glob.glob(os.path.join(ROOT, 'data', 'scripts', '*.inc'))
    for path in files:
        current = None
        for line in read_text(path).split('\n'):
            m = re.match(r'^(\w+)::?', line)
            if m:
                current = m.group(1)
                continue
            if current and 'TRAINER_' in line:
                label_trainers.setdefault(current, []).extend(re.findall(r'\bTRAINER_\w+', line))
    loc = {}
    for name in maps:
        try:
            events = load_json(os.path.join(MAPS_DIR, name, 'map.json')).get('object_events', [])
        except (OSError, ValueError):
            continue
        for ev in events:
            for t in label_trainers.get(ev.get('script', ''), []):
                loc.setdefault(t, name)
    for name in maps:
        path = os.path.join(MAPS_DIR, name, 'scripts.inc')
        if os.path.exists(path):
            for t in re.findall(r'\bTRAINER_\w+', read_text(path)):
                loc.setdefault(t, name)
    by_prefix = {re.sub(r'_Frlg$', '', n): n for n in maps}
    for label, trainers in label_trainers.items():
        name = by_prefix.get(label.split('_EventScript')[0])
        if name:
            for t in trainers:
                loc.setdefault(t, name)
    out = {t: maps[n] for t, n in loc.items()}
    return out


def location_of(tid, locations):
    while tid not in locations:
        m = re.match(r'(.*)_\d+$', tid)
        if not m:
            return ''
        tid = m.group(1)
    return locations[tid]


def area_of(location):
    """'SSAnne 1F Room 2' -> 'SSAnne', 'Rock Tunnel B1F' -> 'Rock Tunnel': a location without its floor or room."""
    words = location.split()
    while len(words) > 1:
        if len(words) > 2 and words[-2] == 'Room' and words[-1].isdigit():
            del words[-2:]
        elif re.fullmatch(r'B?\d+F|Corridor|Deck', words[-1]):
            words.pop()
        else:
            break
    return ' '.join(words)


def gyms():
    try:
        return load_json(GYMS_FILE).get('gyms', [])
    except FileNotFoundError:
        return []


# ---------------------------------------------------------------------------
# Editor API

def meta():
    tc = trainer_constants()
    return {
        'items': items(),
        'moves': moves(),
        'classes': tc['classes'],
        'pics': tc['pics'],
        'music': tc['music'],
        'aiFlags': ai_flags(),
        'maxParty': define_value(GLOBAL_H, 'PARTY_SIZE', 6),
        'maxName': define_value(GLOBAL_H, 'TRAINER_NAME_LENGTH', 10),
        'maxItems': define_value(DATA_H, 'MAX_TRAINER_ITEMS', 4),
        'maxMoves': MAX_MOVES,
    }


def load():
    _, blocks = split_blocks(read_text(DATA_FILE))
    trainers = [parse_block(tid, raw) for tid, raw in blocks]
    member = {}
    for g in gyms():
        for tid in g.get('trainers', []):
            member[tid] = g['name']
    locations = trainer_locations()
    for t in trainers:
        t['gym'] = member.get(t['id'], '')
        t['location'] = location_of(t['id'], locations)
        t['area'] = area_of(t['location'])
    return {'gyms': [{'name': g['name'], 'type': g.get('type', '')} for g in gyms()], 'trainers': trainers}


def validate(data):
    m = meta()
    species_ids = {s['id'] for s in species()} | set(species_aliases())
    item_ids = {i['id'] for i in m['items']}
    move_ids = {x['id'] for x in m['moves']}
    classes = {c['id'] for c in m['classes']}
    pics = {p['id'] for p in m['pics']}
    music = {x['id'] for x in m['music']}
    flags = {f['id'] for f in m['aiFlags']}
    errors = []
    if not isinstance(data, dict) or not isinstance(data.get('trainers'), list):
        return ['Data must have a "trainers" list']
    _, blocks = split_blocks(read_text(DATA_FILE))
    if [t.get('id') for t in data['trainers']] != [tid for tid, _ in blocks]:
        errors.append('The trainer list no longer matches %s (reload the page)' % os.path.relpath(DATA_FILE, ROOT))
    gym_names = set()
    for g in data.get('gyms', []):
        if not g.get('name') or g['name'] in gym_names:
            errors.append('Every gym needs its own name')
        gym_names.add(g.get('name'))
        if g.get('type') and g['type'] not in type_names():
            errors.append('Gym %s: unknown type %r' % (g.get('name'), g['type']))
    for t in data['trainers']:
        where = t.get('id', '?')
        if where.endswith('_NONE'):
            continue
        name = t.get('name', '')
        if len(name) > m['maxName']:
            errors.append('%s: name must be at most %d characters' % (where, m['maxName']))
        if t.get('class') and t['class'] not in classes:
            errors.append('%s: unknown class %r' % (where, t['class']))
        if t.get('pic') not in pics:
            errors.append('%s: unknown sprite %r' % (where, t.get('pic')))
        if t.get('music') and t['music'] not in music:
            errors.append('%s: unknown music %r' % (where, t['music']))
        if t.get('gender') not in ('', 'Male', 'Female'):
            errors.append('%s: gender must be Male or Female' % where)
        if len(t.get('items', [])) > m['maxItems'] or any(i not in item_ids for i in t.get('items', [])):
            errors.append('%s: up to %d known bag items' % (where, m['maxItems']))
        for f in t.get('ai', []):
            if f not in flags:
                errors.append('%s: unknown AI flag %r' % (where, f))
        if t.get('gym') and t['gym'] not in gym_names:
            errors.append('%s: unknown gym %r' % (where, t['gym']))
        party = t.get('party', [])
        if not 1 <= len(party) <= m['maxParty']:
            errors.append('%s: a party needs 1 to %d Pokemon' % (where, m['maxParty']))
        for i, mon in enumerate(party):
            w = '%s, Pokemon %d' % (where, i + 1)
            if mon.get('species') not in species_ids:
                errors.append('%s: pick a species' % w)
            if mon.get('level') is not None and not (isinstance(mon['level'], int) and 1 <= mon['level'] <= 100):
                errors.append('%s: level must be 1-100' % w)
            if mon.get('ivs') and (parse_ivs(mon['ivs']) is None or any(not 0 <= v <= 31 for v in parse_ivs(mon['ivs']).values())):
                errors.append('%s: IVs must be one number 0-31 or like "0 HP / 31 Atk"' % w)
            if mon.get('item') and mon['item'] not in item_ids:
                errors.append('%s: unknown held item %r' % (w, mon['item']))
            mv = mon.get('moves', [])
            if len(mv) > MAX_MOVES or any(x not in move_ids for x in mv):
                errors.append('%s: up to %d known moves' % (w, MAX_MOVES))
    return errors


# ---------------------------------------------------------------------------
# Writing

def _header_value(t, key):
    """The text for one header key, or None when the trainer has no value for it."""
    if key == 'Name':
        return t['name']
    if key == 'Class':
        return label_of(t['class'], 'TRAINER_CLASS_') if t.get('class') else None
    if key == 'Pic':
        return label_of(t['pic'], 'TRAINER_PIC_')
    if key == 'Gender':
        return t.get('gender') or None
    if key == 'Music':
        return label_of(t['music'], 'TRAINER_ENCOUNTER_MUSIC_') if t.get('music') else None
    if key == 'Items':
        return ' / '.join(label_of(i, 'ITEM_') for i in t['items']) if t.get('items') else None
    if key == 'Double Battle':
        return 'Yes' if t.get('double') else 'No'
    if key == 'Battle Type':
        return 'Doubles' if t.get('double') else 'Singles'
    if key == 'AI':
        return ' / '.join(label_of(f, 'AI_FLAG_') for f in t['ai']) if t.get('ai') else None
    return None


def _same(a, b, keys):
    return all(a.get(k) == b.get(k) for k in keys)


HEADER_CMP = {'Name': ['name'], 'Class': ['class'], 'Pic': ['pic'], 'Gender': ['gender'], 'Music': ['music'],
              'Items': ['items'], 'Double Battle': ['double'], 'Battle Type': ['double'], 'AI': ['ai']}


def _raw_lines(raw):
    """Header lines and per-Pokemon line lists of an unmodified block, keyed like parse_block."""
    lines = raw.split('\n')[1:]
    paras, cur = [], []
    for line in lines:
        if line.strip():
            cur.append(line)
        elif cur:
            paras.append(cur)
            cur = []
    if cur:
        paras.append(cur)
    return paras


def render_block(t, old, raw):
    """Text for a changed trainer. Lines whose value didn't change keep their original text."""
    paras = _raw_lines(raw) if '/*' not in raw else []  # with comments, rewrite every line
    old_header = paras[0] if paras else []
    old_header_line = {}
    for line in old_header:
        old_header_line.setdefault(line.partition(':')[0].strip(), line)

    out = ['=== %s ===' % t['id']]
    keys = list(old['order'])
    used_double_key = next((k for k in keys if k in ('Double Battle', 'Battle Type')), 'Double Battle')
    for k in CANON_HEADER:
        k = used_double_key if k == 'Double Battle' else k
        if k == used_double_key and not t.get('double'):
            continue  # singles is the default; only keep a line that was already there
        if k not in keys and _header_value(t, k) is not None:
            later = [i for i, x in enumerate(keys) if x in CANON_HEADER and CANON_HEADER.index(x) > CANON_HEADER.index(
                'Double Battle' if k == 'Battle Type' else k)]
            keys.insert(later[0] if later else len(keys), k)
    extra = {k: v for k, v in t.get('extra', [])}
    for k in keys:
        if k in HEADER_CMP:
            value = _header_value(t, k)
            if value is None:
                continue
            if k in old_header_line and _same(t, old, HEADER_CMP[k]):
                out.append(old_header_line[k])
            else:
                out.append('%s: %s' % (k, value) if value != '' else '%s:' % k)
        elif k in extra:
            out.append(old_header_line.get(k) if k in old_header_line and [k, extra[k]] in old['extra']
                       else ('%s: %s' % (k, extra[k]) if extra[k] is not None else k))
    for k, v in t.get('extra', []):
        if k not in keys:
            out.append('%s: %s' % (k, v) if v is not None else k)

    old_mon_paras = paras[1:] if old_header else paras
    for i, mon in enumerate(t['party']):
        out.append('')
        prev = old['party'][i] if i < len(old['party']) else None
        prev_lines = old_mon_paras[i] if prev is not None and i < len(old_mon_paras) else None
        if prev is not None and prev_lines is not None and _mon_key(prev) == _mon_key(mon):
            out.extend(prev_lines)
            continue
        out.extend(render_mon(mon, prev, prev_lines))
    # Keep the line breaks that separated this trainer from the next one.
    trailing = len(raw) - len(raw.rstrip('\n'))
    return '\n'.join(out) + '\n' * max(trailing, 1)


def _mon_key(m):
    return json.dumps([m.get(k) for k in ('nickname', 'species', 'gender', 'item', 'level', 'ivs', 'moves', 'extra')])


def render_mon(mon, prev, prev_lines):
    old_line = {}
    if prev_lines:
        for line in prev_lines[1:]:
            if not line.startswith('-'):
                old_line.setdefault(line.partition(':')[0].strip(), line)
    if prev is not None and prev_lines and all(mon.get(k) == prev.get(k) for k in ('nickname', 'species', 'gender', 'item')):
        head = prev_lines[0]
    else:
        head = label_of(mon['species'], 'SPECIES_')
        if mon.get('nickname'):
            head = '%s (%s)' % (mon['nickname'], head)
        if mon.get('gender'):
            head += ' (%s)' % mon['gender']
        if mon.get('item') and mon['item'] != 'ITEM_NONE':
            head += ' @ ' + label_of(mon['item'], 'ITEM_')
    out = [head]
    keys = list(prev['order']) if prev else []
    for k in KNOWN_MON:
        if k not in keys:
            keys.append(k)
    extra = {k: v for k, v in mon.get('extra', [])}
    for k in keys:
        if k == 'Level':
            if mon.get('level') is None:
                continue
            same = prev is not None and prev.get('level') == mon['level']
            out.append(old_line['Level'] if same and 'Level' in old_line else 'Level: %d' % mon['level'])
        elif k == 'IVs':
            if not mon.get('ivs'):
                continue
            same = prev is not None and prev.get('ivs') == mon['ivs']
            if same and 'IVs' in old_line:
                out.append(old_line['IVs'])
            else:
                ivs = parse_ivs(mon['ivs'])
                out.append('IVs: ' + ' / '.join('%d %s' % (ivs[s], s) for s in STATS))
        elif k in extra:
            v = extra[k]
            out.append(old_line[k] if k in old_line and prev and [k, v] in prev['extra']
                       else ('%s: %s' % (k, v) if v is not None else k))
    for k, v in mon.get('extra', []):
        if k not in keys:
            out.append('%s: %s' % (k, v) if v is not None else k)
    old_moves = [line for line in (prev_lines or [])[1:] if line.startswith('-')]
    prev_moves = prev.get('moves', []) if prev else []
    for j, mv in enumerate(m for m in mon.get('moves', []) if m and m != 'MOVE_NONE'):
        same = j < len(prev_moves) and j < len(old_moves) and prev_moves[j] == mv
        out.append(old_moves[j] if same else '- ' + label_of(mv, 'MOVE_'))
    return out


EDITABLE = ['name', 'class', 'pic', 'gender', 'music', 'items', 'double', 'ai', 'extra']


def save(data, path=DATA_FILE, gyms_path=GYMS_FILE):
    prefix, blocks = split_blocks(read_text(path))
    out = [prefix]
    for (tid, raw), t in zip(blocks, data['trainers']):
        old = parse_block(tid, raw)
        if _same(t, old, EDITABLE) and [_mon_key(m) for m in t['party']] == [_mon_key(m) for m in old['party']]:
            out.append(raw)
        else:
            out.append(render_block(t, old, raw))
    write_text_atomic(path, ''.join(out))

    doc = {'_readme': GYMS_README, 'gyms': []}
    for g in data.get('gyms', []):
        doc['gyms'].append({'name': g['name'], 'type': g.get('type', ''),
                            'trainers': [t['id'] for t in data['trainers'] if t.get('gym') == g['name']]})
    text = json.dumps(doc, indent=2) + '\n'
    try:
        if read_text(gyms_path) == text:
            return
    except FileNotFoundError:
        pass
    write_text_atomic(gyms_path, text)
