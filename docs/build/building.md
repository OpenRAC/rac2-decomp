# Building

The build disassembles the retail programs, links the C in `src/` in place of the matching
assembly, and compares every loaded byte with the retail programs. Everything it needs
from the game comes from your own disc; nothing game-derived is committed.

## What you need

- A disc image of **Ratchet & Clank: Going Commando, USA v1.01** (`SCUS_972.68`), as
  `baserom/SCUS_972.68.iso`. SHA-256
  `9db2e33e276133cc283647fa3279b37911955e123d6199d10065547eaa9b1ce5`.
- Python 3.12 with `pip install -r requirements.txt` (splat, spimdisasm, rabbitizer).
- **SN ProDG 2.0**'s assembler and linker as `toolchain/sn-prodg-2.0/ee/bin/Ps2EeAs.exe`
  (SHA-256 `c839dd63…`, `ps2eeas.exe` in the `eegcc_sn_v2.73a` archive) and `ld.exe`
  (`80f3724a…`, the SN ProDG 3.01 linker). Proprietary: bring your own, never commit them.
- An x86-64 Linux environment with 32-bit support (`gcc -m32`) for the compilers, and Wine
  for the SN tools.

## Get the SN tools

Both come from public mirrors of SN Systems' ProDG for PS2: the assembler from 2.0, the
linker from 3.01. `toolchain/` is in `.gitignore`.

Make the folder:

```sh
mkdir -p toolchain/sn-prodg-2.0/ee/bin
```

The assembler, `ps2eeas.exe` from ProDG 2.0:

```sh
curl -L -o /tmp/sn20.tar.gz https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_2.0/releases/download/1/eegcc_sn_v2.73a.tar.gz
```
```sh
tar xzf /tmp/sn20.tar.gz -O ee/bin/ps2eeas.exe > toolchain/sn-prodg-2.0/ee/bin/Ps2EeAs.exe
```

The linker, `ld.exe` from ProDG 3.01:

```sh
curl -L -o /tmp/sn301.tar.gz https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01/releases/download/1/eegcc_2.95.3_sn_v1.36.tar.gz
```
```sh
tar xzf /tmp/sn301.tar.gz -O ee/bin/ld.exe > toolchain/sn-prodg-2.0/ee/bin/ld.exe
```

Check both files:

```sh
sha256sum toolchain/sn-prodg-2.0/ee/bin/*.exe
```

| File | SHA-256 |
| --- | --- |
| `Ps2EeAs.exe` | `c839dd63facabe7b76573c114056be61eaa7b3aa2329dd546930ab8f98898c76` |
| `ld.exe` | `80f3724a63ce3c77c8b00d075f5c49448636518700ae251e5d6a6c809bbf5f48` |

## Steps

```sh
python3 tools/levels.py dump          # baserom/SCUS_972.68 and the 27 level programs
tools/compiler/build.sh               # the game's compiler, into build/compiler/tools/
python3 tools/compiler/sdk/build.py   # the SDK units' compiler, into build/compiler/sdk/
python3 tools/build.py all            # build and compare the boot and all 27 levels
python3 tools/progress.py             # progress/report.json
```

`tools/build.py boot`, `tools/build.py level 4` and `tools/build.py levels` build a part.
Each program prints `OK` with its C functions, or stops at the first byte that differs.

Ordinary C switches may bring compiler-owned branch tables. The linker retains a
complete read-only input section only when its derived address, alignment and
every case relocation agree with the retail data and independently placed C text.
Two switches of one function share one section; the zero words of the compiler's
`.align 4` between their tables are accepted when retail has the same zeros there
(`func_L13_00406F18`, `func_L13_0040A720`).
Complete relocation-free `.rodata`/`.rdata` constant pools can also be placed when
their entire contents, including padding, equal one initialized retail data span.
Their address comes from that object's accepted text relocations, never a search
for equal values. It replaces that exact data span, preserving all surrounding
bytes. Mixed relocated/scalar pools, overlapping claims and unplaced destinations
fail closed; no instruction or table value is changed. A local function check alone does not qualify its data:
run the strict linked build for every applicable release.

The same relocation-free pool may mix numeric data and literal strings. An
annotated `.asciz` record is accepted only when its bounded ASCII/C-escape
spelling agrees with the following raw-byte annotation, including the NUL.
Additional zero bytes require explicit alignment directives that account for
them exactly. Ambiguous escapes, labels before that padding, nonzero padding,
partial records and unexplained gaps are rejected. Surrounding data and labels
remain at their measured addresses; branch tables retain their stricter rules.

### Data in C

A file in `src/data/` gives the game's data its name, its type and its extent, once for every
program and release. It holds no value: the build writes each one's values to
`build/data_in_c/`, from the dump in `baserom/`, and the definition includes them.

```c
f32 D_L02_001619B0[4] DATA_SECTION(D_L02_001619B0) = {
#include "data_inc/D_L02_001619B0.inc"
};
```

Where a program keeps an object is read from the code that uses it, like any symbol's value, so
no address is written down. The compiled object then replaces that span of the program's
assembly and the C code links to it. An object whose bytes, alignment or pointers differ from
the program's is not placed: the build lists it with the reason, and `--strict` fails. Data that
is zero wherever it is placed is written out as `{0}`. An open extent (`[]`) is for a table whose
length differs from level to level: it runs to the next object the program's code names.

Equal bytes prove the values, the size and the alignment, not the type's meaning: take the type
from the functions that read the object. `python3 tools/data_in_c.py check`, which the repository
check runs too, refuses any value in `src/data/`.

Some data has no name, because the code only reaches it from the object next to it. Such a row is
named after its neighbour and placed beside it:

| Label | Place |
| --- | --- |
| `D_X_next`, `D_X_next2`, ... | after the object `D_X`, in this order |
| `D_X_prev`, `D_X_prev2`, ... | in this order, ending where `D_X` starts |
| `func_X_rodata_next` | after the constants the compiler wrote for the file of `func_X` |
| `section_X_next` | at the start of the section `X` (`section_X_2_next`: of the second one with this name) |

Zeros that only fill up to the next multiple of 2, 4, 8 or 16 are not data: the linker writes them
(`. = ALIGN(8);`). The build counts them as matched and prints how many data bytes of the program
come from C. `tools/progress.py` puts the sum of all programs in the report as `total_data`,
`matched_data` and `matched_data_percent`, like rac1-decomp. The other bytes in memory (`.bss`) have
no values on the disc and are not counted.

### Build in parallel

The 28 programs do not depend on each other, so `all` and `levels` build several at once
(`--jobs N`; the default is half the machine's cores, at most 8). Measured on an 18-core Mac
with the tools in containers: about 12 minutes one program at a time, about 7 at eight. Every
program is built from scratch each time, so there is no faster incremental `all`: after a C
change, build only the programs that hold the function (`boot`, `level N`) and run `all` once
before the report.

If a build is several times slower than that, Wine is being started for every tool call. Keep
its server alive in the container (`wineserver -p`, which `tools/docker/run.sh` does): one level
is then about half a minute instead of over two, and everything above scales with it.

The same goes for everything else that is independent: `tools/check.py` on different functions
can run side by side (it writes only that file's object), and so can workers in their own
worktrees. What must not run twice at once is two builds of the *same* program in one checkout.
A C function that does not match where the catalogue places it is listed with the reason
and stays assembly there; the program still has to come out equal.

Before submitting a pull request, run `python3 tools/build.py all --strict`. This also
fails when any C function was rejected and replaced by assembly. The reasons remain in
`build/<program>/placed.json`; an `OK` byte comparison by itself does not prove that every
C function was used. `--strict` also works with `boot`, `level N`, and `levels`.

C objects are cached by their source, header contents, compiler options, compiler and
assembler executables, and the compilation command implementation. Both the game and SDK
compiler chains are tracked. Rebuilding a tool with changed contents invalidates the
affected objects automatically; no manual touching of sources is needed. Cache keys stay
in `build/obj/` and are local build state, not match evidence.

## On macOS, Windows or any host: the build image

`tools/docker/run.sh` runs a command in the `rac2-build` image (32-bit Debian with Wine, Python
and the build tools; `tools/docker/Dockerfile`, published to GHCR by CI), with the repository
mounted at the same path. It uses a local image, else pulls the published one, else builds it.

```sh
bash tools/docker/run.sh python3 tools/levels.py dump
bash tools/docker/run.sh tools/compiler/build.sh
bash tools/docker/run.sh python3 tools/compiler/sdk/build.py
bash tools/docker/run.sh python3 tools/build.py all
bash tools/docker/run.sh python3 tools/progress.py
```

On Apple Silicon the image runs under QEMU (Rosetta cannot run 32-bit code), so it is slow.
A faster split: run Python on the host and only the tools in containers, a linux/amd64 one for
the compilers and the linux/386 image for the SN tools, with the repository at the same path:

```sh
RAC2_LINUX="docker exec rac2-gnu" RAC2_WINE="docker exec -w {cwd} rac2-wine wine" \
  python3 tools/build.py all
```

`RAC2_LINUX` prefixes the compiler commands and `RAC2_WINE` the SN tools (`{cwd}` becomes the
directory they run in). On x86-64 Linux with Wine and `gcc -m32`, neither is needed.

### Container notes

- `run.sh` uses podman if installed, else docker. It uses a local `rac2-build:latest` image,
  else pulls `ghcr.io/openrac/rac2-build`, else builds `tools/docker/Dockerfile` (about 15
  minutes).
- The image has Python 3.11, and `tools/build.py` needs 3.12. Until that is fixed, run Python
  on the host and only the tools in the container (the faster split above), or add Python 3.12
  to the image.
- With SELinux (Fedora, RHEL) the container cannot read the mounted repository. Add
  `--security-opt label=disable` to the `run` line, or relabel the mount.

## CI

CI runs on [Crow CI](https://ci.openrac.dev) ([.crow/](../../.crow/README.md)). `checks` runs
the tool tests and the repository check. `progress` checks that the reports in `progress/` are
current (`tools/progress.py --check`) and pass objdiff. `build` builds the game from the discs of
agents that have them. A push to `master` puts the reports on the `progress` branch, which
ByteMatch ([bytematch.dev](https://bytematch.dev/OpenRAC/rac2-decomp)) reads.
`.github/workflows/docker-publish.yml` publishes the build image on GitHub.

## The compilers

- **The game's code**: GNU EE-GCC 2.9-ee-991111b rebuilt from its public source with
  Lombyte's patch stack and the transformers this project measured
  ([tools/compiler/](../../tools/compiler/README.md)). The build stops unless the pinned modified
  sources hash as recorded; the binaries' own hashes depend on the host, so a compiler is
  checked by its output.
- **The boot's SDK units** (the `src/core/` files `config/cflags.txt` marks `sdk`): Sony EE-GCC 2.9-ee-991111-01, unmodified, from
  the public SSXModding snapshot (`tools/compiler/sdk/build.py`), with `-O2 -g2 -gstabs`.

Flags are per file, never per function: `config/cflags.txt` (default
`-O2 -G0 -ffunction-sections`, `-G8` for a file named `*-g8.c`).
