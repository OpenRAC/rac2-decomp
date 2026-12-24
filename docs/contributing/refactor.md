# Refactor and rework

How to make matched C easier to read without changing a byte of the build. Carried from
rac1-decomp's page of the same name and fitted to this repository. Read [style.md](style.md) and
the Rules in [AGENTS.md](../../AGENTS.md) first; where they are stricter, they win. This page adds the rules for clean-up work on code that already
matches.

## Contents

1. [The one rule](#the-one-rule)
2. [What a refactor never changes](#what-a-refactor-never-changes)
3. [What a refactor may change](#what-a-refactor-may-change)
4. [Clean up decompiler output](#clean-up-decompiler-output)
5. [Names](#names)
6. [Types and structs](#types-and-structs)
7. [Numbers](#numbers)
8. [Expressions and control flow](#expressions-and-control-flow)
9. [Functions](#functions)
10. [Macros and enums](#macros-and-enums)
11. [Data](#data)
12. [Game bugs and unsafe code](#game-bugs-and-unsafe-code)
13. [Comments](#comments)
14. [How to work](#how-to-work)
15. [Verify](#verify)
16. [Sources](#sources)

## The one rule

**The bytes win.** A refactor changes names, types, comments and layout of the source. It never
changes the built image. If a cleaner form changes one byte, keep the old form and leave a
`/* KEPT: <reason> */`.

Every decomp style guide we read says the same: style is below matching. The Majora's Mask guide
ends with "All of the above is subservient to matching."

## What a refactor never changes

- **Which functions share a file.** A file is one compiled object. Do not merge or split files in a
  clean-up; that can change register use and small data.
- **Function order in a file.** Keep it.
- **Data order and sections.** `const` or `static` on data can move it to another section, so check
  after each one.
- **Address names.** `func_002A77E0`, `D_001A8CFC` and `func_L05_...` stay the linker's symbols.
  Readable names are macros on top ([names.md](names.md)).
- **Original names.** `recovered` names in `config/names.tsv` and library names keep their spelling,
  even when they break our style.
- **Assembly.** `ASM_FUNC` functions stay assembly.
- **Switch shape.** Case order and empty cases stay.
- **Per-file flags.** `config/cflags.txt` options stay with the file.
- **Game bugs.** The game's behaviour stays, bugs included. Mark them; do not fix them
  ([Game bugs](#game-bugs-and-unsafe-code)).
- **Provenance notes.** Never delete or reword them. They are licence credit.
- **Markers.** `FAKEMATCH`, `KEPT`, `INCLUDE_ASM` stay, with their reasons. Remove a `FAKEMATCH`
  only when you found the real C and the bytes still match. A `KEPT` never excuses a form AGENTS.md
  forbids, such as `volatile` on ordinary data. Update `config/fakematch.tsv` too.
- **A file's name or folder,** except with `tools/move_src.py`
  ([layout.md](layout.md)).

## What a refactor may change

| Change | Check |
|---|---|
| Comments | Build anyway: see [Verify](#verify) |
| Readable name macros in `config/names_local.tsv` | [names.md](names.md) |
| `unk_24` to a real field name | Same offset, same type, same size |
| `*(int *)(p + 0x24)` to `p->field` | Same type at the same offset |
| Raw number to an enum or `#define` | Same value, same type |
| Local variable and parameter names | Declaration order may still matter: build |
| Struct or type moved to a shared header in `include/structs/` | Every file that uses it; update its rows in `config/type_names.tsv` |
| A clearer expression with the same meaning | Only if the bytes stay |
| Signed to unsigned, `int` to `short`, adding `const` | Only if the bytes stay; often they don't |

## Clean up decompiler output

Ghidra and m2c write C no person would. The TWW decomp lists the common ones. Clean them up, then
build: they sometimes change register use.

| Decompiler wrote | Write |
|---|---|
| `} else { if (a) { ... } }` | `} else if (a) { ... }` |
| `if ((x = f(), x != 0))` | `x = f();` then `if (x != 0)` |
| `((a == 1)) && ((b == 2))` | `(a == 1) && (b == 2)` |
| `y = x; if (y) ...` with `y` used once | `if (x) ...` |
| `*(int *)(p + 0x24)` | `p->field`; leave the cast until the field is known |
| `uVar1`, `iVar2`, `param_1` | A name that says what it holds |
| `(undefined4)` and other Ghidra types | The project types from `include/common.h` |

## Names

The repository rules are in [style.md](style.md#names) and [names.md](names.md). Ideas that apply on
top:

- **Leave it unnamed rather than name it wrong.** A wrong name misleads every reader after you. If
  you are not sure, keep the address name and say what you think in the PR (Majora's Mask guide).
- **Say where a name comes from.** A debug string, an assert, a symbol table or another RaC decomp.
  Put the source in the PR, and in a comment when it is not plain.
- **Official names first.** A name from a string or a symbol in the game beats a name we invent,
  even if it breaks our style (TWW guide).
- **Global names describe; local names are short.** `count_active_mobys`, not `cntmob`. A loop
  counter is `i`, not `loop_counter` (Linux kernel style).
- **A function name says what kind of value it returns.** A command (`moby_spawn`) returns a result
  or an error code. A question (`moby_is_visible`) returns true or false (Linux kernel style).
- **One concept, one word.** If the code says `spawn` in one place, do not say `create` elsewhere.
- **No type in the name.** No `pMoby`, `iCount` (Linux kernel style).
- **A label says what it does:** `out_free:`, not `err1:` (Linux kernel style).

## Types and structs

- **Use the project types:** `s8` `s16` `s32` `u8` `u16` `u32` `f32` from `include/common.h`. Pick
  the width the asm loads and stores. A type picked to look nicer can change `lh` to `lw`.
- **One type, one definition.** A type used by two files goes in `include/`.
- **No struct, no pointer math.** Define the struct with the right fields instead of `p + 0x24`.
  The Melee decomp guide: "If you think pointer arithmetic is required for matching, you're almost
  certainly wrong."
- **Look in rac1-decomp first.** The two games were made close together and share much of the
  engine, so its names, struct shapes and comments are the best lead for the same code here.
- **Check the offset here.** Some fields moved between the games. Take the name from rac1-decomp and
  the offset from this game's code ([shared-with-rac1.md](../research/shared-with-rac1.md)):

  | Field | RAC1 | RAC2 |
  |---|---|---|
  | Moby private data | `0x78` | `0x68` |
  | Moby class | `0xA6` | `0xAA` |

- **Releases can differ too.** Fields of large structures moved in PAL and USA v2.00
  ([versions.md](../build/versions.md)). Check a shared struct in each release that uses it.
- **Offset comment on each field.** New and refactored structs put the offset first:

  ```c
  typedef struct HeroMotion {
      /* 0x00 */ Vec4 position;
      /* 0x10 */ s16 state;
      /* 0x14 */ f32 speed;
  } HeroMotion;
  ```

  Some headers put it after the field (`s32 moby; /* 0x18: the moby hit */`). Keep a file in the
  form it already uses; do not convert a whole header in a refactor PR.
- **Do not write padding by hand.** Let the compiler align. But keep an `unk` field that looks like
  padding until every function that reads the struct is in C: unmatched code may use it (TWW
  guide).
- **One declaration per line,** so each one has room for a comment (Linux kernel style).
- **No new `typedef` of a pointer.** It hides that a value is a pointer (Linux kernel style).

## Numbers

- **Every number other than 0 and 1 has a name or a comment.**
- **A mask or offset used twice in a file becomes a macro or enum.**
- **Hex** for masks, flags, addresses, offsets and struct offset comments.
- **Decimal** for counts, timers, sizes, array indexes, ids and colours. A constant index on a raw pointer (`moby[0x20]`)
  stays hex until it becomes a field.
- **A moby class id gets its name:** `MOBY_CLASS_*` from `include/moby_classes.h`.
- **A character is written as one:** `c < ' '`, not `c < 0x20`.
- Small numbers under 10 need no `0x`.
- Say what an angle is in degrees: `1.5707964f /* 90 degrees */`.
- **Floats carry `f`:** `1.0f`, never `1.0`. On the EE a `double` is done in software, so a missing
  `f` changes the code (the Majora's Mask guide says the same of IDO).
- **True and false.** The code is C89 and has no `bool`. A function that returns only 0 or 1 and is
  used as a test returns 1 and 0, and its name reads as a question.

## Expressions and control flow

- **Braces on every block,** even one line (Majora's Mask guide).
- **Brackets around each comparison** joined by `&&` or `||`: `(a == 1) && (b & FLAG)`. Not around
  `!x` or `f()`.
- **Flag tests and boolean calls need no `!= 0`.**
- **No assignment inside a condition** unless the bytes need it (CERT EXP45-C). Put it on the line
  above.
- **No side effects that depend on order of evaluation:** `a[i] = i++` is undefined (CERT EXP30-C).
  If retail's code needs a form like that, it stays with a `KEPT`.
- **Keep the shape the bytes need.** Early returns, `goto` and `do { } while` are fine when retail
  has them. Changing `goto` into nested `if` often moves branches.
- **`for` for a counted loop, `while` for a test at the top,** as the asm shows.
- **A blank line before and after a block** often makes it easier to read.

## Functions

- **One function stays one function.** The Linux kernel guide says to split long functions. We
  cannot: splitting or inlining changes the image. Make a long function readable with names, group
  comments and blank lines instead.
- **Parameters get real names** in the prototype and the definition (Linux kernel style).
- **No `extern` on function prototypes** in new headers (Linux kernel style). Keep existing ones.
- **A prototype in a header** when another file calls the function.
- **`static` changes the symbol.** Add it only when the file already matches with it, and never on
  a function other files or tools name.

## Macros and enums

From the Linux kernel guide, kept where they fit C89 and GCC 2.95:

- **Enums for related constants.** Constants and enum values are `UPPER_CASE`.
- **No trailing comma** after the last enum value. C89 warns about it.
- **Wrap expression macros in brackets:** `#define FLAGS (FLAG_A | FLAG_B)`.
- **Wrap each macro argument in brackets** in the body.
- **No macro that returns or jumps** out of the function that uses it.
- **No macro that needs a local with a magic name.**
- **A bitfield read gets a macro,** named for what it reads: `MOBY_GET_TYPE(m)`, not
  `GET_FC00(m)` (Majora's Mask guide).
- **List flags in ascending order:** `FLAG_A | FLAG_B | FLAG_C` (Majora's Mask guide).
- **Use the macros we have** in `include/common.h` before writing a new one.
- **No macro for a field.** `F(p, 0x18)` hides the same raw offset. Use a struct.

## Data

- **Data stays in retail order.** Data is ordered against data, not against functions.
- **Small data used by one function** may sit inside it as `static`, when the order allows.
- **Use `sizeof` or `ARRAY_COUNT`** for array sizes in loops, not a written number.
- **Do not add `static` to file data until the file matches.** Static data drops out of the map,
  which makes debugging harder (Majora's Mask guide).

## Game bugs and unsafe code

We preserve the game, so we keep what it does wrong and mark it, so the reader and the native port know.

- **Mark a game bug on the line above where it starts:**

  ```c
  /* BUG: the index is not checked, so a count of 0 reads entry -1. */
  ```

  Ocarina of Time and Paper Mario use `//! @bug` for the same thing.
- **Mark undefined behaviour the game relies on.** These come from the SEI CERT C rules:

  | CERT rule | Look for |
  |---|---|
  | INT30-C, INT32-C | Integer wrap or overflow |
  | INT31-C | A cast that loses bits or changes sign |
  | ARR30-C | An index past the end of an array |
  | EXP33-C | A read of a variable never set |
  | EXP30-C | Side effects in an order C does not fix |

  Each one gets a `BUG:` or `KEPT:` comment that says what happens.

## Comments

The forms and voice follow section 6 of OpenRAC's
[CODING_CONVENTIONS.md](https://github.com/OpenRAC/OpenRAC/blob/develop/docs/CODING_CONVENTIONS.md),
written in this repository's C form: `/* ... */`. No Doxygen, no `/** */`, no `//`.

### Forms

A one-line comment is a full sentence: capital letter, full stop.

```c
/* The fade is over; give control back to the hero. */
```

A comment over several lines puts a star on each line:

```c
/*
 * The camera keeps the last eight targets so it can blend back
 * when the hero leaves a cutscene.
 */
```

A trailing comment is a short label with no full stop. It is allowed on an enum value, a constant, a
`case` that names a value, a table row, a struct field and a line that decodes one field. Logic is
explained above the line, never beside it.

### Where a comment is required

1. **Top of the file:** what it holds, when it holds more than one function.
2. **Above every function:** one or two sentences, what it does and why the C has this shape if
   that is not plain ([style.md](style.md#comments)).
3. **Above an `if`, `for`, `while`, `switch` or `do` whose reason is not clear from the code:** why it
   is there, in the game's terms, not the syntax. If the names already say it, write none.
4. **Above or on a `case` or `default`** whose value has no name, or whose reason is not clear.
5. **Above every loop whose end is not in its header,** saying how it ends.
6. **Above every early `return`, `break` or `continue`** that the comment above does not explain.
7. **Above a statement that must stay in its place:** a store before a DMA kick, a write before a
   sync.
8. **Above a cast that changes width or sign** when the reason is not plain.
9. **On each number** other than 0 and 1 that has no name yet.
10. **Above each group of statements** that is not plain bookkeeping.
11. **Above anything strange:** a game bug, an odd order, a value that looks wrong but is right.

Plain bookkeeping needs no comment: `moby->state = state;`, a loop step, `return result;`.

### Say why: the deletion test

Read the comment, then the line. If the comment is the line in English, delete it. The Linux kernel
guide says the same: tell what the code does and why, not how.

| Wrong | Right |
|---|---|
| `/* If the timer is zero. */` | `/* The fade is over; give control back to the hero. */` |
| `/* Loop over the mobys. */` | `/* Only mobys the PVS left visible this frame are drawn. */` |
| `/* Increment the count. */` | (cut it) |

### Where a fact comes from

A comment that states a fact about the game ends with one of these tags:

| Tag | Means |
|---|---|
| `(documented)` | In public documentation; name it |
| `(seen in game code)` | Shown by the retail asm or matched C; name the function |
| `(measured)` | Found by a test in an emulator or on hardware; say what ran |
| `(assumed)` | Nothing confirms it yet; it stays marked until something does |

```c
/* 0xAA is the class id of the moby record (seen in game code: <function>). */
```

### Length

| Thing | Limit |
|---|---|
| One-line comment in a body | One sentence, 20 words at most |
| Block comment in a body | 8 lines |
| Function comment | 2 sentences; more goes to a page under `docs/game/` |
| File comment | 40 lines |

### Voice

Write like you explain the line to someone at your screen. Plain words, short flat sentences, one
idea each. Lead with the thing.

Never write:

| Kind | Examples |
|---|---|
| Long dashes | em dash, en dash |
| Tour-guide words | Furthermore, Moreover, Additionally |
| Hedges | Note that, It is worth noting |
| Filler | simply, just, basically, actually, obviously, very |
| Hype | robust, powerful, elegant, seamless |
| Machine words | ensure, utilize, leverage, facilitate, in order to |
| Reassurance | "so this is safe", "nothing breaks" |
| We | we, our, let's |
| History | dates, authors, issue or PR numbers, "used to" |
| Worker notes | "matches now", "regalloc", "functional: high" |

### Never in a comment

- Code switched off, or `#if 0`. Git keeps it.
- `FIXME`, `XXX`, `HACK`. A `TODO` only when it says what and why it waits.
- Anything from Sony's SDK source, samples or headers, leaked material or disc bytes.

### Section headings

A file over 300 lines may use headings, one form only, one blank line before and after:

```c
/* ---- Hero movement ---- */
```

They never reorder anything. They only label runs of functions that already sit together.

## How to work

1. **Pick one system or a few related files.** Include every file a rename touches.
2. **Check it first,** so you know it is clean before you start.
3. **One kind of change at a time:** names, then types, then numbers, then comments.
4. **Build and check after each kind.**
5. **In the PR,** say what changed, where new names come from, and that the check passed. Point out
   anything you are not sure of, so the reviewer looks at it.

What went wrong in rac1-decomp's clean-up, so it need not happen twice:

- **A check that did not run is not a pass.** Count what was compared; a tool that skips a file must
  say so.
- **Inherited names are often wrong.** Names carried from another decompilation were the largest
  source of corrections. Read the function before you keep or spread a name.
- **A guess written as a fact spreads.** Mark it `(assumed)`, or leave the address name.
- **Retyping an integer global as a float** broke many functions. Check every file that uses it.

## Verify

Comment-only and rename-only edits get the check too. A changed type or section can change code.

| Change | Command |
|---|---|
| One function | `python3 tools/check.py func_XXXXXXXX` |
| Before a pull request | `python3 tools/build.py all --strict`, and with `--version pal` and `--version us2` |
| Names and layout tables | `python3 tools/names.py check` and `python3 tests/check_repository.py` |

A header in `include/` is part of every file's cache key, so one header edit recompiles everything.
Make header changes together.

Without the discs you can still compare the objects: compile each file you touched before and after
and compare the loaded sections, the symbols and the relocations. Equal objects link to equal
programs. Say in the pull request that this is what you ran; the merge queue builds from the discs.

## Sources

Comment rules:

- [OpenRAC CODING_CONVENTIONS.md](https://github.com/OpenRAC/OpenRAC/blob/develop/docs/CODING_CONVENTIONS.md),
  section 6.

General C:

- [Linux kernel coding style](https://www.kernel.org/doc/html/latest/process/coding-style.html):
  naming (4), typedefs (5), functions (6), labels (7), comments (8), macros (12), return values (16).
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard):
  INT30-C, INT31-C, INT32-C, ARR30-C, EXP30-C, EXP33-C, EXP45-C.
- [GNU Coding Standards](https://www.gnu.org/prep/standards/standards.html): file comments, full
  sentences in English.

Other matching decomps:

- [Majora's Mask STYLE.md](https://github.com/zeldaret/mm/blob/main/docs/STYLE.md): numbers,
  conditionals, macros, data placement, "subservient to matching".
- [Ocarina of Time Documenting.md](https://github.com/zeldaret/oot/blob/main/docs/Documenting.md)
  and [Paper Mario Documenting.md](https://github.com/pmret/papermario/blob/main/docs/Documenting.md):
  file and function comments, marking bugs.
- [The Wind Waker coding_guidelines.md](https://github.com/zeldaret/tww/blob/main/docs/coding_guidelines.md):
  decompiler clean-up, struct offsets, padding, official names.
- [Symphony of the Night STYLE.md](https://github.com/Xeeynamo/sotn-decomp/blob/master/docs/STYLE.md):
  clear names over short names.
