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
| `GAME_MODE_MENU` (3) | `menu_update_pause` | `level_draw_pause` |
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

A moby that is gone is also counted in `g_moby_kill_counts`, four bits for each uid of each level. That table goes to the
[memory card](memory_card.md), so a crate stays broken a while also after the hero has left the level.

## Bolts, experience and items

[`SetDeathBits`](../../src/game/moby/moby_mark_table_entry_flagged.c) pays for a broken or beaten moby. `Moby.bolts` is its
bolts and `Moby.full_bolts` its experience, and both get less each time:

| Kills of this moby before | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 or more |
|---|---|---|---|---|---|---|---|---|
| Per cent (`g_bolt_percent_by_kills`, `g_experience_percent_by_kills`) | 100 | 50 | 40 | 30 | 25 | 20 | 15 | 10 |

- The kills are in `g_moby_kill_counts` ([`kill_counts.h`](../../include/kill_counts.h)). When bit 3 of the count is set, a
  second pair of tables is used: all bolts, and 100, 30, then 10 per cent of the experience.
- In an arena the reward comes from the challenge, not from the moby.
- What the player did not get goes into `missed_bolts` and `missed_experience` of
  [`PlayerStats`](../../include/globals/player_stats.h). Each kill pays one fiftieth of both.
- The experience counts twice: for Ratchet, whose nanotech grows with it, and for the weapon that made the kill
  (`g_weapon_experience`). Up to two bosses at a time note the damage of each weapon and share the experience between them
  (`g_boss_damage_by_item`).
- A weapon with enough experience (`WeaponRow.xp_next`, times 32) turns into its next form
  ([`update_hero_held_object`](../../src/levels/shared/hero/update_hero_held_object.c)). A row of `g_weapon_table` is one form,
  and `g_item_slot_to_record` says which one an item has now.

**Help after many deaths.** [`hero_record_death`](../../src/levels/shared/hero/hero_update_items_frame.c) counts the deaths in
each mission area (`g_deaths_in_mission`). Some nanotech crates only appear after the hero died a number of times there
([`swingshot_hook_update.c`](../../src/game/gameplay/swingshot_hook_update.c)).

**Items.** [`give_item`](../../src/game/gameplay/help_unlock_entry.c) sets `g_item_owned_flags`
([`ItemId`](../../include/enums/item_id.h)), fills the first ammo and puts the item in the quick select. The vendor sells what
is in `g_vendor_item_list`; `g_vendor_items_by_level` says from which level on an item is there.

**Platinum bolts.** Four for each level in `g_platinum_bolts`, 40 in all. `count_free_platinum_bolts` is what is found without
what is spent.

**Missions.** Each level has 16, with a byte for each in `g_saved_mission_flags` ([`missions.h`](../../include/missions.h)).
`Moby.mission` says which one a moby belongs to.

## Challenge mode

[`level_restart_keep_progress`](../../src/game/gameplay/level_restart_keep_progress.c) starts the game again after the last
boss. The bolts, weapons and their forms, mods, armor, platinum bolts, skill points and cheats stay. The gadgets, crystals and
moonstones are gone. `challenge_mode_count` goes up, and `is_challenge_mode` reads it.

Only here the kills raise the `multiplier` of the bolts, up to 20
([`moby_count_kill_or_event`](../../src/game/moby/moby_count_kill_or_event.c)). From `n` to `n + 1` it takes `n / 2` kills,
rounded up. A hit puts it back to 1 ([`hero_apply_contact_push`](../../src/levels/03_endako/hero_apply_contact_push.c)).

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

## Skill points

The player gets a skill point for something that the game only hints at. `g_skill_points` holds a byte for each one, in
the order of the page Special, Skill Points ([`SkillPoint`](../../include/enums/skill_point.h)). The code that gives one
sets the byte, plays a sound and shows text 0x1233. `count_skill_points` counts them. The save file keeps them, and a new
game after the end keeps them too ([`level_restart_keep_progress`](../../src/game/gameplay/level_restart_keep_progress.c)).

The skill points open the cheats of the page Special, Cheats: see [cheats.md](cheats.md).

Some files read a byte through a name of its own, such as `g_skill_point_vandalize`: it is the same array.

