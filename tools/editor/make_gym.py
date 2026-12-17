#!/usr/bin/env python3
"""Adds a new type gym to the FRLG build by copying the Fuchsia Gym layout.

Used by Claude to generate the Flying/Bug/Ghost/... gyms. Run from the repo root:
    python3 tools/editor/make_gym.py <spec.json>

The spec describes the gym (see the GYM dict in the Ghost gym example in
moddocs/gyms.md's history). Everything new is placed at 0,0 for Porymap.
"""
import json, os, shutil, sys


def rep(p, old, new):
    s = open(p).read()
    assert s.count(old) == 1, (p, old, s.count(old))
    open(p, 'w').write(s.replace(old, new))


def load(p):
    return json.load(open(p))


def save(p, d):
    open(p, 'w').write(json.dumps(d, indent=2, ensure_ascii=False) + '\n')


def text_block(label, s):
    lines = s.split('\n')
    out = f"{label}::\n"
    for i, l in enumerate(lines):
        end = "$" if i == len(lines) - 1 else ("\\n" if i % 2 == 0 else "\\p")
        out += f'\t.string "{l}{end}"\n'
    return out + "\n"


def mon(sp, lv, ivs, moves=(), item=None):
    s = f"{sp}" + (f" @ {item}" if item else "") + f"\nLevel: {lv}\nIVs: {ivs} HP / {ivs} Atk / {ivs} Def / {ivs} SpA / {ivs} SpD / {ivs} Spe\n"
    return s + ''.join(f"- {m}\n" for m in moves)


