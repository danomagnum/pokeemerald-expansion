"""Helpers shared by every editor module: project paths and the constants
(maps, species, types, items, moves, trainer data) read from the expansion's
headers and data files."""

import functools
import glob
import json
import os
import re

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
CONSTANTS = os.path.join(ROOT, 'include', 'constants')
MAPS_DIR = os.path.join(ROOT, 'data', 'maps')
SPECIES_INFO = os.path.join(ROOT, 'src', 'data', 'pokemon', 'species_info')

REGION = 'REGION_KANTO'     # maps the FireRed/LeafGreen build uses
LAST_GEN3_SPECIES = 386     # SPECIES_DEOXYS: everything up to here is in the original games
HIDDEN_TYPES = ('TYPE_NONE', 'TYPE_MYSTERY', 'TYPE_STELLAR')


def write_text_atomic(path, text):
    """Writes a file without leaving it half-written if something goes wrong."""
    tmp = path + '.tmp'
    with open(tmp, 'w', newline='\n', encoding='utf-8') as f:
        f.write(text)
    try:
        os.chmod(tmp, os.stat(path).st_mode & 0o7777)  # keep the file's permissions (git tracks the x bit)
    except FileNotFoundError:
        pass
    os.replace(tmp, path)


def load_json(path):
    with open(path, encoding='utf-8') as f:
        return json.load(f)


def read_text(path):
    with open(path, encoding='utf-8') as f:
        return f.read()


def strip_c_comments(text):
    text = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group(0).count('\n'), text, flags=re.S)
    return re.sub(r'//[^\n]*', '', text)


def parse_enum(path, prefix):
    """Returns {name: value} for every NAME[ = expr] in the C enums of a header whose name
    starts with prefix, in file order. Values that are other constants or simple sums
    are resolved; anything else is None."""
    text = strip_c_comments(read_text(path))
    found = {}
    for body in re.findall(r'enum\b[^{;]*\{(.*?)\}', text, flags=re.S):
        nxt = 0
        for item in body.split(','):
            item = re.sub(r'^\s*#.*$', '', item, flags=re.M).strip()
            m = re.match(r'(\w+)\s*(?:=\s*(.+))?$', item, flags=re.S)
            if not m:
                continue
            name, expr = m.group(1), m.group(2)
            value = nxt if expr is None else _eval(expr, found)
            if name.startswith(prefix):
                found.setdefault(name, value)
            else:
                found.setdefault(name, value)  # keep for resolving later expressions
            nxt = value + 1 if isinstance(value, int) else None
    return {k: v for k, v in found.items() if k.startswith(prefix)}


def _eval(expr, known):
    expr = expr.strip()
    tokens = re.split(r'(\+|-)', expr)
    total, sign = 0, 1
    for tok in tokens:
        tok = tok.strip().strip('()').strip()
        if tok == '+':
            sign = 1
        elif tok == '-':
            sign = -1
        elif re.fullmatch(r'0x[0-9A-Fa-f]+|\d+', tok):
            total += sign * int(tok, 0)
        elif isinstance(known.get(tok), int):
            total += sign * known[tok]
        else:
            return None
    return total


def label_of(const, prefix):
    """'SPECIES_MR_MIME' -> 'Mr Mime', the form trainerproc reads back to the same constant."""
    words = const[len(prefix):].split('_')
    return ' '.join(w if re.fullmatch(r'\d+\w*', w) else w[:1] + w[1:].lower() for w in words if w)


def const_of(text, prefix):
    """What trainerproc turns a human name into: 'Mr. Mime' -> 'SPECIES_MR__MIME'."""
    text = text.strip()
    if text.startswith(prefix):
        return text
    out = ''
    for c in text:
        if c.isascii() and c.isalnum():
            out += c.upper()
        elif c == "'":
            continue
        else:
            out += '_'
    return prefix + (out or 'NONE')


# ---------------------------------------------------------------------------
# Maps

def _pretty_map_name(folder_name):
    name = re.sub(r'_Frlg$', '', folder_name)
    name = name.replace('_', ' ')
    name = re.sub(r'(?<=[a-z])(?=[A-Z0-9])', ' ', name)
    return name


