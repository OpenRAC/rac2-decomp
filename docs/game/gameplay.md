# The game itself

What the program does in a frame, and the things around it: modes, checkpoints, hits. Other pages: [hero.md](hero.md),
[mobys.md](mobys.md), [weapons.md](weapons.md), [ui.md](ui.md), [camera.md](camera.md).

## Game modes

One number says what the game does now: `g_current_game_mode` (`enum GameMode`,
[`enums/game_mode.h`](../../include/enums/game_mode.h)). A level reads the same word as `g_current_game_mode_lNN`. The main loop of
a level, [`RunLevelLoop`](../../src/levels/shared/gameplay/level/run_level_loop.c), looks at it once a frame and calls an
update and a draw function:

| Mode | Update | Draw |
|---|---|---|
| `GAME_MODE_DEBUG_MENU` (-1) | as `GAME_MODE_PLAY` in this build | |
| `GAME_MODE_PLAY` (0) | `update_play_frame` | `draw_play_frame` |
| `GAME_MODE_MOVIE` (1) | `mpeg_play_movie` | |
| `GAME_MODE_CUTSCENE` (2) | `cutscene_update_frame` | `gfx_render_frame_all_layers`, `DrawLetterboxBars` |
| `GAME_MODE_MENU` (3) | `menu_update_pause` | `gfx_call_engine_routine_zero` |
| `GAME_MODE_MESSAGE` (4) | `UpdateModalState` | `gfx_render_frame_extra_layers` |
| `GAME_MODE_VENDOR` (5) | `UpdatePurchaseMenuAndPreview` | `shop_draw_purchase_menu_scene` |
| `GAME_MODE_SPACE` (6) | `UpdatePlaybackScene` | `transition_draw_background` |
| `GAME_MODE_PUZZLE` (7) | `update_puzzle_frame`: only the moby of the puzzle and the particles | `draw_puzzle_frame` |
| `GAME_MODE_WEAPON_UPGRADE` (8) | `update_weapon_upgrade_frame`: only the new weapon and what it shoots at | `draw_weapon_upgrade_frame` |
| `GAME_MODE_CREDITS` (9) | `update_credits_frame` | `draw_credits_frame` |

The first seven numbers are RAC1's. The last three are new: the Infiltrator and Electrolyzer games, the show of an
upgraded weapon, and the credits after the last boss, which the extras menu starts too.

### How the mode changes

Nobody writes the mode. The code asks for one, and the loop changes it at the end of the frame:

- [`game_mode_begin(mode, comes_back, a, b, done)`](../../src/game/save/game_mode_begin.c) puts the new mode in
  `g_requested_game_mode`. With `GAME_MODE_COMES_BACK` the mode of now goes on a stack of eight. It answers 0 when it
  worked. It refuses when another change waits, when the mode is blocked, and when the hero is dead.
- [`game_mode_end(a, b)`](../../src/game/save/game_mode_end.c) asks for the mode on top of that stack.
- [`game_mode_apply_request`](../../src/game/gameplay/game_mode_get_last.c) leaves the old mode and enters the new
  one, with a function for each. `a` and `b` go to the function that enters it: which menu page, which movie, which moby.
  A cutscene waits until the screen is black.

## A frame of play

[`update_play_frame`](../../src/levels/shared/gameplay/level/update_play_frame.c):

1. Triangle opens the quick select, Start the menu, Select or R3 the map or a question. The frame stops there. This does
   not work in the first eight frames of a mode, on a ride, while the Visibomb flies, or while the hero must stand still.
2. A waiting flight to another planet (`g_pickup_request_pending`) starts.
3. The mobys (`moby_update_visible_objects`), and the sounds that belong to places.
4. The hero (`hero_update_frame_2_l00`, then [`level_update_frame`](../../src/levels/shared/gameplay/level/level_update_frame.c)).
5. Particles, the camera, sounds, lights, shadows, the timers of the HUD, the helper functions of the level, subtitles.

`draw_play_frame` then draws it, see [render.md](render.md).

## Checkpoints

A level keeps two copies of a [`CheckpointState`](../../include/structs/checkpoint.h): `g_level_lNN_state` is how it is now,
`g_level_lNN_checkpoint` how it was at the last checkpoint. RAC1 has the same two, with nearly the same fields.

- A trigger moby ([`checkpoint_trigger_update`](../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c), the
  "Spawn Point" of the level pages) calls
  [`level_capture_checkpoint_state`](../../src/game/gameplay/level_capture_checkpoint_state.c). It copies the state and
  adds the place and the light of the hero, their vehicle, the echo, the fog, the music and the map.
- [`RestoreSavedHeroState`](../../src/levels/shared/hero/movement/restore_saved_hero_state.c) puts it all back after the
  hero died.
- `mobys.gone[Moby.uid]` says which mobys are gone for good: 0 no, 1 yes, otherwise yes and it belongs to mission `n - 2`.
  A moby that is broken or collected writes its byte in both copies, and most mobys look at it in their first update.
- `mobys.entries` keeps up to 64 pieces of other mobys that must survive, such as how far a bolt crank is
  (`save_moby_bytes`).

A moby that is gone is also counted in `g_moby_nibble_table`, four bits for each uid of each level. That table goes to the
[memory card](memory_card.md), so a crate stays broken a while also after the hero has left the level.

## Hits

A weapon does not take health by itself. It fills in a hit and queues it for a moby (`QueueMobyImpact`): the
[`Impact`](../../include/structs/impact.h) goes in one of 64 places of `g_impact_queue` and the number of the place in
`Moby.hit_slot`. The moby reads it in its own update (`moby_get_hit`), knows then who sent it, from where and how strong
it was, and decides itself. The hero does the same: `hero_apply_contact_push_l03` and its copies in the levels look at
`g_impact_queue_lNN[hero->hit_slot]`, take the health and choose the hurt animation.

## Parts of a level

The ground of Dobbo, Tabora and Todano has up to three parts ([`LevelChunks`](../../include/structs/level_chunks.h),
`g_level_chunks_lNN`), and only one of them is loaded. Planes from the level file cut the level into these parts. Enemies
and herds that are not in the part of now do nothing.
