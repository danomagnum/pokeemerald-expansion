# FRLG editor

A local browser editor for the FireRed/LeafGreen data in this tree, with one
tab per part of the game: **Wild Pokémon** and **Trainers** so far. New tabs
drop into `modules/`. See [Adding a tab](#adding-a-tab) below.

```
python3 tools/editor/editor.py
```

This opens the editor at http://127.0.0.1:8723/ (only reachable from this
computer). Press Save (or Ctrl+S), then rebuild as usual with `make firered`.

Saving only rewrites what you changed. A save with no edits leaves every file
byte-for-byte as it was, so `git diff` shows exactly your edits.

## Wild Pokémon

The tables live in `src/data/wild_encounters.json`, the same file as
Emerald's. The build turns it into `src/data/wild_encounters.h` with
`tools/wild_encounters/wild_encounters_to_header.py`. A table belongs to
FireRed or LeafGreen when its `base_label` contains `FireRed` or `LeafGreen`
(`sRoute1_FireRed`). The editor only shows and writes those; Emerald tables
and the Battle Pyramid / Pike groups are left alone.

Pick the game at the top (FireRed by default; the two start out identical, and
editing one doesn't change the other). Pick a map on the left, or type a
Pokémon's name in the search box to see every map it appears on.

Each table shows a bar with the real odds of every Pokémon. In the "Want %"
column you type the odds you'd like, and the editor arranges the game's fixed
slots to get as close as it can. "Gets %" shows the result, and it's
highlighted when the slots can't hit your number exactly. Changing a Pokémon's
level range applies to all of its slots. Open "Individual slots" to edit one
slot at a time.

Click "Region overview" for a schematic map of Kanto and the Sevii Islands.
Hover a location to see its Pokémon, with odds and levels for every floor, or
click it to keep it in the side panel. Pick a Pokémon or a type to light up
every place it appears, brighter where it's more common. You can also filter
by time of day and by method. "Edit …" links jump straight to that map's
tables.

### Times of day

The Default tab is the table with no time in its label. The other tabs make
a time-of-day version (label `sRoute1_Night_FireRed`) that replaces only the
encounter types it has. These only matter with `OW_TIME_OF_DAY_ENCOUNTERS`
set to `TRUE` in `include/config/overworld.h` (off by default, in which case
the Default table is used all day).

### Slot odds

The game picks a slot with fixed odds (the `fields` at the top of the JSON),
so a table's percentages can only be made of these numbers:

| Table | Slots | Odds per slot (%) |
| --- | --- | --- |
| Grass / cave | 12 | 20 20 10 10 10 10 5 5 4 4 1 1 |
| Surfing, Rock Smash | 5 | 60 30 5 4 1 |
| Old Rod | 2 | 70 30 |
| Good Rod | 3 | 60 20 20 |
| Super Rod | 5 | 40 40 15 4 1 |

The encounter rate is how often a step triggers a battle (vanilla routes use
21, caves 7 to 10).

### Notes

- The editor works on FireRed only: LeafGreen tables stay in the file untouched.
  To edit LeafGreen too, set `VERSIONS = ['FireRed', 'LeafGreen']` in
  `modules/wild/__init__.py`.
- Porymap names a new map's tables `_Frlg` (used by both games). The editor shows
  them and saves them back as `_FireRed`. (With LeafGreen on, it lists them under
  both games, tagged FR+LG, and keeps them `_Frlg` while both games match.)
- Each map needs one base label per game: a night table must share its day
  table's label (`sRoute1_FireRed` and `sRoute1_FireRed_Night`). A second label for
  the same map makes a second header that the game never reaches.
- Six Island Altering Cave has 9 tables, one per value of
  `VAR_ALTERING_CAVE_WILD_SET`. Keep them together.
- The species list shows every Pokémon and form. Untick "Show species beyond
  Gen 3 and forms" to limit it to the original 386 (the editor remembers it).
  Regional forms can be typed either way: "Rattata Alola" or "Alolan Rattata".
- Types come from `src/data/pokemon/species_info`, with the expansion's
  updated types (Clefairy is Fairy). A few form-only species have no type the
  editor can read and show "type unknown".

## Trainers

Every FRLG trainer lives in `src/data/trainers_frlg.party`, the
Showdown-style text that `trainerproc` turns into `src/data/trainers_frlg.h`
(the format is described at the top of `src/data/trainers.party`).

When you save, trainers you didn't touch are written back exactly as they
were, comments and blank lines included. In a trainer you changed, each line
whose value didn't change keeps its original text (so `- Faint Attack` stays
`Faint Attack`), and only the changed lines are rewritten. Fields the editor
doesn't edit (Ability, Nature, EVs, nicknames, Mugshot, …) are shown and kept
as they are.

