# What RAC2 shares with RAC3

Up Your Arsenal grew out of Going Commando's engine. Its decompilation,
[rac3-decomp](https://git.openrac.dev/OpenRAC/rac3-decomp), is a good place to look when something here
has no name, and it is closer to this game than RAC1 is: the moby record did not move at all. It is still
a lead, not a copy. RAC1 is covered in [shared-with-rac1.md](shared-with-rac1.md).

Each fact carries a tag: (measured) was counted or read from both repositories, (assumed) is not
confirmed yet. RAC3 names and addresses are PAL's, at rac3-decomp revision `fa43c1c5f`.

## How much is the same

Both catalogues (`config/levels/functions.tsv`) give each function a fingerprint: a hash of its code
without the addresses. Counted by equal size and fingerprint (measured, December 2026):

| RAC2 functions | Also in RAC3 | Of | Bytes |
|---|---:|---:|---:|
| All | 797 | 7,443 | 80,860 of 5,304,864 (1.5 %) |
| Longer than 100 bytes | 249 | 5,753 | 59,728 of 5,218,992 (1.1 %) |

RAC1 gives 287 and 53 by the same count. Functions that were edited between the games are not in it, and
one changed offset is enough to drop out.

**An equal fingerprint is not proof.** It also hides some load and store offsets, so two functions of the
same shape can meet by chance. Read both bodies.

The largest pairs:

| Bytes | RAC2 | RAC3 |
|---:|---|---|
| 3,240 | `func_002A3110` | `func_003C97F0` (candidate: `compute_moby_joint_matrices`) |
| 2,688 | `func_L00_00316F60` | `anim_moby_joints_to_scratch` (`func_L01_00440AD8`) |
| 1,532 | `ScisAndRender` (`func_00281214`) | `func_003D3420` (candidate: the same name) |
| 1,456 | `shrub_process_render_data` (`func_002E2C38`) | `moby_lights_apply` (`func_003E0B10`) |
| 720 | `fast_decompress` (`func_0029D4D0`) | `wad_decompress` (`func_003A0760`) |

## Names

452 pairs are unique in both games. 350 of them have a name in both, and only 30 have the same one
(measured). Many of the others say the same in other words, such as `fast_arc_tan` and `fast_atan2`.
Some disagree, such as `shrub_process_render_data` and `moby_lights_apply` above: one of the two is
wrong, and it is not checked which. Names in RAC3 can be wrong too: its `fast_subtract_rotations_cf`
(`func_L01_0040E020`) has the same code as `fast_dec_byte_timer`, and its callers use it as a timer.

RAC3's names are leads for these helpers, whose names here still say little (assumed):

| RAC2 | RAC3 calls it |
|---|---|
| `math_fast_float_f` (`func_00282C78`) | `vec4_abs` |
| `vec_fast_helper_e` (`func_00283130`) | `vec4_from_s16` |
| `mat_fast_helper_d` (`func_00283A58`) | `matrix_from_quat_scale_pos` |
| `mat_fast_helper_e` (`func_00283B48`) | `quat_multiply` |
| `vec_fast_helper_f` (`func_00283D80`) | `point_in_front_of_plane` |

## The math library

RAC2's `func_00282948` to `func_00283EF0` are RAC3's `func_0038CAD0` to `func_0038DD20`. 46 of the 90
functions have the same code there, in the same order without an exception (measured). So all three games
have this library, and a function's place in it is good evidence for its name.

Of the other 44, 12 have the same code elsewhere in RAC3, mostly in its level code (`spheres_intersect`,
`fast_fmod`), and 32 have no equal fingerprint. `FastCos` and `FastSin` are two of those, but RAC3 has two
unnamed functions of their size (24 bytes) in their place, just before `fast_asin`: `func_0038D098` and
`func_0038D0B0`. They are probably the same two (assumed).

## The moby

The record is 0x100 bytes, and every field that both `include/structs/moby.h` files name is at the same
offset (measured).

| Field | Offset | RAC3's name, if another |
|---|---|---|
| `position`, `state`, `pclass`, `scale` | 0x10, 0x20, 0x24, 0x2C | |
| `alpha` | 0x23 | `opacity` |
| `draw_dist`, `flags` | 0x32, 0x34 | `mode_flags` for the second |
| `frame`, `next_frame`, `seq`, `next_seq` | 0x40 to 0x43 | `prev_key`, `cur_key`, `prev_seq`, `cur_seq` |
| `anim_speed`, `blend_rate` | 0x48, 0x4C | `anim_step` for the second |
| `cur_frame_data`, `next_frame_data` | 0x58, 0x5C | `prev_keyframe`, `cur_keyframe` |
| `anim_flags`, `update`, `pvars` | 0x60, 0x64, 0x68 | `pvar` |
| `parts_left` | 0x7C | bangle mask |
| `prev_state`, `collision` | 0x94, 0x98 | `coll_record` |
| `hit_slot`, `oclass`, `parent` | 0xA8, 0xAA, 0xB8 | `hit` |
| `rot_rows`, `rot` | 0xC0, 0xF0 | `matrix`, `rotation` |

The same functions work on it (measured, both bodies read):

- `moby_init_instance` is RAC3's `moby_init`: the same fields get the same start values, and a class that
  is not loaded gets its update function from a second table in both. RAC3 adds one line for the byte
  at 0x7E.
- `update_moby_animation_state` is RAC3's `moby_anim_keys`, with an equal fingerprint.
- `moby_queue_hit` is RAC3's `damage_queue_add`, statement for statement. So `Impact`
  (`include/structs/impact.h`) is RAC3's `MobyHit`: 0x40 bytes, 64 of them, the same offsets.

What RAC3 knows about fields that are open here. Confirm each in RAC2's code first (assumed):

| Offset | In RAC3 |
|---|---|
| 0x3C to 0x3E | Tint, red, green and blue. They are bytes 4 to 6 of `light` here, and both constructors set them to 0x40 |
| 0x44 | Time between the two keyframes |
| 0x50, 0x54 | List of animation layers, list of joint layers |
| 0x80 | Bounding sphere in class units |
| 0x9C | Rays test the moby's collision while this is 0 or more |

`moby_remove` in RAC3 writes state 0xFD to a moby below the dynamic part of the table and 0xFE to the
others. That supports what `MOBY_DELETED` and `MOBY_FREE` are said to mean here.

## The hero

The record grew again, so no offset carries over without a check. The state number is at 0x2084 in
RAC1, 0x2294 in RAC2 and 0x25C4 in RAC3 (measured from the structs). RAC3 lists its state numbers in
`include/enums/hero_state.h`. Which of them mean the same here is not checked.

## Particles

By the two headers, the first 0x20 bytes are the same: `type` 0x00, `texture` 0x02, `color` 0x04, `spin`
0x08, `timer` 0x0A, `size` 0x0C and `position` 0x10. The code was not compared for this page.

## What is different

- **The compiler.** RAC3's game code was built with SN's GCC 2.95.3, RAC2's with GNU EE-GCC
  2.9-ee-991111b ([building.md](../build/building.md#the-compilers)). C that matches there may need
  another shape here.
- **The programs.** Every address differs. RAC3's front end is a program of its own (`frontbin`), and
  `boot_elf` holds a second copy of it, so one function can have two addresses.

## How to use RAC3 for a name

1. **Find the counterpart** by fingerprint and size in the two catalogues. For edited functions,
   rac3-decomp's `tools/xgame_index.py query rac2:func_XXXXXXXX` ranks the closest ones. It needs the
   programs from both discs.
2. **Read both.** If only the shape fits, stop.
3. **Take the name, check the offset** in this game's code.
4. **Look at RAC1 too.** When all three games agree, the name is safe.
5. **Say where it came from** in the pull request and in the evidence column of
   `config/names_local.tsv`.
