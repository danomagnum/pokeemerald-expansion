# Gyms

This mod has one gym per type, 18 in all. Every gym is type-locked. Each gym has a lobby in front of it, and a tile in the lobby turns you back unless every Pokémon in your party has the gym's type as one of its types (see Gym lobbies below). Any 8 badges are enough to get past the Route 22/23 badge guards to the Pokémon League.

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

## Gym lobbies

Every gym has a lobby between the overworld door and the gym itself, made from a copy of `GymLobby_Template_Frlg` and named after the gym map (`PewterCity_Gym_Lobby_Frlg` and so on). The overworld door leads to lobby warp 0, which leads back out. Lobby warp 1 leads into the gym, and the gym's door leads back to lobby warp 1.

- **Type check:** each lobby has a gate at 7,3 in front of the gym door. It's open (`METATILE_PokemonCenterFrlg_Floor_ShadeLeft`) only while every Pokémon in your party has the gym's type, and closed (`METATILE_PokemonCenterFrlg_CounterBarrier`, impassable) otherwise. The lobby sets it when you enter (`<Gym>_Lobby_OnLoad`), and a trigger tile in front of the gate (`<Gym>_Lobby_EventScript_TypeCheck`, `VAR_TEMP_1`) checks again, so a team swapped at the PC is picked up. With the wrong team it also shows the gym guide's message. A second trigger at 7,2, on the gym side of the gate, always opens it (`EventScript_GymLobbyOpenGate`), so you can walk back out of the gym with any team. The shared script is `EventScript_GymLobbySetGate` in `data/scripts/gym_type_restriction.inc`. The gyms themselves no longer check.
- **PC:** each lobby has a PC (a bg event running `EventScript_PC`), so you can swap teams before the check tile.
- **TM clerks:** every lobby has two clerks at 0,0. `<Gym>_Lobby_EventScript_TMClerk` sells the gym type's TMs with power under 90, plus its status-move TMs. `<Gym>_Lobby_EventScript_TMClerkHigh` sells the ones with power 90 or more, but only once you have that gym's badge. HMs aren't sold. The split is `HIGH` in `nocommit/lobby_tm_clerks.py`.
- **Lobby trainers:** 92 in all, 5 per lobby and 6 in the Cinnabar and Viridian lobbies. Their Pokémon have the gym's type, at about the level of that gym in the original game. Each one gives a held item on your first win, and you can battle them again afterwards like any other trainer. The items are the 92 "other" held items, ranked from weakest to strongest and handed out from the earliest gym to the latest. The Items pocket holds 120 different items (`BAG_ITEMS_COUNT`, raised from 30), and a full pocket would still lose the item.
- **Post-League boost:** the lobby trainers are listed in `tools/editor/gyms_frlg.json` as "<gym> lobby" groups, so they also get the +5 levels per Hall of Fame entry.
- **Placement:** in every lobby the trainers are at 0,0, warp 0 at 0,0, warp 1 at 1,0, the check tile at 2,0 and the PC at 3,0, ready to place in Porymap.
- **Trainer limit:** `MAX_TRAINERS_COUNT_FRLG` went from 768 to 832 to make room (779 used). This moves the trainer and system flags, so saves from before this change won't load correctly.
- **Generator:** `nocommit/make_gym_lobbies.py` made all of this in one run. `make_gym.py` doesn't make a lobby for a new gym.

| Lobby | Type | Levels | Trainers | Items (in trainer order) |
|---|---|---|---|---|
| `ViridianForest_Gym_Lobby_Frlg` | Bug | 9–11 | 5 Bug Catchers | Pure Incense, Cleanse Tag, Smoke Ball, Luck Incense, Amulet Coin |
| `PewterCity_Gym_Lobby_Frlg` | Rock | 11–13 | 5 Hikers | Everstone, Soothe Bell, Full Incense, Lagging Tail, Iron Ball |
| `MtMoon_Gym_Lobby_Frlg` | Fairy | 13–15 | 5 Picnickers | Ring Target, Sticky Barb, Berserk Gene, Destiny Knot, Float Stone |
| `CeruleanCity_Gym_Lobby_Frlg` | Water | 18–20 | 5 Fishermans | Snowball, Absorb Bulb, Cell Battery, Luminous Moss, Berry Juice |
| `Route25_Gym_Lobby_Frlg` | Dark | 20–22 | 5 Cue Balls | Protective Pads, Room Service, Shed Shell, Big Root, Binding Band |
| `VermilionCity_SteelGym_Lobby_Frlg` | Steel | 22–24 | 5 Scientists | Grip Claw, Leek, Lucky Punch, Metal Powder, Quick Powder |
| `VermilionCity_Gym_Lobby_Frlg` | Electric | 23–25 | 5 Rockers | Deep Sea Scale, Deep Sea Tooth, Light Ball, Thick Club, Soul Dew |
| `LavenderTown_Gym_Lobby_Frlg` | Ghost | 25–27 | 5 Channelers | Cornerstone Mask, Wellspring Mask, Hearthflame Mask, Bright Powder, Lax Incense |
| `CeladonCity_Gym_Lobby_Frlg` | Grass | 27–29 | 5 Aroma Ladys | Zoom Lens, Wide Lens, Metronome, Quick Claw, King's Rock |
| `CeladonCity_NormalGym_Lobby_Frlg` | Normal | 29–31 | 5 Gentlemans | Razor Fang, Razor Claw, Scope Lens, Focus Band, Shell Bell |
| `Route13_Gym_Lobby_Frlg` | Flying | 32–34 | 5 Bird Keepers | Mental Herb, White Herb, Power Herb, Mirror Herb, Damp Rock |
| `FuchsiaCity_Gym_Lobby_Frlg` | Poison | 36–38 | 5 Tamers | Heat Rock, Smooth Rock, Icy Rock, Electric Seed, Psychic Seed |
| `SaffronCity_Dojo_Lobby_Frlg` | Fighting | 37–39 | 5 Crush Girls | Misty Seed, Grassy Seed, Terrain Extender, Light Clay, Utility Umbrella |
| `SaffronCity_Gym_Lobby_Frlg` | Psychic | 39–41 | 5 Psychics | Exp. Share, Lucky Egg, Safety Goggles, Covert Cloak, Clear Amulet |
| `SafariZone_Gym_Lobby_Frlg` | Dragon | 40–42 | 5 Cooltrainers | Ability Shield, Punching Glove, Throat Spray, Blunder Policy, Eject Pack |
| `Route20_Gym_Lobby_Frlg` | Ice | 42–44 | 5 Cooltrainers | Eject Button, Red Card, Air Balloon, Heavy-Duty Boots, Booster Energy |
| `CinnabarIsland_Gym_Lobby_Frlg` | Fire | 44–46 | 6 Burglars | Black Sludge, Rocky Helmet, Muscle Band, Wise Glasses, Loaded Dice, Expert Belt |
| `ViridianCity_Gym_Lobby_Frlg` | Ground | 46–48 | 6 Ruin Maniacs | Leftovers, Eviolite, Assault Vest, Weakness Policy, Focus Sash, Life Orb |

