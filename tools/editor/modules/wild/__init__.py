"""Wild Pokémon editor: the FireRed and LeafGreen tables in src/data/wild_encounters.json.

That one file holds every game's encounters; tools/wild_encounters/wild_encounters_to_header.py
turns it into src/data/wild_encounters.h at build time. A table belongs to FireRed or LeafGreen
when its base_label contains "FireRed" or "LeafGreen" (e.g. sRoute1_FireRed); Emerald tables and
the Battle Pyramid / Pike groups are passed through untouched. A label that also contains a time
of day (sRoute1_Night_FireRed) is that time's version of the table; tables without one are used
at OW_TIME_OF_DAY_FALLBACK and whenever a time has no table of its own.
"""

import json
import os
import re

from shared import ROOT, kanto_maps, load_json, read_text, species, species_aliases, write_text_atomic

TITLE = 'Wild Pokémon'
ORDER = 10

DATA_FILE = os.path.join(ROOT, 'src', 'data', 'wild_encounters.json')
RTC_H = os.path.join(ROOT, 'include', 'constants', 'rtc.h')
OVERWORLD_H = os.path.join(ROOT, 'include', 'config', 'overworld.h')

VERSIONS = ['FireRed', 'LeafGreen']
# Editor names for the JSON's encounter fields.
KINDS = [('land', 'land_mons'), ('water', 'water_mons'), ('rock_smash', 'rock_smash_mons'), ('fishing', 'fishing_mons')]
KIND_FIELD = dict(KINDS)
ROD_NAMES = {'old_rod': 'Old Rod', 'good_rod': 'Good Rod', 'super_rod': 'Super Rod'}


def times_of_day():
    """['Morning', 'Day', 'Evening', 'Night'] from enum TimeOfDay, as they appear in labels."""
    m = re.search(r'enum\s+TimeOfDay\s*\{([^}]*)\}', read_text(RTC_H))
    names = re.findall(r'TIME_(\w+)', m.group(1)) if m else ['MORNING', 'DAY', 'EVENING', 'NIGHT']
    return [n.title().replace('_', '') for n in names if n != 'OF_DAY_COUNT' and not n.endswith('COUNT')]


def overworld_config():
    text = read_text(OVERWORLD_H)

    def get(name, default):
        m = re.search(r'#define\s+%s\s+(\w+)' % name, text)
        return m.group(1) if m else default
    fallback = get('OW_TIME_OF_DAY_FALLBACK', 'TIME_MORNING')
    return {
        'timeEncounters': get('OW_TIME_OF_DAY_ENCOUNTERS', 'FALSE') == 'TRUE',
        'disableFallback': get('OW_TIME_OF_DAY_DISABLE_FALLBACK', 'FALSE') == 'TRUE',
        'fallback': fallback[len('TIME_'):].title().replace('_', ''),
    }


def _map_group(doc):
    for group in doc['wild_encounter_groups']:
        if group.get('for_maps'):
            return group
    raise ValueError('No wild encounter group with "for_maps" in %s' % DATA_FILE)


def _slot_info(doc):
    """Slot odds per kind, and the fishing rods as [name, start, end]."""
    rates, rods = {}, []
    for field in _map_group(doc)['fields']:
        kind = next((k for k, f in KINDS if f == field['type']), None)
        if not kind:
            continue
        rates[kind] = field['encounter_rates']
        for name, idx in field.get('groups', {}).items():
            rods.append([ROD_NAMES.get(name, name.replace('_', ' ').title()), min(idx), max(idx) + 1])
    rods.sort(key=lambda r: r[1])
    return rates, rods


def split_label(label, times):
    """'sRoute1_Night_FireRed' -> ('sRoute1', 'Night', 'FireRed'); version None for Emerald tables."""
    version = next((v for v in VERSIONS if v in label), None)
    rest = label.replace('_' + version, '').replace(version, '') if version else label
    time = None
    for t in times:
        if '_' + t in rest:
            time = t
            rest = rest.replace('_' + t, '')
            break
    return rest, time, version


def meta():
    doc = load_json(DATA_FILE)
    rates, rods = _slot_info(doc)
    times = times_of_day()
    cfg = overworld_config()
    default = cfg['fallback']
    ordered = [default] + [t for t in times if t != default]
    return {
        'slotRates': rates,
        'fishingRods': rods,
        'encounterTypes': [k for k, _ in KINDS if k in rates],
        'times': [t.lower() for t in ordered],
        'timeLabels': {t.lower(): t for t in ordered},
        'defaultTime': default.lower(),
        'timeEncounters': cfg['timeEncounters'],
        'versions': VERSIONS,
        'mapLabels': {m['id']: m['name'] for m in kanto_maps()},
    }


def load():
    """{'FireRed': {'maps': [entry]}, 'LeafGreen': {...}} where an entry is
    {'map', 'label', <time>: {<kind>: {'rate', 'slots': [{'species', 'min', 'max'}]}}}.
    One entry per base label, in file order; 'label' is the base label without time or version."""
    doc = load_json(DATA_FILE)
    times = times_of_day()
    default = overworld_config()['fallback']
    alias = species_aliases()
    out = {v: {'maps': []} for v in VERSIONS}
    index = {}
    for enc in _map_group(doc)['encounters']:
        base, time, version = split_label(enc['base_label'], times)
        if not version:
            continue
        key = (version, base)
        if key not in index:
            index[key] = {'map': enc['map'], 'label': base}
            out[version]['maps'].append(index[key])
        entry = index[key]
        tables = entry.setdefault((time or default).lower(), {})
        for kind, field in KINDS:
            if field in enc:
                tables[kind] = {
                    'rate': enc[field]['encounter_rate'],
                    'slots': [{'species': alias.get(m['species'], m['species']),
                               'min': m.get('min_level', 2), 'max': m.get('max_level', 100)}
                              for m in enc[field]['mons']],
                }
    return out


