# Start menu second page

The start menu has a second page of field actions. Press **Left** or **Right** while the start menu is open to swap between the normal menu and this page. The menu reopens on the normal page each time.

The second page has these entries:

| Entry | Who can use it | What it does |
|---|---|---|
| HEAL | Anyone, while uses are left | Fully heals the party and says how many uses are left. |
| FLY | A party Pokémon that knows Fly **or** is Flying type | Opens the Fly map. |
| DIG | A party Pokémon that knows Dig **or** is Ground type | Escapes from a cave or dungeon, like the Dig field move. |
| FLASH | A party Pokémon that knows Flash **or** is Electric type | Lights up a dark cave. |
| REPEL | A party Pokémon that is Poison type | Turns the permanent repel on or off. |
| WAIT | Anyone | Passes time until Midnight (0:00), Morning (6:00), Noon (12:00) or Evening (19:00). |
| EXIT | Anyone | Closes the menu. |

No badges are needed for any of them.

## Greyed-out entries

An entry is greyed out when nobody in the party qualifies, or when HEAL has no uses left. A greyed-out entry does nothing when you select it. If an entry is usable but the move can't be used where you are (for example, DIG outside a cave), you get the usual "can't use that here" message instead.

The first party Pokémon that qualifies is the one shown using the move.

## HEAL

- You get `OW_START_MENU_HEALS` uses (3 by default, set in `include/config/overworld.h`).
- After each heal, a message says how many uses are left.
- Healing at a Pokémon Center nurse refills it, and so does blacking out, since you wake up at a Pokémon Center.
- The count is saved in SaveBlock3 (`startMenuHealsUsed`).

## FLY

FLY uses the normal Fly map. Because `OW_FLY_ALL_LOCATIONS` is TRUE, every town and city can be flown to from the start, even ones you haven't visited.

## REPEL

- It works like a Repel that never runs out: wild Pokémon below your lead Pokémon's level don't appear.
- Selecting it again turns it off. A message says whether it's on or off.
- Using **any PC** (Pokémon Center PCs or the bedroom PC) turns it off without a message.
- It's stored in `FLAG_PERMA_REPEL`, which `OW_FLAG_PERMA_REPEL` points to.
- Swapping your only Poison type out of the party leaves the repel on until a PC turns it off.

## WAIT

- Only shown when `OW_USE_FAKE_RTC` is TRUE. The game clock runs from play time: each second of play is 20 in-game seconds (`OW_ALTERED_TIME_RATIO`), so a day takes 72 minutes.
- It always moves the clock forward to the next time you pick. Morning and Evening use `MORNING_HOUR_BEGIN` and `EVENING_HOUR_BEGIN` from `include/constants/rtc.h`.
- The script is `EventScript_StartMenuWait` in `data/scripts/field_move_scripts.inc`, and it calls the `SetFakeRtcHour` special (`src/fake_rtc.c`).

## Code

- **Menu, pages and greying:** `src/start_menu.c` (`BuildFieldMovesStartMenu`, `GetStartMenuActionUser`).
- **Party check (move or type):** `GetPartyMonForMoveOrType` in `src/field_player_avatar.c`.
- **Heal and repel scripts:** `EventScript_StartMenuHeal` and `EventScript_StartMenuRepel` in `data/scripts/field_move_scripts.inc`.

# Other field changes

## Cut, Surf and Strength

You no longer need badges for these, and the move itself is optional. Walk up to the tree, water or boulder and press A. The game picks the first party Pokémon that qualifies.

| Obstacle | Who can do it | Config |
|---|---|---|
| Cut tree | A Pokémon that knows Cut **or** is Grass type | |
| Water (Surf) | A Pokémon that knows Surf **or** is Water type | |
| Boulder (Strength) | A Pokémon that knows Strength **or** has an Attack stat above the limit | `OW_STRENGTH_MIN_ATTACK` (100) in `include/config/overworld.h` |

If nobody qualifies, you get the game's usual message for that obstacle. For trees, the message also says a Grass-type Pokémon could cut it.

The party checks are `GetPartyCutterSlot`, `GetPartySurferSlot` and `GetPartyStrengthSlot` in `src/field_player_avatar.c`. The scripts that use them are in `data/scripts/field_move_scripts.inc`.

## Other changes

- **Field moves from the party menu:** Cut, Surf, Strength, Fly and Flash no longer need badges.
- **Running shoes:** you have them from the start of a new game.
- **No Oak's Parcel:** right after the rival battle in the lab, Oak calls you over, your rival comes back, and Oak hands you both a Pokédex plus five Poké Balls for you. If that scene is ever skipped, talking to Oak starts it. The Viridian Mart clerk just sells things; there is no parcel errand. The changes are in `PalletTown_ProfessorOaksLab_Frlg/scripts.inc` and `ViridianCity_Mart_Frlg/scripts.inc`.
- **DexNav:** it's in the normal start menu from the start (`FLAG_DEXNAV_GET`).
- **Instant text:** Options → Text Speed has an INSTANT setting. Setting `FLAG_INSTANT_TEXT` forces instant text regardless of the menu.
- **Trainers only battle when talked to:** while `FLAG_NO_TRAINER_SEE` is set (`OW_FLAG_NO_TRAINER_SEE`), trainers don't spot you. It's off by default. Toggle it from the debug menu (Flags → Toggle Trainer See OFF) or with `setflag`/`clearflag`.
- **No collision:** while `FLAG_NO_COLLISION` is set (or toggled from the debug menu), you can walk through walls.

## Night encounters

Every Kanto route with grass (except Route 21, which is all Tangela) and the Sevii outdoor routes have a `_Night` land table in `src/data/wild_encounters.json`, for both FireRed and LeafGreen. Levels match the day table; only species change: Pidgey→Hoothoot, Pidgeotto→Noctowl, Spearow→Murkrow, Fearow→Noctowl (Honchkrow at 36+), Caterpie/Metapod→Spinarak, Weedle/Kakuna→Venonat, Mankey→Zubat, Primeape→Golbat, Jigglypuff→Clefairy, Growlithe/Vulpix→Houndour, Doduo→Houndour (Houndoom at 24+), Sentret→Hoothoot, and Voltorb→Gastly on Route 10. Surf, fishing and Rock Smash fall back to the day tables.