@functools.lru_cache(maxsize=1)
def kanto_maps():
    """[{'id': 'MAP_ROUTE1', 'name': 'Route1_Frlg', 'label': 'Route 1'}] for every FRLG map."""
    out = []
    for path in sorted(glob.glob(os.path.join(MAPS_DIR, '*', 'map.json'))):
        try:
            m = load_json(path)
        except (OSError, ValueError):
            continue
        if m.get('region', 'REGION_HOENN') != REGION:
            continue
        out.append({'id': m['id'], 'name': m['name'], 'label': _pretty_map_name(m['name'])})
    return out


# ---------------------------------------------------------------------------
# Species and types

@functools.lru_cache(maxsize=1)
def type_names():
    """['Normal', 'Fighting', ...] in TYPE_ order, without NONE / MYSTERY / STELLAR."""
    types = parse_enum(os.path.join(CONSTANTS, 'pokemon.h'), 'TYPE_')
    return [label_of(k, 'TYPE_') for k, v in sorted(types.items(), key=lambda kv: kv[1] if kv[1] is not None else 999)
            if k not in HIDDEN_TYPES and k != 'TYPE_NONE' and not k.endswith('_COUNT') and isinstance(v, int)
            and k.count('_') == 1]


@functools.lru_cache(maxsize=1)
def species_types():
    """{'SPECIES_X': ['Grass', 'Poison']} from src/data/pokemon/species_info. Where a
    config switch picks between types, the first (newest-generation) branch wins."""
    aliases = {}   # NAME -> 'TYPE_X' or (TYPE_X, TYPE_Y), first definition wins
    macros = {}    # species info macros: NAME -> (params, .types arguments)
    out = {}
    pat_pair = re.compile(r'#define\s+(\w+)\s+\{\s*(\w+)\s*,\s*(\w+)\s*\}')
    pat_ternary = re.compile(r'#define\s+(\w+)\s+\(.*\?\s*(TYPE_\w+)\s*:\s*TYPE_\w+\s*\)')
    pat_plain = re.compile(r'#define\s+(\w+)\s+(TYPE_\w+)\s*$')
    pat_macro = re.compile(r'#define\s+(\w+)\(([^)]*)\)')
    pat_species = re.compile(r'^\s*\[(SPECIES_\w+)\]\s*=\s*(?:(\w+)\((.*)\))?')
    pat_types = re.compile(r'\.types\s*=\s*(?:MON_TYPES\(([^)]*)\)|(\w+))')

    def resolve(token, subst):
        token = subst.get(token.strip(), token.strip())
        seen = 0
        while token in aliases and isinstance(aliases[token], str) and seen < 5:
            token, seen = aliases[token], seen + 1
        return token

    def record(species_id, args_text, single, subst):
        if args_text is not None:
            parts = [resolve(a, subst) for a in args_text.split(',') if a.strip()]
        else:
            pair = aliases.get(resolve(single, subst))
            parts = list(pair) if isinstance(pair, tuple) else []
        parts = [resolve(p, {}) for p in parts]
        if not parts or not all(p.startswith('TYPE_') for p in parts):
            return
        names = [label_of(t, 'TYPE_') for t in parts[:2]]
        out.setdefault(species_id, names[:1] if len(names) == 1 or names[0] == names[1] else names)

    for path in sorted(glob.glob(os.path.join(SPECIES_INFO, 'gen_*_families.h'))):
        current = None
        macro = None
        for line in read_text(path).split('\n'):
            s = line.strip()
            m = pat_pair.match(s) or pat_ternary.match(s) or pat_plain.match(s)
            if m:
                aliases.setdefault(m.group(1), (m.group(2), m.group(3)) if m.re is pat_pair else m.group(2))
                continue
            m = pat_macro.match(s)
            if m and s.endswith('\\'):
                macro = m.group(1)
                macros[macro] = ([p.strip() for p in m.group(2).split(',')], None)
                continue
            if macro:
                t = pat_types.search(s)
                if t and macros[macro][1] is None:
                    macros[macro] = (macros[macro][0], t.groups())
                if not s.endswith('\\'):
                    macro = None
                continue
            m = pat_species.match(line)
            if m:
                current = m.group(1)
                if m.group(2) in macros and macros[m.group(2)][1]:
                    params, (args_text, single) = macros[m.group(2)]
                    args = [a.strip() for a in m.group(3).split(',')]
                    record(current, args_text, single, dict(zip(params, args)))
                continue
            t = pat_types.search(line)
            if t and current:
                record(current, t.group(1), t.group(2), {})
    return out


