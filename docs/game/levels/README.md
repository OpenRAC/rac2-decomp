# Levels

One page for each of the 27 levels. How the levels are stored and built is in [../../build/levels.md](../../build/levels.md).

| Level | Planet | Place | Page |
|---:|---|---|---|
| 0 | Aranos | Flying Lab | [aranos_tutorial.md](aranos_tutorial.md) |
| 1 | Oozla | Megacorp Outlet | [oozla.md](oozla.md) |
| 2 | Maktar Nebula | Maktar Resort | [maktar_nebula.md](maktar_nebula.md) |
| 3 | Endako | Megapolis | [endako.md](endako.md) |
| 4 | Barlow | Vukovar Canyon | [barlow.md](barlow.md) |
| 5 | Feltzin System | Thug Rendezvous | [feltzin_system.md](feltzin_system.md) |
| 6 | Notak | Canal City | [notak.md](notak.md) |
| 7 | Siberius | Frozen Base | [siberius.md](siberius.md) |
| 8 | Tabora | Mining Area | [tabora.md](tabora.md) |
| 9 | Dobbo | Testing Facility | [dobbo.md](dobbo.md) |
| 10 | Hrugis Cloud | Deep Space Disposal | [hrugis_cloud.md](hrugis_cloud.md) |
| 11 | Joba | Megacorp Games | [joba.md](joba.md) |
| 12 | Todano | Megacorp Armory | [todano.md](todano.md) |
| 13 | Boldan | Silver City | [boldan.md](boldan.md) |
| 14 | Aranos | Flying Lab | [aranos_prison.md](aranos_prison.md) |
| 15 | Gorn | Thugs-4-Less Fleet | [gorn.md](gorn.md) |
| 16 | Snivelak | Thug HQ | [snivelak.md](snivelak.md) |
| 17 | Smolg | Distribution Facility | [smolg.md](smolg.md) |
| 18 | Damosel | Allgon City | [damosel.md](damosel.md) |
| 19 | Grelbin | Tundor Wastes | [grelbin.md](grelbin.md) |
| 20 | Yeedil | Protopet Factory | [yeedil.md](yeedil.md) |
| 22 | Dobbo Orbit |  | [dobbo_orbit.md](dobbo_orbit.md) |
| 23 | Damosel Orbit |  | [damosel_orbit.md](damosel_orbit.md) |
| 24 | Ship Shack | Slim Cognito's | [ship_shack.md](ship_shack.md) |
| 25 | Wupash Nebula |  | [wupash_nebula.md](wupash_nebula.md) |
| 26 | Jamming Array |  | [jamming_array.md](jamming_array.md) |
| 30 | Insomniac Museum |  | [insomniac_museum.md](insomniac_museum.md) |

## How to read the pages

- **Missions** come from the game's own list: `g_level_mission_lists`, one list of 0x28 byte rows for each level. A row has the
  text, a condition to show it and a condition for "done". `progress_condition_met` tests them.
- **Conditions**: "progress flag `TABORA_SHIP_FOUND`" is
  `g_game_flag_table[PROGRESS_TABORA_SHIP_FOUND]`, a byte of the save file
  ([`progress_flag.h`](../../../include/enums/progress_flag.h) has all the names). "map marker 3" is
  `g_map_marker_table[3]`. "scene 34 has played" is bit 34 of `g_scene_played_bits`; scenes 0 to 31 are movies.
- **Enemies** are the classes that the Monsterpedia lists.
- **A name in bold** is the game's own name of the object. With a \* it comes from the model list of the PS3 version, so it
  is likely but not checked on PS2.
- **Class** is `Moby.oclass`. All classes of the game are in [../moby-classes.md](../moby-classes.md).
- **Placed** is how many the level file has on the NTSC disc (v1.01). "made by code": only the game makes them.
- What an object is comes from its code. Nothing was tested in a running game.

Times are in ticks, 60 in a second. Distances are metres of the game (assumed). A cuboid is an unseen box in the level that
the code asks "is the hero in it".

The tables are made from the code, the names and the level files. The texts above and between them are written by hand.