"Group by" at the top of the sidebar switches between two lists:

- **Location** (default): every trainer under the place they're battled,
  with the floors and rooms of one place together (Mt Moon, SS Anne, Silph
  Co) and the floor shown next to the name. Rematches (`TRAINER_X_2`, `_3`, …)
  sit with the first battle. Trainers no map script battles (unused ones in
  vanilla FRLG) are listed last. The place comes from the map scripts: the
  map whose object event or `scripts.inc` battles the trainer, or for the
  shared `data/scripts/trainers_frlg.inc` the map in the script's label
  (`Route3_EventScript_Ben`).
- **Gym**: gym trainers under their gym, then everyone else under "Other
  trainers".

Search by name, class, place, `TRAINER_` constant, number or Pokémon. Click a gym's header to rename it, set its type, or delete it (only
when empty); "+ New gym" adds one, and a trainer joins a gym with the Gym
field on their page. Any Pokémon in a gym that doesn't share the gym's type
is flagged, with a count in the sidebar.

Gyms are an editor-only grouping, kept in `tools/editor/gyms_frlg.json`; the
build doesn't read it. The groups and types were carried over from the
Complete-Fire-Red-Upgrade editor's data.

Per Pokémon: species, level (blank means 100), IVs (one number for all six
stats, or `0 HP / 31 Atk / …`; blank means 31), held item and up to four
moves. With no moves listed, a Pokémon knows the last moves it learns by
level. The trainer number is its `TRAINER_` constant's value from
`include/constants/opponents_frlg.h`, so trainers can't be added, removed or
reordered here.

## Adding a tab

```
tools/editor/
  editor.py            server; finds every module and serves the page
  shared.py            Python helpers for all modules (paths, maps, species, types, items, moves)
  gyms_frlg.json       editor-only gym groups for the Trainers tab
  web/                 page shell: tabs, Save button, shared styles, App helpers (app.js)
  modules/
    wild/              Wild Pokémon tab
    trainers/          Trainers tab
      __init__.py        backend: TITLE, ORDER, meta(), load(), validate(), save()
      trainers.js/.css   frontend, loaded into the page
    _template/         starting point for a new tab (skipped because of the _)
```

1. Copy `modules/_template` to `modules/<name>` and rename `template.js`.
2. In `__init__.py`, point `DATA_FILE` at the data the build uses, and fill in
   `load`, `validate` and `save`. Put Python helpers more than one tab needs in
   `shared.py`.
3. In the `.js` file, change the id to `<name>` and build the UI inside `root`.
   `App` gives you the shared pieces: `App.api(id, 'data' | 'meta' | 'save', body)`,
   `App.markDirty()`, `App.common` (FRLG maps, species with types, type names),
   `App.speciesLabel`, `App.parseSpecies`, `App.typesHtml`, `App.mapName`,
   `App.errorsHtml`, `App.keepFocus` and the shared `<datalist id="speciesList">`
   for species inputs.
4. Prefix element ids with `<name>-` and scope CSS rules with
   `[data-module="<name>"]` so tabs don't clash.
5. Restart `editor.py`. The header Save button (and Ctrl+S) saves every tab
   with changes, and each tab shows a dot while it has unsaved edits.