def validate(data):
    doc = load_json(DATA_FILE)
    rates, _ = _slot_info(doc)
    map_ids = {m['id'] for m in kanto_maps()}
    species_ids = {s['id'] for s in species()} | set(species_aliases())
    times = [t.lower() for t in times_of_day()]
    errors = []
    if not isinstance(data, dict) or any(not isinstance((data.get(v) or {}).get('maps'), list) for v in VERSIONS):
        return ['Data must have a "maps" list for %s' % ' and '.join(VERSIONS)]
    for version in VERSIONS:
        labels = set()
        for entry in data[version]['maps']:
            name = entry.get('map')
            if name not in map_ids:
                errors.append('%s: unknown map %r' % (version, name))
                continue
            label = entry.get('label', '')
            if not re.fullmatch(r'[A-Za-z_]\w*', label or ''):
                errors.append('%s %s: bad label %r' % (version, name, label))
            if label in labels:
                errors.append('%s %s: label %r is used twice' % (version, name, label))
            labels.add(label)
            for time in times:
                for kind, info in (entry.get(time) or {}).items():
                    where = '%s / %s / %s / %s' % (version, name, time, kind)
                    if kind not in rates:
                        errors.append('%s: unknown encounter type' % where)
                        continue
                    slots = info.get('slots', [])
                    if len(slots) != len(rates[kind]):
                        errors.append('%s: needs %d slots' % (where, len(rates[kind])))
                    if not isinstance(info.get('rate'), int) or not 0 <= info['rate'] <= 255:
                        errors.append('%s: encounter rate must be 0-255' % where)
                    for i, s in enumerate(slots):
                        if s.get('species') not in species_ids:
                            errors.append('%s slot %d: pick a species' % (where, i + 1))
                        lo, hi = s.get('min'), s.get('max')
                        if not (isinstance(lo, int) and isinstance(hi, int) and 1 <= lo <= hi <= 100):
                            errors.append('%s slot %d: levels must be 1-100 with min <= max' % (where, i + 1))
    return errors


def _encounter(entry, time, version, default):
    label = entry['label'] + ('' if time == default.lower() else '_' + time.title()) + '_' + version
    enc = {'map': entry['map'], 'base_label': label}
    for kind, field in KINDS:
        info = (entry.get(time) or {}).get(kind)
        if info:
            enc[field] = {'encounter_rate': info['rate'],
                          'mons': [{'min_level': s['min'], 'max_level': s['max'], 'species': s['species']}
                                   for s in info['slots']]}
    return enc


def _same_table(old, new):
    """True when an encounter in the file says the same as the editor's version of it, so the
    original (key order, species spelling) can be kept."""
    alias = species_aliases()

    def norm(e):
        out = {'map': e['map'], 'base_label': e['base_label']}
        for _, field in KINDS:
            if field in e:
                out[field] = (e[field]['encounter_rate'],
                              [(m.get('min_level', 2), m.get('max_level', 100), alias.get(m['species'], m['species']))
                               for m in e[field]['mons']])
        return out
    return norm(old) == norm(new)


def save(data, path=DATA_FILE):
    """Rewrites the FireRed / LeafGreen tables and leaves everything else as it was.

    Edited tables go back where the version's tables were; Emerald entries and other
    groups keep their place. The file keeps its 2-space JSON layout."""
    doc = load_json(path)
    times = times_of_day()
    default = overworld_config()['fallback']
    group = _map_group(doc)
    old = {e['base_label']: e for e in group['encounters']}

    new_by_version = {}
    for version in VERSIONS:
        encs = []
        for entry in data[version]['maps']:
            ordered = [default.lower()] + [t.lower() for t in times if t != default]
            for time in ordered:
                if entry.get(time):
                    enc = _encounter(entry, time, version, default)
                    prev = old.get(enc['base_label'])
                    encs.append(prev if prev is not None and _same_table(prev, enc) else enc)
        new_by_version[version] = encs

    # Each table stays where it was in the file. A new time-of-day table goes right after the
    # other tables of its map; a new map goes after the last table of its version.
    new_labels = {v: {e['base_label']: e for e in encs} for v, encs in new_by_version.items()}
    old_labels = set(old)
    pending = {v: [e for e in encs if e['base_label'] not in old_labels] for v, encs in new_by_version.items()}

    def base_of(label):
        return split_label(label, times)[0]

    out, last_index = [], {}
    for enc in group['encounters']:
        _, _, version = split_label(enc['base_label'], times)
        if not version:
            out.append(enc)
            continue
        if enc['base_label'] in new_labels[version]:
            out.append(new_labels[version][enc['base_label']])
            base = base_of(enc['base_label'])
            extra = [e for e in pending[version] if base_of(e['base_label']) == base]
            out.extend(extra)
            pending[version] = [e for e in pending[version] if e not in extra]
        last_index[version] = len(out)
    for version in sorted(VERSIONS, key=lambda v: -last_index.get(v, len(out))):  # back to front
        at = last_index.get(version, len(out))
        out[at:at] = pending[version]
    group['encounters'] = out
    write_text_atomic(path, json.dumps(doc, indent=2, ensure_ascii=False) + '\n')