## TMs

There are 240 TMs. TM01–TM50 are the original Gen 3 TMs, kept so that gym rewards and item balls still give the same moves. TM51–TM240 are the 190 Scarlet and Violet TM moves that weren't already a TM or HM, in alphabetical order (`FOREACH_TM` in `include/constants/tms_hms.h`). Surf, Fly and Waterfall stay HMs.

- **Learnsets:** the build regenerates which Pokémon can learn each TM from `tms_hms.h`, so the new TMs work with no other changes.
- **Item ids:** TM101–TM240 use item ids after the last existing item, so no other item's id changed (`include/constants/items.h`).
- **Single use:** `I_REUSABLE_TMS` is FALSE in `include/config/item.h`, so a TM is used up when taught. You can buy more from the lobby clerks.
- **Prices:** new TMs cost ₽3,000 under 70 power or for status moves, ₽5,000 for 70–85 power and ₽10,000 for 90 or more. TM01–TM50 stay at ₽3,000.
- **TM pocket:** `BAG_TMHM_COUNT` is 248, enough for every TM and HM. To fit that in the save, `FREE_MYSTERY_EVENT_BUFFERS` is TRUE in `include/config/save.h`, which drops Mystery Event (e-Reader and link scripts) support.
- **Generator:** `nocommit/add_gen9_tms.py`.


The badge strip on the front of the trainer card shows all 18 badges as the battle type icons, in type chart order (Normal, Fire, Water, Grass, Electric, Ice, Fighting, Poison, Ground, Flying, Psychic, Bug, Rock, Ghost, Dragon, Dark, Steel, Fairy). Badges you have are in color; missing ones are grey. The code is in `src/trainer_card.c` (`sTypeBadges`, `CreateTypeBadgeIcons`).

## Level cap and post-League gym levels

- **Level cap:** until you enter the Hall of Fame, your Pokémon can't go past level `B_LEVEL_CAP_CONSTANT` (50). At the cap they get no EXP, and Rare Candies and the Day Care won't take them past it. After your first Hall of Fame entry (`FLAG_SYS_GAME_CLEAR`) the cap is gone. Settings are in `include/config/caps.h` (`B_LEVEL_CAP_TYPE` is `LEVEL_CAP_UNTIL_LEAGUE`, `B_EXP_CAP_TYPE` is `EXP_CAP_HARD`); the rule is in `GetCurrentLevelCap` in `src/caps.c`.
- **Gym levels after the League:** every gym leader and gym trainer gets `OW_GYM_LEVELS_PER_LEAGUE_WIN` (5) extra levels for each Hall of Fame entry (`GAME_STAT_ENTERED_HOF`). This adds to the per-rematch boost (`OW_TRAINER_WINS_PER_LEVEL`). It's in `GetTrainerLevelBonus` in `src/battle_setup.c`.
- **League levels after the League:** the Elite Four and the Champion (first-run and rematch teams) also get `OW_LEAGUE_LEVELS_PER_LEAGUE_WIN` (5) extra levels per Hall of Fame entry. The list is `IsLeagueTrainer` in `src/battle_setup.c`. The rematch teams are already stronger than the first-run teams, and this adds on top.
- **Which trainers count:** the trainers listed in `tools/editor/gyms_frlg.json`. `src/data/gym_trainers_frlg.h` is generated from it by `python3 tools/editor/gen_gym_trainers.py`; `make_gym.py` reruns it. If you add or move gym trainers by hand, rerun it.