@functools.lru_cache(maxsize=1)
def species():
    """[{'id': 'SPECIES_X', 'num': n, 'vanilla': bool, 'types': [...]}] in id order, one per value."""
    consts = parse_enum(os.path.join(CONSTANTS, 'species.h'), 'SPECIES_')
    types = species_types()
    out, seen = [], set()
    for name, num in sorted(((k, v) for k, v in consts.items() if isinstance(v, int)), key=lambda kv: kv[1]):
        if num == 0 or num in seen or name == 'SPECIES_EGG' or name.endswith('_START') or name.endswith('_END'):
            continue
        seen.add(num)
        out.append({'id': name, 'num': num, 'vanilla': num <= LAST_GEN3_SPECIES, 'types': types.get(name, [])})
    return out


@functools.lru_cache(maxsize=1)
def species_aliases():
    """{'SPECIES_DEOXYS': 'SPECIES_DEOXYS_NORMAL', ...}: every constant to the one the editor lists."""
    consts = parse_enum(os.path.join(CONSTANTS, 'species.h'), 'SPECIES_')
    by_num = {s['num']: s['id'] for s in species()}
    return {k: by_num[v] for k, v in consts.items() if v in by_num}


def common_meta():
    """Data every editor page gets at /api/common: maps, species and types."""
    return {
        'maps': [{'id': m['id'], 'label': m['label']} for m in kanto_maps()],
        'species': species(),
        'types': type_names(),
    }


# ---------------------------------------------------------------------------
# Items, moves and trainer constants

def _named_list(path, prefix, skip=()):
    consts = parse_enum(path, prefix)
    out, seen = [], set()
    for name, num in consts.items():
        if name in skip or name.endswith('_COUNT') or (num is not None and num in seen):
            continue
        seen.add(num)
        out.append({'id': name, 'name': 'None' if name == prefix + 'NONE' else label_of(name, prefix)})
    return out


@functools.lru_cache(maxsize=1)
def items():
    return _named_list(os.path.join(CONSTANTS, 'items.h'), 'ITEM_')


@functools.lru_cache(maxsize=1)
def moves():
    return _named_list(os.path.join(CONSTANTS, 'moves.h'), 'MOVE_')


@functools.lru_cache(maxsize=None)
def aliases(header, prefix):
    """{constant: the constant the editor lists for the same value}, e.g. MOVE_FAINT_ATTACK -> MOVE_FEINT_ATTACK."""
    consts = parse_enum(os.path.join(CONSTANTS, header), prefix)
    listed = {i['id'] for i in _named_list(os.path.join(CONSTANTS, header), prefix)}
    by_value = {}
    for name, value in consts.items():
        if name in listed and value is not None:
            by_value.setdefault(value, name)
    return {k: by_value[v] for k, v in consts.items() if v in by_value and k not in listed}


@functools.lru_cache(maxsize=1)
def trainer_constants():
    path = os.path.join(CONSTANTS, 'trainers.h')
    return {
        'classes': _named_list(path, 'TRAINER_CLASS_'),
        'pics': _named_list(path, 'TRAINER_PIC_'),
        'music': _named_list(path, 'TRAINER_ENCOUNTER_MUSIC_'),
    }


@functools.lru_cache(maxsize=1)
def ai_flags():
    """Single-bit AI flags from battle_ai.h: [{'id': 'AI_FLAG_X', 'name': 'X', 'help': comment}]."""
    out = []
    pat = re.compile(r'#define\s+(AI_FLAG_\w+)\s+AI_FLAG\(\d+\)\s*(?://\s*(.*))?')
    for line in read_text(os.path.join(CONSTANTS, 'battle_ai.h')).split('\n'):
        m = pat.match(line.strip())
        if m:
            out.append({'id': m.group(1), 'name': label_of(m.group(1), 'AI_FLAG_'), 'help': (m.group(2) or '').strip()})
    return out


def define_value(path, name, default=None):
    m = re.search(r'#define\s+%s\s+(\d+)' % re.escape(name), read_text(path))
    return int(m.group(1)) if m else default
