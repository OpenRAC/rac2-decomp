# What RAC2 shares with RAC1

Ratchet & Clank and Going Commando were made close together by the same studio, and the second game
grew out of the first one's engine. So [rac1-decomp](https://github.com/OpenRAC/rac1-decomp) is the
best place to look when a function, a field or a number here has no name yet. It is a lead, not a
copy: most of the code was changed, and some of it says something else now.

This page says what is the same, what moved, and how to use one game to read the other. Older notes
are in [rac1-decomp-findings.md](rac1-decomp-findings.md) (compilers, libraries and the names carried
over) and [rac1-to-rac2.md](rac1-to-rac2.md) (the disc and the first build decisions).

Each fact carries a tag: (measured) was counted or read from both repositories, (assumed) is not
confirmed yet.

The same comparison with the third game is in [shared-with-rac3.md](shared-with-rac3.md).

## How much is the same

Both catalogues give each level function a fingerprint: a hash of its code without the addresses.
Equal size and fingerprint means the same code. Counted over RAC2's 7,443 level catalogue rows
against RAC1's 4,178 (measured, December 2026):

| RAC2 functions | Same code in RAC1 | Of | Bytes that are the same |
|---|---:|---:|---:|
| All | 287 | 7,443 | 22,756 of 5,304,864 (0.4 %) |
| Longer than 100 bytes | 53 | 5,753 | 14,948 of 5,218,992 (0.3 %) |

Very little is identical, and a changed field offset is enough to make two fingerprints differ. So
this counts untouched code, not related code: `moby_init_instance` below is plainly RAC1's function
and is not in the count.

Most of the untouched code is low in the engine: vector and matrix math, clipping, text drawing,
shadows, shrubs, the water ripple, texture upload, decompression, DMA and movie playback. The
largest are `ScisAndRender` (1,532 bytes), `shadow_draw_pass` (852) and `fast_decompress` (720).

### The math library

The helpers from `func_00282890` to `func_00284000` are RAC1's `func_001F9850` to `func_001FAB40`:
the same functions in the same order, most of them the same size (measured from the two function
lists). RAC2 adds some, such as `spheres_intersect`'s neighbour `vec_dist_squared`. This is how
`FastSin`, `FastCos`, `FastArcSin`, `FastMemSet`, `FastMemCopy`, `FastMemZero16` and
`FastNormalizeAngle` got their original names here. `DeleteMoby` was found in the same way, next to
`CreateMoby`.

Size alone is not enough: the helper opposite RAC1's `min3_int` is a float clamp here. Check how a
function is used before you take a name over.

## The moby

The record is 0x100 bytes in both games, and the private data of a spawned moby is 128 bytes. The
first 0x40 bytes keep their order. After that RAC2 moved the rotation from 0x40 to the end, so what
followed it sits 0x10 lower.

RAC1's offsets are from its `include/structs/moby.h`. RAC2's are from its own code: `moby_init_instance`
(RAC1: `InitMobyInstance`), `update_moby_animation_state` and `CreateMoby`, which are the same three
functions in both games (measured).

| Field | RAC1 | RAC2 | Moved by |
|---|---|---|---|
| `bsphere`, `pos` | 0x00, 0x10 | same | |
| `state`, `group`, `class_slot`, `alpha` | 0x20 to 0x23 | same | |
| `pclass` | 0x24 | same | |
| `scale` | 0x2C | same | |
| `flags` | 0x34 | same | |
| `occlusion` | 0x36 | same | |
| `light` | 0x38 | same | |
| `rot` | 0x40 | 0xF0 | +0xB0 |
| `frame`, `next_frame`, `seq`, `next_seq` | 0x50 to 0x53 | 0x40 to 0x43 | -0x10 |
| `anim_speed`, `blend_rate` | 0x58, 0x5C | 0x48, 0x4C | -0x10 |
| `cur_frame_data`, `next_frame_data` | 0x68, 0x6C | 0x58, 0x5C | -0x10 |
| `bounds_frame`, `lod_dist`, `metal_dist` | 0x71 to 0x73 | 0x61 to 0x63 | -0x10 |
| `update` | 0x74 | 0x64 | -0x10 |
| `pvars` | 0x78 | 0x68 | -0x10 |
| `loop_sound`, `sound_slot`, `anim_trigger_count`, `shadow_range` | 0x7C to 0x7F | 0x6C to 0x6F | -0x10 |
| `height_min`, `height_max` | 0x84, 0x88 | 0x70, 0x74 | -0x14 |
| `glow_color` | 0x90 | 0x78 | -0x18 |
| `collision` | 0x94 | 0x98 | +4 |
| `grid_bounds` | 0xA0 | 0xA4 | +4 |
| `hit_slot` | 0xA4 | 0xA8 | +4 |
| `oclass` | 0xA6 | 0xAA | +4 |
| `pose_key` | 0xA8 | 0xAC | +4 |
| `index` | 0xAC | gone from the constructor | |
| `shadow_light` | 0xBD | same | |
| `rot_row0` | 0xC0 | same | |

Two more differences:

- A deleted moby's slot can be used again from a certain frame. RAC1 keeps that frame at 0x38, in the
  place of `light`. RAC2 keeps it at 0xA0 (measured, `CreateMoby`).
- A class that is not loaded gets its update function from a second table in RAC2
  (measured, `moby_init_instance`). RAC1 has one table.

