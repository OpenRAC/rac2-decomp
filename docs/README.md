# Docs

Every doc of this repository, by folder. New here? Read [building.md](build/building.md), then
[CONTRIBUTING.md](../CONTRIBUTING.md).

## build/: build and check the match

| Doc | What it covers |
|---|---|
| [building.md](build/building.md) | Setup, the SN tools, the build, the container, CI, the compilers |
| [versions.md](build/versions.md) | USA v1.01, PAL and USA v2.00: dumps, catalogues, builds and reports |
| [levels.md](build/levels.md) | The 27 level programs and the function catalogue |
| [compiler-notes.md](build/compiler-notes.md) | The compiler and what was measured of it |

## contributing/: write and review code

| Doc | What it covers |
|---|---|
| [matching-blockers.md](contributing/matching-blockers.md) | Shared matching blockers: what was tried and what is open |
| [style.md](contributing/style.md) | Names, comments, markers and format |
| [refactor.md](contributing/refactor.md) | How to make matched C easier to read without changing a byte |
| [names.md](contributing/names.md) | Readable names on top of the address names |
| [layout.md](contributing/layout.md) | Which folder a file belongs in, and how files move |
| [permuter.md](contributing/permuter.md) | decomp-permuter for near misses |

## game/: how the game works

| Doc | What it covers |
|---|---|
| [tour.md](game/tour.md) | A first walk through the code: from a button to the picture |
| [conventions.md](game/conventions.md) | How to read the code: names, macros, records, markers |
| [architecture.md](game/architecture.md) | The programs, the folders, and where to look for something |
| [system.md](game/system.md) | Boot, from level to level, the loop of a level, memory |
| [gameplay.md](game/gameplay.md) | Game modes, a frame of play, checkpoints, hits |
| [core.md](game/core.md) | The libraries in `src/core/`: which one each folder is, and who uses it |
| [render.md](game/render.md) | How a frame is drawn |
| [data-structures.md](game/data-structures.md) | The large records and their headers |
| [mobys.md](game/mobys.md) | The objects of the game: the record, its flags, its states and its private data |
| [hero.md](game/hero.md) | How the player works: one frame, states, jumps, water, ground |
| [hero_motion.md](game/hero_motion.md) | How the hero moves: steering, slopes, ledges, wall jumps, joints, being hit |
| [hero_items.md](game/hero_items.md) | What the hero holds and wears: slots, choosing, the Wrench, the Swingshot |
| [cheats.md](game/cheats.md) | The cheats: skill points, what each one does, three that are never shown, and the secret button codes |
| [cut_content.md](game/cut_content.md) | Cut weapons, missions, menus and objects that are still on the disc |
| [datamining.md](game/datamining.md) | Left in the game: debug messages, unused texts and numbers |
| [pvars.md](game/pvars.md) | The private data of each kind of moby, and where its struct is |
| [moby-classes.md](game/moby-classes.md) | Every kind of object: its name, update function, levels, count, and struct |
| [effects.md](game/effects.md) | Particles, explosions, trails, lights |
| [water.md](game/water.md) | Water: tiles, ripples, and how the Thermanator freezes it |
| [arenas.md](game/arenas.md) | The arenas of Maktar and Joba: challenges, every round, and who may attack |
| [races.md](game/races.md) | The hoverbike races: laps, prizes, weapons, and how the other racers think |
| [movie.md](game/movie.md) | Films and cutscenes |
| [audio.md](game/audio.md) | Sounds, music and speech: voices, volumes, the three streams |
| [disc.md](game/disc.md) | How the game starts, the table of contents of the disc, and how files are read |
| [memory_card.md](game/memory_card.md) | Saving and loading, and the weapons from a save of the first game |
| [weapons.md](game/weapons.md) | The table of weapons and items: prices, ammo, levels, damage, and where each one is in the code |
| [camera.md](game/camera.md) | The cameras: who takes over, the one behind the hero, requests, blends |
| [ui.md](game/ui.md) | The HUD and the menus: widgets, movement, screens, and how a level adds its own |
| [original_bugs.md](game/original_bugs.md) | Mistakes in the original code that a port has to keep |
| [levels/](game/levels/README.md) | One page for each level: missions, enemies, every object and file |
| [shared_objects.md](game/shared_objects.md) | Crates, bolts, teleporters, doors, switches and other objects that levels share |
| [shared-enemies.md](game/shared-enemies.md) | The enemies that levels share, and how they behave |
| [engine-symbol-names.md](game/engine-symbol-names.md) | Engine symbol names from the August 8 prototype |
| [assert-message-names.md](game/assert-message-names.md) | Names from assert messages ([table](game/assert-message-names.tsv)) |
| [moby-dispatch-tables.md](game/moby-dispatch-tables.md) | Moby dispatch tables ([table](game/moby-dispatch.tsv)) |
| [vu-microprograms.md](game/vu-microprograms.md) | VU microprograms |
| [community-engine-reference.md](game/community-engine-reference.md) | Community research on the engine |

### game/levels/: one page for each level

