# Bugs of the original game

Mistakes that Insomniac's own code has. The decompilation keeps them, since the code must match, and a port that wants to
play the same has to keep them too. This page is a selection, sorted by what they do. All of them have a `BUG` comment
beside the code:

```sh
grep -rnw "BUG" src
```

(assumed) means that it looks like a mistake, but what was meant is a guess. All of this was read in the code; nothing was
tried in a running game. (rac1) means that Ratchet & Clank 1 has the same mistake.

## Particles

| What happens | Where |
|---|---|
| Pairs of sparks: the position is saved, but the sparks and the next pair use the moved one, so they wander off | `part_spawn_spark_pairs`, `part_spawn_hit_sparks_l00`, `part_spawn_spark_pairs_l00` |
| The direction that the caller gives has no effect | `part_emit_spark_burst_l22`, `part_emit_spark_burst_alt`, `part_emit_spray_burst` |
| The speed of the blue lights is cleared after it was worked out, so they only fall (assumed) | `part_spawn_sparks`, `part_spawn_spark_spray_l00` |
| Every spark between two mobys starts at the moby, not on the line (assumed) | `part_spawn_sparks_between_mobys` |
| Drops of a splash start on a diagonal line: x is used where y should be (rac1) | `part_emit_hero_splash` |
| A puff of smoke should change its colour with its age, but it does so by a thousandth of one unit (rac1) | `part_update_smoke` |
| Glowing particles that start dim are gone after their first frame (rac1) | `part_update_glow_pulse` |
| An explosion should have a flash, but the code for it never runs | `part_spawn_shockwave_burst` |
| The turn of a puff is an angle in radians where 1 is a whole turn | `part_spawn_scaled_smoke` |
| An effect that fades out jumps to 3/5 of its alpha first | `part_update_target_following` |
| Both ends of a line jump to the other side of the moby in each frame | `part_update_tethered` |
| The second puff sets the timer of the first one, so it starts at half its alpha | `part_spawn_below_object` |
| Uses a velocity, a length or a push that is not set yet | `part_spawn_falling_puff`, `part_spawn_pool_particle`, `part_update_splitting_spark` |
| A thruster sprays by the whole speed of the ship, not by the speed forwards | `part_spray_thruster` |

## Memory

| What happens | Where |
|---|---|
| When all six animation slots are used, it takes the memory behind the last one (rac1) | `allocate_moby_animation_slot` |
| When no particle is free, it writes through 0 | `part_spawn_below_object`, `part_spawn_spark_and_smoke_burst` (assumed) |
| When no sound slot is free, it writes behind the list | `snd_play_stream_by_id` |
| A slot stays in use when no moby could be made for it | `part_spawn_limited_blast` |
| A widget never frees one of its five arrays, and without a pool it writes through a pointer that is not set | `widget_destroy`, `widget_init` |

## Mobys, weapons and bolts

| What happens | Where |
|---|---|
| The single bolts of a drop are not taken off what remains, so the player gets them twice: at once and as pickups | `part_spawn_bolt_pickups` |
| The engine sound of the Visibomb: brackets are missing, so the lowest speed is divided before it is taken off (rac1) | `visibomb_missile_update` |
| A death counts twice for the mission area where it happened, so the nanotech crates that help the player come after half as many deaths as the level asks for. An area without a mission would write behind the table (assumed) | `hero_record_death` |
| A turret sinks by a part of how high the ground is in the level, not of how high it is above the ground | `three_part_turret_update` |
| Any place on the far side of the owner counts as near | `UpdateOwnerOrbitingParticle` |
| A beam jumps in every frame: values below 1 go up by 1, where 0 was probably meant | `UpdateInterpolatedParticleEmitter` |
| A new fragment never gets the gravity that was asked for (assumed) | `part_spawn_flying_fragment` |

## Camera, controller and time

| What happens | Where |
|---|---|
| The camera on a path adds the length of one piece again and again, where it should add the pieces one after another (rac1) | `cam_path_init` |
| There is one count for both controllers, so each would hide the other's news; the game uses only one (rac1) | `scePad2CheckDma` |
| At 50 Hz a clock should count 60 in a second, but it counts 62.5 | `counter_count_calls_bump` |
