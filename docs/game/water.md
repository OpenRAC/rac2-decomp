# Water

How the water that moves and freezes works. The records are in
[`include/structs/water_pool.h`](../../include/structs/water_pool.h).

Tags: everything here is what the matched C does, unless it says (assumed). Nothing was watched in the running game.

## The records

| Record | What it is |
|---|---|
| `PoolTile` | A square of water, 16 units wide, with 16 by 16 heights. The same tile as in RAC1 |
| `WaterControl` | The first part of the private data of every water object: how high it stands, its tiles, whether it is frozen |
| `WaterBody` | All the water of a level. The update function of the water object fills it in each frame |
| `WaterModel` | Where the two collision models of a water class are: `offsets[0]` is the water, `offsets[1]` the ice |

## Which objects are water

| Level | Classes | Update |
|---|---:|---|
| 04 Barlow | 2400 | `grouped_object_update_by_state` |
| 06 Notak | 4018, 4046, 4047, 4054, 4068 | `effect_group_update` |
| 08 Tabora | 2312 | `water_update` |
| 18 Damosel | 3929 | `effect_ring_update` |
| 20 Yeedil | 4685 | `water_patch_update` |

Their class has the type `MOBY_TYPE_WATER`. That is how the rest of the game knows that something is water.

## One frame

The update function fills in a `WaterBody` and then goes by the state of the object:

| State | What it does |
|---:|---|
| 0 | `water_init_object`: copies the models, places the tiles, finds the neighbours of each tile, makes the first ripples. Then it goes on as in state 1 |
| 1 | `water_update_controller`: moves the water up and down between `low_z` and `high_z`, makes a ripple now and then, and counts the shots of the Thermanator |
| 2 | `water_advance_controller_state`: waits 60 frames while the water freezes or thaws, then back to state 1 |

After that `water_update_ripple_patches` runs in every state. It turns off the tiles that are too far away
(`PoolTile.blocks` is 0), takes a step of the waves, and asks for the water to be drawn.

## Freezing

1. Each shot of the Thermanator adds to `Moby.command` of the water.
2. When that reaches `shots_to_freeze` (25), `is_frozen` turns over and `freeze_timer` starts at 60. The same shots thaw
   the ice again.
3. `water_select_table_slot` gives the object the other collision model, so the hero can walk on it.
4. `PoolTile.change_part` goes from 0 to 1 while it changes, for the picture. The waves of ice are damped much more (0.35 and not 0.00625).

While the water is frozen it does not move up and down.

## Ripples

`RippleDisturb` pushes the heights of the tiles at a place. The hero, shots and turrets call it. `PoolTile.height` holds
three steps: this one, the last one, and one between the two for the picture. `water_update_active_patches` works out a
new step, and `water_advance_ripple_step` blends the frames between.
