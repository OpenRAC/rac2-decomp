# Jamming Array (level 26)

The jamming array in the orbit of Maktar. The hero destroys the signal transponders, a mission that is in the list of [Maktar Nebula](maktar_nebula.md#missions).

The code is in [`src/levels/26_jamming_array/`](../../../src/levels/26_jamming_array) (15 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| MSR I - Chainsaw Model | 3214 | 14 |
| Megacorp Chickenbot | 2638 | 55 |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2804 | [`looping_effect_update`](../../../src/levels/26_jamming_array/looping_effect_update.c) |  | 10 |
| 3072 | [`orbiting_moby_update`](../../../src/levels/26_jamming_array/orbiting_moby_update.c) | Per-frame update for the moby of class 3072: it moves around a circle centred on a fixed point, turning to face along its path and switching between two animation modes now and then. It is hidden while the level is not active. | 7 |
| 3214 | [`creature_update`](../../../src/levels/26_jamming_array/creature_update.c) | **MSR I - Chainsaw Model**. Per-frame update for the moby of class 3214: a creature that picks between idle, walking and attack animations, and blows up in a burst of effects when it dies. | 14 |
| 3217 | [`quad_flicker_update`](../../../src/levels/26_jamming_array/quad_flicker_update.c) | Per-frame update for the moby of class 3217: it advances two pairs of cycling values that drive the flicker of the double-layer quad mesh, then asks for that mesh to be drawn. | 1 |
| 4712 | [`UpdateJammingArraySubtitleTriggers`](../../../src/levels/26_jamming_array/update_jamming_array_subtitle_triggers.c) | Per-frame update for the moby of class 4712: it plays a hint voice line (with subtitle) when the conditions are met and the line has not already been played in this level. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 280 | [`follow_player_update`](../../../src/levels/shared/hero/follow_player_update.c) | Updates the moby of class 280: waits for the player to use it, follows the player while active, and bounces to rest when released. | 6 |
| 501, 511 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Nanotech Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 10 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 1 |
| 2489 | [`spark_lane_update`](../../../src/levels/shared/gameplay/objects/mask_is_single_bit_set_and_valid.c) | Per-frame update for moby class 2489: sets up four flickering lanes, reacts to the player being near, throws sparks and pulses its colour. | 11 |
| 2638 | [`chickenbot_state_machine_update`](../../../src/levels/shared/gameplay/objects/chickenbot_state_machine_update.c) | **Megacorp Chickenbot**. Per-frame update of a creature with a state machine. | 55 |
| 2681 | [`moby_state_update`](../../../src/levels/shared/moby/moby_state_update.c) | This is the update of the moby of class 2681. | 6 |
| 3062 | [`portal_update`](../../../src/levels/shared/moby/moby_place_by_state.c) | Update for a portal moby. On the first frame it sets up its look and level link; later it sends the hero to the linked level when they step into it. | 1 |
| 3305 | [`color_fade_update_l00`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 1 |
| 3412 | [`moby_handler_empty`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Does nothing. | 1 |
| 3740 | [`spinning_parts_group_update`](../../../src/levels/shared/moby/groups/spinning_parts_group_update.c) | Sets up a linked group of parts once, then turns them a little every frame and advances a shared 0 to 1 timer. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`cam_update_hero_zone.c`](../../../src/levels/26_jamming_array/cam_update_hero_zone.c) | Controls the camera while the hero is in this area: it eases the camera distance, height and tilt depending on how far the hero has moved and on what the hero is doing |
| [`creature_tick_timers.c`](../../../src/levels/26_jamming_array/creature_tick_timers.c) | Counts down two timers, eases a turning angle towards its goal and keeps the age counter going up |
| [`draw_double_layer_quad_mesh.c`](../../../src/levels/26_jamming_array/draw_double_layer_quad_mesh.c) | Builds a four-vertex draw packet with fixed GS state words and submits each of the 64 faces of the vertex/face tables twice, with UVs scrolled and colours blended from the object's private phase values (+0x0/+0x4 for the blend, +0x8/+0xC for the scroll) |
| [`hero_select_aim_target.c`](../../../src/levels/26_jamming_array/hero_select_aim_target.c) | Also temporarily switches off sheep that block the view while it checks what can be seen |
| [`hero_update_lock_on_tether.c`](../../../src/levels/26_jamming_array/hero_update_lock_on_tether.c) | Per-frame update for the lock-on tether: picks up to two targets in front of the player, hangs a wobbling chain of points from the hand to them (or to where the line hits something), and spawns the glow spots and sparks along it |
| [`hero_update_part_objects.c`](../../../src/levels/26_jamming_array/hero_update_part_objects.c) | Walks the hero's part objects (sets flag 0x800 on id 0xE29, calls UpdateEquipmentPieces for id 0xD54, passes id 4000 objects with private data to math_store_angle_update_result) and, while g_current_map_index is 26, the hero mode is 0 and its timer below 260, emits eight particles from part 3's transform with ranged colour, kind, duration and size; Samples the record's plane at its own position and returns the resident height; Scales the three vertices of the record's triangle, ordering the middle pair by the caller's flag; and 2 more functions |
| [`menu_fill_entry_table.c`](../../../src/levels/26_jamming_array/menu_fill_entry_table.c) | Fills the menu entry table from the list of unlocked items, then finds which one is currently selected and stores its position in the object |
| [`part_submit_group_trail_effects.c`](../../../src/levels/26_jamming_array/part_submit_group_trail_effects.c) | For every entity of the object's group, hands six slots of its private state (+0x80 and +0x100, the words at +0x190 and +0x194 and the float at +0x198) to the resident effect scheduler, together with the level's float template g_trail_ribbon_template and the two words g_trail_effect_word_a and g_trail_effect_word_b; Sets up a flying creature on its first frame |
| [`trail_advance_samples.c`](../../../src/levels/26_jamming_array/trail_advance_samples.c) | Every 8th tick of the frame word g_level_frame_count_l26 the object's ring of eight samples advances; the object's rotation angles are refreshed from its matrix, the matrix of the current slot is rebuilt from them and the object's position vector is copied into the slot's 16-byte record |
| [`update_jamming_array_quad_vertices.c`](../../../src/levels/26_jamming_array/update_jamming_array_quad_vertices.c) | Places the four corner points of a quad on the hero's part so the quad follows it, and removes the quad after a fixed time |
