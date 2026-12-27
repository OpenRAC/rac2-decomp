# Code style

Short rules for C in `src/` and `include/`, carried from rac1-decomp's
`docs/contributing/style.md`. If a rule would change the compiled bytes, the bytes win. Leave a
short comment that says why.

## Names

| What | Style | Example |
|---|---|---|
| Function | `snake_case`, system first | `hero_set_move_state`, `yeti_update` |
| Copy of a function in one level | system, then level | `hero_update_state_machine_l04` |
| Global | `g_` + `snake_case` | `g_active_yeti_count` |
| File-local data | `s_` + `snake_case` | `s_fade_timer` |
| Local variable, parameter | `snake_case` | `path_point`, `moby` |
| Type | `PascalCase` | `HeroMotion` |
| Moby private data | class name + `Vars` | `YetiVars` |
| Enum value, macro | `UPPER_CASE`, with a shared prefix | `MOBY_CLASS_YETI` |
| Unknown field | offset | `unk_24` |
| Unknown function, data | address | `func_002A77E0`, `D_001A8CFC` |

- Readable names are macros over address names. Add them to `config/names_local.tsv`, not to
  `include/names.h` ([names.md](names.md)).
- Never respell recovered names (tier `recovered` in `config/names.tsv`) or library names
  (`memcpy`, `sceSifSendCmd`).
- A name says what the thing is. No numbers from the disc: not `moby_4966_update`.

## Numbers

The authors wrote round numbers: units or degrees per second. The compiler turned them into the long decimals that a
decompiler shows. Write what they wrote, and compare the object: a factor that is one bit off shows at once.

| Number | Write | Header |
|---|---|---|
| Speed for one frame, `0.11666667f` | `PER_SEC(7)` | `include/units.h` |
| Angle, `1.5707964f` | `DEG(90)`, or `PI / 2` where the last bit needs it | `include/units.h` |
| Turning speed for one frame | `PER_SEC(DEG(360))` or `DEG_PER_SEC(4)`: they differ in the last bit | `include/units.h` |
| Acceleration for one frame | `PER_SEC_SQ(20)`, `DEG_PER_SEC_SQ(300)` | `include/units.h` |
| The same in the PAL game (50 Hz) | `PAL_SPEED(PER_SEC(7))`, `PAL_ACCEL(PER_SEC_SQ(20))` | `include/pal_units.h` |
| Frame count in the PAL game | `PAL_FRAMES(30)` | `include/pal_frames.h` |
| Buttons | `g_pad_state.pressed & PAD_TRIANGLE`, `PadPressedWithin(PAD_CROSS, 7, NULL)` | `include/structs/pad.h` |
| Level | `LEVEL_BOLDAN` | `include/enums/level.h` |
| State and animation of the hero | `HERO_STATE_JUMP`, `HERO_ANIM_RUN` | `include/enums/hero_state.h`, `hero_anim.h` |
| Item | `ITEM_WRENCH` | `include/enums/item_id.h` |
| State of a moby that is gone | `MOBY_DELETED`, `MOBY_FREE` | `include/structs/moby.h` |

A decimal that fits none of these stays a decimal, with as few digits as give the same float.

Some addresses in the names list are a part of a larger record: `g_pad_state_pressed` is `g_pad_state.pressed`. Use the
field of the record in code. The linked game is the same.

## Moby classes

`include/moby_classes.h` names the class ids: write `MOBY_CLASS_MINITURRET`, not `0x1366`. The names are
labels of `docs/game/moby-dispatch.tsv`, RAC1's names (the ids up to about 1500 are the same in both games) or come
from the function that runs the class. A class with no name keeps its number with `/* moby class 4710 */`.

## Comments

Every function gets one or two short sentences in simple English: what it does, and why the C
has this shape if that is not clear.

```c
/* Spawns a Yeti at the next free spawn point. */
```

Do: use names ("Spawns a Yeti"); say what a number means when it has no name yet
(`/* 0x1C: frames left */`).

Do not: use IDs when a name is known (`/* class 0x10D0 */`); use `func_`, `D_` or `+0x` when a
name or field exists; leave worker notes ("matches now", "regalloc"); repeat what the code says.

Keep matching notes and provenance notes (carried code, licence credit) unchanged.

## Markers

| Marker | Meaning |
|---|---|
| `/* FAKEMATCH: <reason> */` | The code matches, but it is not what the authors wrote. Tracked in `config/fakematch.tsv`. |
| `/* KEPT: <reason> */` | A clearer form changes the bytes, so the odd one stays. Allowed only for forms AGENTS.md permits. |
| `INCLUDE_ASM` | Not matched in C yet. |
| `ASM_FUNC` | Original assembly. It stays assembly. |

## Clean-up

[refactor.md](refactor.md) has the rules for making matched code easier to read.

## Natural code

A match that needs an odd shape is often a sign that something else is wrong. Try these first:

| Odd shape | Usual cause |
|---|---|
| `goto *table[i]` with a kept list of labels | A `switch`. Read the table in the game's data for the order of the cases. |
| A `switch` that gives no table | Two groups of cases with the same body. Write the body twice; the compiler merges it. |
| A `switch` table that is not next to the file's other tables | The function had a source file of its own. |
| `volatile` on normal data | A plain `*(int *)p` load: stores to the stack before it stay before it. A member load can move. |
| `*(int *)&s->field = 0` | `s->field = 0`. |
| `one = 1.0f`, `zero = 0` | The number itself. |
| `goto end` in a `switch` | `break`, with the shared code after the `switch`. |

Then compare the object. If only the odd shape matches, mark it.

## Format

4 spaces, K&R braces, 120 columns. No tabs and no trailing spaces in new code.
