# The disc

How the game starts its libraries, and how it finds and reads its files. Saving is in [memory_card.md](memory_card.md).
The code is in [`gfx_run_filter_over_all_slots.c`](../../src/game/render/gfx_run_filter_over_all_slots.c) (`InitOnce`),
[`src/game/system/`](../../src/game/system) and [`src/core/`](../../src/core).

Statements without a tag are what the matched C does. (assumed) has no proof. Nothing here was watched in the running game.

## Start

`InitOnce` runs once, in this order:

1. Resets the GS and the DMA channels, installs the V-sync callback and sets up the memory for drawing.
2. Waits for the disc, restarts the second processor (IOP) with the image on the disc, starts the RPC layer again and sets
   the media to DVD.
3. Reads sector 1000 and makes the names of the save files from it (`save_build_file_names`).
4. Reads the table of contents with `load_disc_table`: 11 sectors from sector 1001 to `g_disc_table`.
5. Reads the packed programs of the IOP (`iop_modules`), unpacks them and starts ten of them. One is started twice.
6. Opens the controllers, looks at the memory card, and sets up the sound and the file loader (`InitFileLoadSystem`).
7. Asks the console for its region (`console_get_region`) and loads the first texture.

## The table of contents

The game does not use the file system of the disc. `g_disc_table`
([`DiscTable`](../../include/structs/disc_table.h)) has the first sector and the size of every file, in sectors of 2048
bytes. It is made of parts. Each part starts with its own size and its base sector, and the sectors of its files count from
that base.

| Part | What is in it |
|---|---|
| `movies` | the films, two files for each |
| misc | the font, the programs of the IOP, the empty saved game, what every level needs |
| menu | the pictures and texts of the menus, and two maps for each level: without and with the Mapper |
| bonus | the pictures of the extras |
| speech | lines that any level may use: [audio.md](audio.md#speech) |
| scene | transitions between levels, scenes that are not part of a level, the looks of the HUD |
| `held_items` | the model of every gadget and weapon, with its sounds |
| `armor`, `wrenches` | the hero's armor and the levels of his wrench |
| `levels` | where the three tables of each level are |

Only the last part belongs to one level. `load_level_disc_table` reads the three small tables of a level (its files, its sounds
and its scenes) and puts them at the end of `g_disc_table`, over the ones of the level before.

## Reads

| Function | What it does | Waits |
|---|---|---|
| `load_start_request` | reads sectors with `CdStartRead`, then lets the sound driver run | yes |
| `load_run_async_and_wait` | reads through the sound driver, and keeps the music going until it is done | yes |
| `load_start_disc_read_with_callback` | the same, and calls a function at the end | no |
| `load_start_disc_entry` | loads a held item: first its sounds, then its model (`load_continue_stream`) | no |
| `load_request_disc_read_break` | stops a read that nobody needs any more | no |

Only one held item is read at a time. `g_load_slot_index` is its number, -1 when nothing is read. The vendor and the quick select
use it when the hero looks at an item or takes it ([weapons.md](weapons.md)).

A level is loaded by `LoadLevelData` and `LoadLevelChunkFromDisc`. The big part (`level_core`) goes to the top of the memory. The
ground of some levels has up to three chunks with their own sounds (`level_chunks`, `level_banks`), and
[`load_scene_chunk.c`](../../src/levels/shared/system/load_scene_chunk.c) loads the next one while the hero walks.

### The level file

`LoadLevelData` reads the file with everything that is placed in a level: `LevelFile` in `include/structs/level_file.h`. It
starts with a table with the offset of each part, 0 for none. The loader copies each part to the memory after the level and
makes the tables of the game from it, in this order:

| Part | What the loader makes from it |
|---|---|
| `settings` | background colour, fog, where the hero starts, the height below which the hero dies |
| `directional_lights`, `environment_zones`, `environment_samples` | the lights, and which are used where |
| `help_texts` | the texts of the chosen language |
| `ties`, `tie_colors`, `tie_groups` | `g_tie_table` with a matrix for each, and the light on their corners |
| `shrubs`, `shrub_groups` | `g_shrub_table`; a shrub gets lights from the average of its colours |
| `cameras`, `sound_boxes` | `g_camera_defs_l00`, the sounds that belong to places |
| `mobys` | the array of mobys. One that is not there now (`MobySpawnFlags`: its mission is done, or it was killed) is left out |
| `var_table`, `var_data` | the pvars of the mobys, cameras and sound boxes |
| `moby_links`, `var_pointers` | fixes in the pvars: the number of a moby in the file becomes its number now, an offset becomes an address |
| `moby_groups`, `shared_vars` | lists of mobys, and data that several mobys use together |
| `paths`, `rails` | the ways mobys go, and the rails to grind on |
| `cuboids`, `spheres`, `cylinders`, `clip_volumes`, `circle_zones` | the shapes that pvars name by number |
| `camera_collision_grid` | the collision for the camera |
| `occlusion` | what can be seen from where. If the list does not fit the level, everything is always visible |
| `areas` | parts of the level with the lists of what is in them |

The names of the parts are from RAC1, whose file is the same but for four parts. The parts that nothing reads
(`tie_classes`, `shrub_classes`, `moby_classes`) have their names from RAC1's order only.

## What changed since the first game

| | First game | This game |
|---|---|---|
| Table of contents | 0x2960 bytes from sector 1500 | 0x5298 bytes from sector 1001 |
| A level | one archive with a table of its own | three tables: files, sounds, scenes |