| Doc | Level |
|---|---|
| [aranos_tutorial.md](game/levels/aranos_tutorial.md) | 0: Aranos, Flying Lab |
| [oozla.md](game/levels/oozla.md) | 1: Oozla, Megacorp Outlet |
| [maktar_nebula.md](game/levels/maktar_nebula.md) | 2: Maktar Nebula, Maktar Resort |
| [endako.md](game/levels/endako.md) | 3: Endako, Megapolis |
| [barlow.md](game/levels/barlow.md) | 4: Barlow, Vukovar Canyon |
| [feltzin_system.md](game/levels/feltzin_system.md) | 5: Feltzin System, Thug Rendezvous |
| [notak.md](game/levels/notak.md) | 6: Notak, Canal City |
| [siberius.md](game/levels/siberius.md) | 7: Siberius, Frozen Base |
| [tabora.md](game/levels/tabora.md) | 8: Tabora, Mining Area |
| [dobbo.md](game/levels/dobbo.md) | 9: Dobbo, Testing Facility |
| [hrugis_cloud.md](game/levels/hrugis_cloud.md) | 10: Hrugis Cloud, Deep Space Disposal |
| [joba.md](game/levels/joba.md) | 11: Joba, Megacorp Games |
| [todano.md](game/levels/todano.md) | 12: Todano, Megacorp Armory |
| [boldan.md](game/levels/boldan.md) | 13: Boldan, Silver City |
| [aranos_prison.md](game/levels/aranos_prison.md) | 14: Aranos, Flying Lab |
| [gorn.md](game/levels/gorn.md) | 15: Gorn, Thugs-4-Less Fleet |
| [snivelak.md](game/levels/snivelak.md) | 16: Snivelak, Thug HQ |
| [smolg.md](game/levels/smolg.md) | 17: Smolg, Distribution Facility |
| [damosel.md](game/levels/damosel.md) | 18: Damosel, Allgon City |
| [grelbin.md](game/levels/grelbin.md) | 19: Grelbin, Tundor Wastes |
| [yeedil.md](game/levels/yeedil.md) | 20: Yeedil, Protopet Factory |
| [dobbo_orbit.md](game/levels/dobbo_orbit.md) | 22: Dobbo Orbit |
| [damosel_orbit.md](game/levels/damosel_orbit.md) | 23: Damosel Orbit |
| [ship_shack.md](game/levels/ship_shack.md) | 24: Ship Shack, Slim Cognito's |
| [wupash_nebula.md](game/levels/wupash_nebula.md) | 25: Wupash Nebula |
| [jamming_array.md](game/levels/jamming_array.md) | 26: Jamming Array |
| [insomniac_museum.md](game/levels/insomniac_museum.md) | 30: Insomniac Museum |

## research/: other builds and games

| Doc | What it covers |
|---|---|
| [prototype-builds.md](research/prototype-builds.md) | Public prototype builds |
| [prototype-engine-symbols.md](research/prototype-engine-symbols.md) | Recovered prototype engine symbols and subsystem hierarchy |
| [aug6-retail-anchors.md](research/aug6-retail-anchors.md) | Code shared by the August preview and retail |
| [rac1-decomp-findings.md](research/rac1-decomp-findings.md) | Findings from rac1-decomp |
| [shared-with-rac1.md](research/shared-with-rac1.md) | What the two games share, what moved, and how to use rac1-decomp for names |
| [shared-with-rac3.md](research/shared-with-rac3.md) | What RAC2 and RAC3 share, and how to use rac3-decomp for names |
| [rac1-to-rac2.md](research/rac1-to-rac2.md) | What carries over from the first game |

## port/: the native port

| Doc | What it covers |
|---|---|
| [port-handoff.md](port/port-handoff.md) | Functional C, the behaviour gate, bugs traced here, what is open |

## agents/: AI agents

| Doc | What it covers |
|---|---|
| [agent-workflow.md](agents/agent-workflow.md) | Which model takes which function, and how a wave is spread |

## How it works

- `tools/levels.py dump` reads the boot executable and the 27 level programs from the disc.
- `config/boot/functions.tsv` and `config/levels/functions.tsv` list every function once,
  with its places ([docs/build/levels.md](build/levels.md)).
- `src/` lists every function once, grouped by system, as its C or as an `INCLUDE_ASM` marker,
  as rac1-decomp does.
- `tools/build.py all` disassembles each program, links the C in place of its assembly, and
  compares every loaded byte with the retail program ([docs/build/building.md](build/building.md)).

## Tools

| Tool | Purpose |
|---|---|
| `tools/levels.py` | The disc's programs and the catalogue of their functions |
| `tools/build.py` | The build: one `OK` per program, or the first byte that differs |
| `tools/check.py` | Compiles one function with its file's flags and diffs it against retail |
| `tools/todo.py` | Sorts the functions still to match into size tiers |
| `tools/progress.py` | The counts and `progress/report.json` |
| `tools/expand_asm.py` | Adapts splat's assembly to SN ProDG's assembler |
| `tools/elf.py` | The ELF32 reading and writing the build needs |
| `tools/compiler/` | The game's compiler, rebuilt from public source, with its patches |
| `tools/docker/run.sh` | Runs a command in the `rac2-build` image (32-bit Linux, Wine, Python) |
| `tests/check_repository.py` | The pre-commit check: catalogues, sources, no game data (CI runs it) |

## Layout

| Path | What |
| --- | --- |
| `src/core/` | the boot's core code (SDK, libc), one file per original object |
| `src/game/` | the boot's own program |
| `src/levels/shared/`, `src/levels/NN_name/` | level functions in several levels, and in one |
| `nonmatching/` | near misses, never linked |
| `config/` | the function catalogues, per-file compiler flags, naming research |
| `tools/` | disc reader and catalogue, build, progress, the compiler recipes |
| `include/` | shared headers |
| `ports/pal-functional/` | functional C for the PAL release (not matching) |
| `docs/` | building, the level format, the compiler, game research |
