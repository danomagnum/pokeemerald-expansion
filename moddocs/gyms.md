# Gyms

This mod has one gym per type, 18 in all. Every gym is type-locked: when you walk in, you're sent back out unless every Pokémon in your party has the gym's type as one of its types (`check_gym_type` in each gym's `scripts.inc`). Any 8 badges are enough to get past the Route 22/23 badge guards to the Pokémon League.

| Badge | Type | Location | Leader | Badge name | Map |
|---|---|---|---|---|---|
| 01 | Rock | Pewter City | Brock | Boulder Badge | `PewterCity_Gym_Frlg` |
| 02 | Water | Cerulean City | Misty | Cascade Badge | `CeruleanCity_Gym_Frlg` |
| 03 | Electric | Route 10 (moved from Vermilion City) | Lt. Surge | Thunder Badge | `VermilionCity_Gym_Frlg` |
| 04 | Grass | Celadon City | Erika | Rainbow Badge | `CeladonCity_Gym_Frlg` |
| 05 | Poison | Fuchsia City | Koga | Soul Badge | `FuchsiaCity_Gym_Frlg` |
| 06 | Psychic | Saffron City | Sabrina | Marsh Badge | `SaffronCity_Gym_Frlg` |
| 07 | Fire | Cinnabar Island | Blaine | Volcano Badge | `CinnabarIsland_Gym_Frlg` |
| 08 | Ground | Viridian City | Giovanni | Earth Badge | `ViridianCity_Gym_Frlg` |
| 09 | Flying | Route 13 | Skye | Gale Badge | `Route13_Gym_Frlg` |
| 10 | Normal | Celadon City (second gym) | Duncan | Plaza Badge | `CeladonCity_NormalGym_Frlg` |
| 11 | Fighting | Saffron City (Fighting Dojo) | Koichi (Karate Master) | Fist Badge | `SaffronCity_Dojo_Frlg` |
| 12 | Bug | Viridian Forest | Silas | Husk Badge | `ViridianForest_Gym_Frlg` |
| 13 | Ghost | Lavender Town | Selene | Shade Badge | `LavenderTown_Gym_Frlg` |
| 14 | Steel | Vermilion City (Surge's old gym door) | Brandt | Anvil Badge | `VermilionCity_SteelGym_Frlg` |
| 15 | Ice | Route 20 | Frieda | Frost Badge | `Route20_Gym_Frlg` |
| 16 | Dragon | Safari Zone (West area) | Astrid | Scale Badge | `SafariZone_Gym_Frlg` |
| 17 | Dark | Route 25 | Vance | Dusk Badge | `Route25_Gym_Frlg` |
| 18 | Fairy | Mt. Moon (Summit) | Celeste | Moon Badge | `MtMoon_Gym_Frlg` |

## Notes

- **Badge flags:** badges 01–08 are the original `FLAG_BADGE01_GET`–`FLAG_BADGE08_GET`. Badges 09–18 are `FLAG_BADGE09_GET`–`FLAG_BADGE18_GET` (system flags `0x8D0`–`0x8D9`) in `include/constants/flags_frlg.h`. `GetBadgeCount()` (also a script special) counts all 18.
- **Trainer card:** it still shows only the original 8 badge icons.
- **Rewards:** Skye gives TM40 (Aerial Ace). Silas gives a SilverPowder. Koichi still lets you pick Hitmonlee or Hitmonchan. Selene gives TM30 (Shadow Ball). Duncan gives TM42 (Facade). Astrid gives TM02 (Dragon Claw). Frieda gives TM13 (Ice Beam). Brandt gives TM23 (Iron Tail). Vance gives TM46 (Thief). Celeste gives a Moon Stone.
- **Fighting Dojo:** the existing Saffron dojo became the Fighting gym. It kept its four Black Belts, and Koichi became the leader with a bigger team.
- **New gyms:** Route 13, Viridian Forest, Lavender Town, the Celadon Normal gym, the Safari Zone, Route 20, Route 25, the Vermilion Steel gym and the Mt. Moon Summit each have their own copy of the Fuchsia Gym layout. You reach each one through a warp on its outside map, which also has a gym sign. To add another, run `tools/editor/make_gym.py` with a spec file.
- **Lt. Surge's gym moved:** its map is unchanged (it keeps the name `VermilionCity_Gym_Frlg`). Its door now warps to and from a warp on Route 10, and its sign moved to Route 10 (`Route10_EventScript_ElectricGymSign`). Vermilion's old gym door and sign now belong to the Steel gym.
- **Safari Zone gym:** your Safari steps are paused inside the gym (`SafariZoneTakeStep` in `src/safari_zone.c`) and start again when you leave.
- **Editor:** gym trainers are grouped by gym in `tools/editor/gyms_frlg.json`.
- **Badge requirements removed:** the Viridian Gym is open from the start, and every Pokémon obeys regardless of badges.

## Trainer card

The badge strip on the front of the trainer card shows all 18 badges as the battle type icons, in type chart order (Normal, Fire, Water, Grass, Electric, Ice, Fighting, Poison, Ground, Flying, Psychic, Bug, Rock, Ghost, Dragon, Dark, Steel, Fairy). Badges you have are in color; missing ones are grey. The code is in `src/trainer_card.c` (`sTypeBadges`, `CreateTypeBadgeIcons`).

## Level cap and post-League gym levels

- **Level cap:** until you enter the Hall of Fame, your Pokémon can't go past level `B_LEVEL_CAP_CONSTANT` (50). At the cap they get no EXP, and Rare Candies and the Day Care won't take them past it. After your first Hall of Fame entry (`FLAG_SYS_GAME_CLEAR`) the cap is gone. Settings are in `include/config/caps.h` (`B_LEVEL_CAP_TYPE` is `LEVEL_CAP_UNTIL_LEAGUE`, `B_EXP_CAP_TYPE` is `EXP_CAP_HARD`); the rule is in `GetCurrentLevelCap` in `src/caps.c`.
- **Gym levels after the League:** every gym leader and gym trainer gets `OW_GYM_LEVELS_PER_LEAGUE_WIN` (5) extra levels for each Hall of Fame entry (`GAME_STAT_ENTERED_HOF`). This adds to the per-rematch boost (`OW_TRAINER_WINS_PER_LEVEL`). It's in `GetTrainerLevelBonus` in `src/battle_setup.c`.
- **League levels after the League:** the Elite Four and the Champion (first-run and rematch teams) also get `OW_LEAGUE_LEVELS_PER_LEAGUE_WIN` (5) extra levels per Hall of Fame entry. The list is `IsLeagueTrainer` in `src/battle_setup.c`. The rematch teams are already stronger than the first-run teams, and this adds on top.
- **Which trainers count:** the trainers listed in `tools/editor/gyms_frlg.json`. `src/data/gym_trainers_frlg.h` is generated from it by `python3 tools/editor/gen_gym_trainers.py`; `make_gym.py` reruns it. If you add or move gym trainers by hand, rerun it.

