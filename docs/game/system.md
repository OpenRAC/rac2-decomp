# System

From power on to a frame in a level. The disc itself: [disc.md](disc.md). The memory card: [memory_card.md](memory_card.md).
Which programs there are: [levels.md](../build/levels.md).

## Boot

1. `run_boot_binaries` ([source](../../src/core/startup/run_boot_binaries.c)) is the outermost loop. It calls the
   program in memory, and when that comes back it copies the next one over it (`load_boot_bin_chunks`), empties the caches
   and calls that. The game never leaves this loop.
2. The first program is the boot's own. [`RunBootTitleLoop`](../../src/game/system/run_boot_title_loop.c) starts all parts
   (`InitOnce`), reads its archive, waits until the memory card was looked at, shows the first pictures and then runs the
   title menu in the same [game modes](gameplay.md#game-modes) as a level. When nobody touches the pad for 1,800 frames it
   plays the movies again.
3. At the end it loads what the save needs (the pictures of the wrench, the armour and the ship) and calls
   `RunLevelTransition`.

## From level to level

[`RunLevelTransition`](../../src/game/gameplay/run_level_transition.c) is the flight. It stops the sounds, frees the sound
banks of the old level, sets up the space scene (the ship of the hero, or another ship for the space levels) and then
draws the flight while `ServiceLevelArchiveLoad` reads the new level. It ends when both are done. Then the program comes
back to `run_boot_binaries`, which starts the program of the new level.

## The loop of a level

[`RunLevelLoop`](../../src/levels/shared/gameplay/level/run_level_loop.c) clears the memory of the level, starts its parts
(`level_init_systems`, `LoadLevelArchiveResources`, `level_init_callbacks`), loads the things the hero carries, counts the
visit in the statistics and starts the music. Then, until `g_level_is_over`:

1. It takes the packet of the last frame and starts a new one, see [render.md](render.md#the-packet).
2. It reads the pads, then updates and draws what the [mode](gameplay.md#game-modes) says.
3. The motors of the pad, one step of the memory card, one step of the map.
4. The sign that the game is saving, when a save runs. When it failed, the question about it.
5. It waits for the graphics and for the next picture of the television.
6. When the hero died, the level is set up again from its [checkpoint](gameplay.md#checkpoints), without the disc. Else a
   waiting mode change is done.

### When a frame takes too long

Timer 1 of the EE measures the frame: 9,600 ticks are 1/60 of a second, 11,520 are 1/50 (PAL). `g_slow_frame_state` goes
from 0 to 2 when a frame took longer. In state 2 the game draws 30 pictures (PAL: 25) but updates twice for each of them,
so it does not get slower. After four frames that would have been fast enough it goes back.

`g_frame_time_scale_l00` has how much of the frame the last one took, 1 is all of it.

## Memory

All programs share the addresses below `0x1A7C80` and `$gp`, so the parts there keep their values from one level to the
next: the save, the hero's things, the settings. Everything above belongs to the level program and starts from zero.

`LoadLevelArchiveResources` unpacks the archive of the level behind the program. It has the textures, the ground (tfrags),
the sky, the collision, the classes of mobys, ties and shrubs, and the tables of the level: placed mobys, paths, cuboids,
cameras, sounds.