def main(spec):
    g = load(spec)
    P = g['prefix']                      # e.g. LavenderTown_Gym
    MAP, LAY = g['map_id'], g['layout_id']
    host = g['host_map']                 # e.g. LavenderTown_Frlg
    T = g['type']                        # e.g. GHOST
    L = g['leader']                      # dict: name, tid, pic, gfx, gender, intro, defeat, post, party
    first = g['first_trainer_id']

    # layout copy
    os.makedirs(f'data/layouts/{P}_Frlg', exist_ok=True)
    for f in ('border.bin', 'map.bin'):
        shutil.copy(f'data/layouts/FuchsiaCity_Gym_Frlg/{f}', f'data/layouts/{P}_Frlg/{f}')
    s = open('data/layouts/layouts.json').read()
    anchor = '''      "blockdata_filepath": "data/layouts/FuchsiaCity_Gym_Frlg/map.bin",
      "layout_version": "frlg"
    },
'''
    assert s.count(anchor) == 1
    s = s.replace(anchor, anchor + f'''    {{
      "id": "{LAY}",
      "name": "{P}_Layout",
      "width": 15,
      "height": 23,
      "border_width": 2,
      "border_height": 2,
      "primary_tileset": "gTileset_BuildingFrlg",
      "secondary_tileset": "gTileset_FuchsiaGym",
      "border_filepath": "data/layouts/{P}_Frlg/border.bin",
      "blockdata_filepath": "data/layouts/{P}_Frlg/map.bin",
      "layout_version": "frlg"
    }},
''')
    open('data/layouts/layouts.json', 'w').write(s)

    # map group: append at the end of the group so no map numbers shift
    last = g['group_last_map']
    rep('data/maps/map_groups.json', f'    "{last}"\n  ],', f'    "{last}",\n    "{P}_Frlg"\n  ],')

    # host map: warp + gym sign at origin
    hp = f'data/maps/{host}/map.json'
    h = load(hp)
    warp_id = len(h['warp_events'])
    h['warp_events'].append({"x": 0, "y": 0, "elevation": 3, "dest_map": MAP, "dest_warp_id": "1"})
    hs = g['host_script_prefix']
    sign = g.get('sign_label', 'GymSign')  # use another label if the host map already has a GymSign
    h['bg_events'].append({"type": "sign", "x": 0, "y": 0, "elevation": 0,
                           "player_facing_dir": "BG_EVENT_PLAYER_FACING_ANY", "script": f"{hs}_EventScript_{sign}"})
    save(hp, h)
    sp = f'data/maps/{host}/scripts.inc'
    s = open(sp).read().rstrip('\n')
    s += f"""

{hs}_EventScript_{sign}::
	msgbox {hs}_Text_{sign}, MSGBOX_SIGN
	end

{hs}_Text_{sign}::
	.string "{g['place'].upper()} POKéMON GYM\\n"
	.string "LEADER: {L['name']}\\l"
	.string "{g['sign_tagline']}$"
"""
    open(sp, 'w').write(s)

    # gym map, from the Fuchsia template
    m = load('data/maps/FuchsiaCity_Gym_Frlg/map.json')
    m.update(id=MAP, name=f'{P}_Frlg', layout=LAY, region_map_section=g['mapsec'])
    trainers = g['trainers']
    normal = [o for o in m['object_events'] if o['trainer_type'] == 'TRAINER_TYPE_NORMAL']
    objs = []
    for o, t in zip(normal, trainers):
        o = dict(o, graphics_id=g['trainer_gfx'], x=0, y=0, script=f"{P}_EventScript_{t['name'].title()}")
        objs.append(o)
    leader = dict(next(o for o in m['object_events'] if o['script'].endswith('Koga')))
    leader.update(graphics_id=L['gfx'], x=0, y=0, script=f"{P}_EventScript_{L['name'].title()}")
    guy = dict(next(o for o in m['object_events'] if o['script'].endswith('GymGuy')))
    guy.update(x=0, y=0, script=f'{P}_EventScript_GymGuy')
    m['object_events'] = objs + [leader, guy]
    for w in m['warp_events']:
        w['dest_map'] = g['host_map_id']
        w['dest_warp_id'] = str(warp_id)
    for b in m['bg_events']:
        b['script'] = f'{P}_EventScript_GymStatue'
    os.makedirs(f'data/maps/{P}_Frlg', exist_ok=True)
    save(f'data/maps/{P}_Frlg/map.json', m)
    rep('data/event_scripts.s', '\t.include "data/maps/FuchsiaCity_Gym_Frlg/scripts.inc"\n',
        f'\t.include "data/maps/FuchsiaCity_Gym_Frlg/scripts.inc"\n\t.include "data/maps/{P}_Frlg/scripts.inc"\n')

    # flags
    fl = 'include/constants/flags_frlg.h'
    for key, old in (('defeated_flag', g['defeated_flag_slot']), ('reward_flag', g['reward_flag_slot'])):
        n = int(old[-2:], 16)
        rep(fl, f"#define {old}                                                  (SYS_FLAGS + 0x{n:02X})",
            f"#define {g[key]:<59} (SYS_FLAGS + 0x{n:02X}) // {g['place']} Gym (was {old})")

    # trainer ids
    op = 'include/constants/opponents_frlg.h'
    ids = [t['tid'] for t in trainers] + [L['tid']]
    s = open(op).read()
    for t in ids:
        assert f"#define {t} " not in s, f"{t} already exists, pick another name"
    prev_count = f"#define TRAINERS_COUNT_FRLG                      {first}"
    assert prev_count in s
    add = f"// {g['place']} Gym ({T.title()})\n" + '\n'.join(f'#define {t:<42} {first + i}' for i, t in enumerate(ids)) + "\n"
    i = s.index("\n// NOTE: Because each Trainer")
    s = s[:i + 1] + add + s[i + 1:]
    s = s.replace(prev_count, f"#define TRAINERS_COUNT_FRLG                      {first + len(ids)}")
    open(op, 'w').write(s)

    # parties
    def trainer(tid, name, cls, pic, gender, mons, items=None, ai="Check Bad Move"):
        out = f"=== {tid} ===\nName: {name}\nClass: {cls}\nPic: {pic}\nGender: {gender}\nMusic: Serious\n"
        if items:
            out += f"Items: {items}\n"
        return out + f"Double Battle: No\nAI: {ai}\n\n" + "\n".join(mons)
    parts = [trainer(t['tid'], t['name'], g['trainer_class'], g['trainer_pic'], g['trainer_gender'],
                     [mon(sp_, lv, 6) for sp_, lv in t['party']]) for t in trainers]
    parts.append(trainer(L['tid'], L['name'], 'Leader Frlg', L['pic'], L['gender'],
                         [mon(x[0], x[1], 12, x[2], x[3] if len(x) > 3 else None) for x in L['party']],
                         items='Hyper Potion / Hyper Potion / Full Heal',
                         ai='Check Bad Move / Try To Faint / Check Viability'))
    pp = 'src/data/trainers_frlg.party'
    s = open(pp).read()
    if not s.endswith('\n'):
        s += '\n'
    open(pp, 'w').write(s + '\n' + '\n'.join(parts))

    # scripts
    LN = L['name'].title()
    R = g['reward']   # dict: item, name (as shown), explain
    S = f"""{P}_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, {P}_OnFrame_TypeCheck
	.byte 0

@ Runs once each time you enter (VAR_TEMP_F resets on every map change)
{P}_OnFrame_TypeCheck:
	map_script_2 VAR_TEMP_F, 0, {P}_EventScript_TypeCheck
	.2byte 0

{P}_EventScript_TypeCheck::
	setvar VAR_TEMP_F, 1
	check_gym_type TYPE_{T}
	end

@ {T.title()} gym: {g['badge_name']} ({g['badge_flag']}) and {R['name']}
{P}_EventScript_{LN}::
	trainerbattle_single {L['tid']}, {P}_Text_{LN}Intro, {P}_Text_{LN}Defeat, {P}_EventScript_Defeated{LN}, NO_MUSIC
	goto_if_unset {g['reward_flag']}, {P}_EventScript_GiveReward
	msgbox {P}_Text_{LN}PostBattle
	release
	end

{P}_EventScript_Defeated{LN}::
	setflag {g['defeated_flag']}
	setflag {g['badge_flag']}
	goto {P}_EventScript_GiveReward
	end

{P}_EventScript_GiveReward::
	msgbox {P}_Text_{LN}TakeThis
	checkitemspace {R['item']}
	goto_if_eq VAR_RESULT, FALSE, {P}_EventScript_NoRoom
	giveitem_msg {P}_Text_ReceivedReward, {R['item']}
	setflag {g['reward_flag']}
	msgbox {P}_Text_{LN}ExplainReward
	release
	end

{P}_EventScript_NoRoom::
	msgbox {P}_Text_MakeSpaceForThis
	release
	end

"""
    for t in trainers:
        n = t['name'].title()
        S += f"""{P}_EventScript_{n}::
	trainerbattle_single {t['tid']}, {P}_Text_{n}Intro, {P}_Text_{n}Defeat
	msgbox {P}_Text_{n}PostBattle, MSGBOX_AUTOCLOSE
	end

"""
    S += f"""{P}_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set {g['defeated_flag']}, {P}_EventScript_GymGuyPostVictory
	msgbox {P}_Text_GymGuyAdvice
	release
	end

{P}_EventScript_GymGuyPostVictory::
	msgbox {P}_Text_GymGuyPostVictory
	release
	end

{P}_EventScript_GymStatue::
	lockall
	goto_if_set {g['badge_flag']}, {P}_EventScript_GymStatuePostVictory
	msgbox {P}_Text_GymStatue
	releaseall
	end

{P}_EventScript_GymStatuePostVictory::
	msgbox {P}_Text_GymStatuePlayerWon
	releaseall
	end

"""
    def raw(label, lines):
        out = f"{label}::\n"
        for l in lines:
            out += f'\t.string "{l}"\n'
        return out + "\n"
    S += raw(f"{P}_Text_{LN}Intro", L['intro'][:-1] + [L['intro'][-1][:-1] + "{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"])
    S += raw(f"{P}_Text_{LN}Defeat", L['defeat'] + ["Here!\\n", f"Take the {g['badge_name']}!$"])
    S += raw(f"{P}_Text_{LN}PostBattle", L['post'])
    S += raw(f"{P}_Text_{LN}TakeThis", L['take_this'])
    S += raw(f"{P}_Text_ReceivedReward", [f"{{PLAYER}} received {R['name']}\\n", f"from {L['name']}.$"])
    S += raw(f"{P}_Text_{LN}ExplainReward", R['explain'])
    S += raw(f"{P}_Text_MakeSpaceForThis", ["Your BAG is full!\\n", "Make some room and come back.$"])
    for t in trainers:
        n = t['name'].title()
        i, d, p = t['text']
        S += text_block(f"{P}_Text_{n}Intro", i) + text_block(f"{P}_Text_{n}Defeat", d) + text_block(f"{P}_Text_{n}PostBattle", p)
    S += raw(f"{P}_Text_GymGuyAdvice", g['gym_guy_advice'])
    S += raw(f"{P}_Text_GymGuyPostVictory", g['gym_guy_post'])
    for lab, winners in (("GymStatue", "{RIVAL}$"), ("GymStatuePlayerWon", "{RIVAL}, {PLAYER}$")):
        S += raw(f"{P}_Text_{lab}", [f"{g['place'].upper()} POKéMON GYM\\n", f"LEADER: {L['name']}\\p",
                                      "WINNING TRAINERS:\\n", winners])
    open(f'data/maps/{P}_Frlg/scripts.inc', 'w').write(S.rstrip('\n') + '\n')

    # editor gym list
    ep = 'tools/editor/gyms_frlg.json'
    d = load(ep)
    d['gyms'].append({"name": f"{g['place']} Gym", "type": T.title(), "trainers": ids})
    save(ep, d)
    import gen_gym_trainers
    gen_gym_trainers.main()  # src/data/gym_trainers_frlg.h (post-League gym level boost)
    print("ok", P, ids)


if __name__ == '__main__':
    main(sys.argv[1])