| Id | Name | Hint in the game | Given in |
|---|---|---|---|
| 0 | That's impossible! | Win the impossible challenge | [`arena_start_challenge_result_scene`](../../src/levels/11_joba/arena_start_challenge_result_scene.c) |
| 1 | Wrench Ninja: Blade to Blade | Defeat Chainblade with only the wrench | [`chainblade_update`](../../src/levels/02_maktar_nebula/chainblade_update.c) |
| 2 | Speed demon | Beat 2:10 in Hoverbike Race | [`race_update_player_progress`](../../src/levels/shared/vehicles/race_update_player_progress.c) |
| 3 | How fast was that? | Beat 2:27 in Hoverbike Race | [`race_update_player_progress`](../../src/levels/shared/vehicles/race_update_player_progress.c) |
| 4 | No shocking developments | Ride the grind rail without a scratch | [`trigger_hint_update`](../../src/levels/13_boldan/trigger_hint_update.c) |
| 5 | Heal your chi | Find all Crystals | [`orb_update`](../../src/levels/08_tabora/orb_update.c) |
| 6 | Be a Moon Child | Mine all moonstones | [`moby_update_timers_attachment`](../../src/levels/19_grelbin/moby_update_timers_attachment.c) |
| 7 | Midtown Insanity | Go grinding and don't get hurt | [`part_create_orbiting_effect`](../../src/levels/18_damosel/part_create_orbiting_effect.c) |
| 8 | Dukes Up | Defeat Mech with Melee Only | [`space_ship_update`](../../src/levels/shared/vehicles/space_ship_update.c) |
| 9 | Nothing to see here | Destroy all Megacorp rockets along the tour | [`flying_boss_update`](../../src/levels/12_todano/flying_boss_update.c) |
| 10 | You're my Hero | Save all the tourists | [`space_tourist_update`](../../src/levels/12_todano/space_tourist_update.c) |
| 11 | Moving Violation | Shoot down 14 ships | [`one_shot_trigger_update`](../../src/levels/shared/weapons/shots/one_shot_trigger_update.c) |
| 12 | Old Skool | Defeat all the enemies with RC1 weapons | [`track_find_farthest_entry`](../../src/levels/09_dobbo/track_find_farthest_entry.c) |
| 13 | Prehistoric Rampage | Shoot 4 Pterodactyls | [`level_get_water_height`](../../src/levels/01_oozla/level_get_water_height.c) |
| 14 | Vandalize | Bust up the Maktar Resort | [`enemy_count_trigger_update`](../../src/levels/shared/enemies/enemy_count_trigger_update.c) |
| 15 | Smash and Grab | Smash up the Megacorp store | [`oozla_intro_sequence_trigger`](../../src/levels/01_oozla/oozla_intro_sequence_trigger.c) |
| 16 | You can break a Snow Dan | Destroy the Snow Dan | [`siberius_trigger_update`](../../src/levels/07_siberius/siberius_trigger_update.c) |
| 17 | Planet Buster | Destroy the big floating globe | [`destructible_machine_update`](../../src/levels/06_notak/destructible_machine_update.c) |
| 18 | Wrench Ninja II: Massacre | Take out all the enemies with only the wrench | [`level_update_progress_flags`](../../src/levels/11_joba/level_update_progress_flags.c) |
| 19 | 2B or not 2B hit | Defeat B2 Brawler without a scratch | [`brawler_legs_update`](../../src/levels/02_maktar_nebula/brawler_legs_update.c) |
| 20 | Bye bye birdies | Take out 12 birds | [`level_update_progress_flags`](../../src/levels/11_joba/level_update_progress_flags.c) |
| 21 | Destroy all breakables | Smash up the Circular City | [`enemy_count_trigger_update`](../../src/levels/shared/enemies/enemy_count_trigger_update.c) |
| 22 | Try to Sleep | Turn 16 squirrels into sheep | [`morphoray_update`](../../src/levels/shared/gameplay/objects/morphoray_update.c), [`sheepinator_update`](../../src/levels/shared/gameplay/objects/sheepinator_update.c) |
| 23 | Nano to the max! | Max out Ratchet's nanotech! | [`hero_update_stat_trackers`](../../src/levels/shared/hero/hero_update_stat_trackers.c) |
| 24 | Robo Rampage | Turn Lunar City into a parking lot | [`moby_wait_no_active_trigger_event`](../../src/levels/22_dobbo_orbit/moby_wait_no_active_trigger_event.c) |
| 25 | Clank needs a new pair of shoes | Win 300 bolts from a slot machine | [`brawler_switch_off_actor`](../../src/levels/02_maktar_nebula/brawler_switch_off_actor.c) |
| 26 | Weapon Envy | Got all weapons. Got all upgrades | [`update_hero_held_object`](../../src/levels/shared/hero/update_hero_held_object.c) |
| 27 | Safety Deposit | Save all the tourists in the bank | [`update_damosel_group_trigger_controller`](../../src/levels/18_damosel/update_damosel_group_trigger_controller.c), [`update_group_encounter_controller`](../../src/levels/shared/moby/groups/update_group_encounter_controller.c) |
| 28 | Operate Heavy Machinery | Smash 10 robots using the crane | [`laser_bot_init_check_hit`](../../src/levels/03_endako/laser_bot_init_check_hit.c), [`sweeper_bot_update_core`](../../src/levels/03_endako/sweeper_bot_update_core.c), [`update_endako_respawning_enemy`](../../src/levels/03_endako/update_endako_respawning_enemy.c) |
| 29 | Nice Ride | Upgrade all parts of Ratchet's Ship | [`hero_update_stat_trackers`](../../src/levels/shared/hero/hero_update_stat_trackers.c) |