RAC2 also has RAC1's `next` (0x28), `mission` (0xB0), `bolts` (0xB4) and `parent` (0xB8) at the same
offsets (measured from their uses). Not checked yet: the fields between 0x7C and 0x98, `update_dist`,
`in_view`, `draw_dist`, `anim_time`, `anim_slots`, `manips`, `bolt_source`, `full_bolts`, and what is at
0xBC. RAC1's names for them are (assumed) until a RAC2 function shows the same use.

The class header looks the same where both constructors read it: `lod_dist` 0x0E, `has_shadow` 0x0F,
`collision` 0x10, `scale` 0x24, `glow_color` 0x40, `flags` 0x44 and `seqs` 0x48 (measured).

The flag bits both constructors set are the same: 0x1, 0x2, 0x4, 0x10, 0x40 and 0x400, which RAC1 calls
`MOBY_HIDDEN`, `MOBY_NO_UPDATE`, `MOBY_NO_BOUNDS`, `MOBY_GLOWS`, `MOBY_NO_ANIM` and `MOBY_HAS_SHADOW`
(measured). The other bits are (assumed).

`include/structs/moby.h` holds this record. A field nobody has confirmed here is `unk_XX` in it.

### Records that did not change

These records have the same layout in both games. The names in RAC2 come from rac1-decomp.

| Record | Used for |
|---|---|
| `Knockback` | How a moby is thrown and comes to rest |
| `MobyRide` | What the hero gets from a moby that he stands on |
| `JointTurn` | A joint that turns on its own, such as a big head |
| `SwingshotNodeVars` | The first 0x38 bytes are RAC1's `SwingTargetVars` |
| `PadState` | The controller |
| `g_cheats` | The cheats: big heads and mirrored levels |

## Particles

A particle is 64 bytes in both games, and the first half is laid out the same: `type` 0x00, `texture`
0x02, `color` 0x04, `spin` 0x08, `timer` 0x0A, `size` 0x0C and `position` 0x10. The second half, from
0x20, is the type's own data (measured in `src/game/particles/`; `include/structs/particle.h`).
The function that frees one has the same code in both games (`part_kill`, RAC1: `KillPart`). What is
at 0x01 and 0x09 is not checked here.

## The hero

`g_hero` is RAC1's `struct Hero` with new fields put in between, so the order is the same and every offset past 0xD0 is
different (measured: the code of both games does the same with the named fields). How far each part moved, RAC2's
offset less RAC1's:

| Part | Moved by |
|---|---|
| matrices, position, rotation | 0 |
| velocity | +0x10 |
| direction of the move, timers | +0x20 |
| walls, edges, the collision capsule | +0x30 |
| feet and ground | +0x40 |
| ledges | +0x90 |
| swimming, Swingshot | +0x140 |
| slide, wrench | +0x170 |
| attacks, animation | +0x190 |
| kind of ground | +0x1B0 |
| ship | +0x240 |
| eases, histories, stick | +0x290 |
| state | +0x210 (0x2084 to 0x2294) |

The states kept their order too, but RAC2 dropped some, and the numbers after them moved down: by 1 from 0x18, by 4 from
0x3B and by 3 from 0x5E (RAC1's numbers). From 0x80 on they are new. The control modes have the same numbers. The kinds of ground
(`include/enums/ground_type.h`) do too. How the hero works here: [hero.md](../game/hero.md).

## Moby classes

27 class ids have a name in both repositories, and most name the same thing: Clank (87), the Bomb
Glove (192), the Swingshot (208), the crates (500, 501, 505, 511) and the Decoy Glove (562).
Going Commando kept those ids for the returning gadgets (measured).

The names differ for a few. Read the code before you carry one over:

| Id | RAC1 | RAC2 |
|---:|---|---|
| 18 | Magneboots | Bolt |
| 19 | Water tile on Hoven | Bolt |
| 188 | Trespasser | Tractor Beam |
| 1134 | Gold Bolt | Platinum Bolt |

RAC2's class names come from community model lists ([moby-dispatch.tsv](../game/moby-dispatch.tsv)),
so either side can be the wrong one.

## What is different

- **The compiler.** RAC1's game code was built with SN's GCC 2.95.3, RAC2's with GNU EE-GCC
  2.9-ee-991111b ([building.md](../build/building.md#the-compilers)). C that matches there may need
  another shape here.
- **Small data.** RAC1's game code uses `-G2`. Here it is `-G0` or `-G8` per file.
- **The programs.** Every address differs, `$gp` too.

## How to use RAC1 for a name

1. **Find the counterpart.** Search rac1-decomp for a function with the same calls and constants, or
   for the readable name if it was carried over.
2. **Read both.** The control flow should line up. If only the name fits, stop.
3. **Take the name, check the offset.** A field's name can come from RAC1. Its offset, type and size
   come from the code here.
4. **Check numbers one by one.** States, flags, item ids and class ids can be renumbered.
5. **Say where it came from** in the pull request. Code you adapt keeps a provenance comment with the
   file and the revision, as `src/game/moby/moby_init_instance.c` does.
6. **Do not run rac1-decomp's `tools/tidy/` scripts here as they are.** Several have RAC1's offsets
   built in and would write a wrong field name without an error.

The clean-up rules are in [refactor.md](../contributing/refactor.md).
