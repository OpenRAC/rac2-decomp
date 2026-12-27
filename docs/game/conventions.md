# How to read the code

What the names, macros and odd spellings in `src/` mean. For how to write new code see
[style.md](../contributing/style.md) and [refactor.md](../contributing/refactor.md). Where files are:
[architecture.md](architecture.md).

## Names

| Form | What it is |
|---|---|
| `moby_set_state` | a function. The first word is the system it belongs to |
| `DeleteMoby`, `UpdateHeroInputAndHistory` | a name that the game itself used, found in a prototype or in a text of the program |
| `g_hero` | a variable that the whole program shares |
| `g_camera_l00`, `hero_update_state_machine_l04` | the copy of a level. A level program has its own data and its own copy of some functions, so one thing can have several addresses. `_l00` is the copy that level 0 and most others use |
| `..._pal`, `..._us2` | the PAL and the USA v2.00 version of a function that is not the same there |
| `..._any` | each program has its own copy, and the code of the file calls the one that is in its program |
| `func_0028B6C8`, `D_001B188C` | the address, for what has no name yet |
| `unk_1C` | a field at offset 0x1C that nobody understands yet |

A readable name is a macro for the address name (`#define g_hero D_00189E20`). The table is `config/names.tsv` and the
headers in `include/names/` are made from it. `python3 tools/names.py NAME` shows the address of a name, and where the name
comes from. A name can be wrong: the code is right.

## Numbers

| Form | What it is |
|---|---|
| `DEG(90)` | an angle in degrees, turned into radians |
| `PER_SEC(6)` | a speed in units per second, turned into the way of one frame (1/60 second) |
| `PER_SEC_SQ(30)` | an acceleration in units per second per second, turned into the change in one frame |
| `DEG_PER_SEC(180)`, `DEG_PER_SEC_SQ(720)` | the same for turning |
| `LEVEL_BARLOW`, `HERO_STATE_...`, `ITEM_...` | the enums in `include/enums/` |
| `GS_VALUE(packet, 3)`, `DMA_CNT(6)` | words of a draw packet: values of registers of the GS and tags of the DMA |

A timer counts frames, so 60 is one second. The PAL game runs at 50 frames per second and has other numbers at these places
([units.h](../../include/units.h), `pal_units.h`, `pal_frames.h`).

## Records

- `Moby` is an object of the game, and `moby->pvars` points at the data that only its kind has. The struct of that data is in
  `include/pvars/` or at the top of the file ([pvars.md](pvars.md)).
- A record that several files use is in `include/structs/` ([data-structures.md](data-structures.md)). The type of one
  variable is in `include/globals/`.
- `Vec4` is four floats that are moved at once. `*(VecQuad *)a = *(VecQuad *)b` copies the 16 bytes with one load and one
  store.
- `*(float *)((char *)object + 0x54)` reads a field by its offset. Nobody has named it yet, or the compiler gives other code
  for the field. These get fewer over time.

## Where a variable is

The compiler can reach a variable in three ways, and the bytes show which one the original file used. So the declaration of
the same variable can differ between files:

| After the name | How it is reached |
|---|---|
| nothing | the usual way for its size |
| `NOT_SDA` | its full address, in two instructions |
| `MACRO_ADDR` | one instruction of the assembler, `lw $2,name`. The assembler makes it an offset from `$gp`, or the full address in one register |
| `__attribute__((sda))`, `SDATA(symbol)` | an offset from the `$gp` register, for small data |

They say nothing about the variable itself. A port can drop them.

An array of one (`g_ui[0]->screen`) is of the same kind: the variable is not an array, but the compiler then reads it again
after a store.

## Markers

| Marker | What it says |
|---|---|
| `INCLUDE_ASM(folder, function);` | the place of a function that is not in C yet. The build takes it from the game |
| `ASM_FUNC(folder, function);` | a function that was written in assembly by the makers of the game |
| `/* FAKEMATCH: reason */` | C that gives the right bytes, but that nobody would have written. All of them are in `config/fakematch.tsv` |

## The three versions

`src/core`, `src/game` and `src/levels` are USA v1.01. `src/pal` and `src/us2` have only the functions that differ in the PAL
game and in USA v2.00; all others are built from the main files. A comment such as
`the same C, where PER_SEC becomes PER_SEC_PAL` says how the copy differs ([versions.md](../build/versions.md)).

`src/data` has the variables with their start values. Large tables come from your own copy of the game when you build.
