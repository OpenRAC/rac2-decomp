# The libraries in src/core

`src/core/` is the code that is mostly not the game's own: Sony's SDK, the C library newlib, the helpers of the compiler
and the sound library 989snd. All of it lies below `0x1A7C80`, in the part of memory that stays when a level is loaded, so
there is one copy for all 28 programs. The first game has the same libraries, and most functions here are the same as in
rac1-decomp ([rac1-to-rac2.md](../research/rac1-to-rac2.md)).

| Folder | Library | Offers | Who uses it in `src/game/` |
|---|---|---|---|
| `startup/` | the start of the program | the loop over the boot programs, the clock, the exit, some sound calls | `audio/`, `save/` |
| `kernel/` | `libkernl` | threads, semaphores, interrupts, caches, text output to the PC | `render/`, `movie/`, `ui/` |
| `sif/` | `libkernl` | talks to the IOP (the second processor): commands, calls, files, restart | `render/gfx_run_filter_over_all_slots.c`, `system/` |
| `cdvd/` | `libcdvd`, part of `libgraph` | reads from the disc, the clock of the console, reset of the GS | `movie/`, `save/`, `text/` |
| `gs/` | `libgraph`, `libdma` | display and drawing settings, images to and from video memory, V-sync, DMA | `render/`, `movie/`, `gameplay/` |
| `mc/` | `libmc` | files on the memory card | `gameplay/mc_update_state.c` only |
| `pad/` | `libpad2`, `libvib`, `libdbc` | controllers and their motors | `system/pad_init_ports.c`, the code that shakes the pad |
| `mpeg/` | `libmpeg`, `libipu` | the video decoder | `movie/` only |
| `sound/` | 989snd | sound banks, sounds, streams, reverb | `audio/`, `gameplay/`, `movie/` |
| `libc/` | newlib | text, memory, random numbers, some maths | `sprintf` in 37 files, `rand` and `memset` in 23 |
| `libgcc/` | libgcc | 64-bit and double arithmetic, C++ exceptions | called by the compiler |

A folder follows the place in memory, so a few functions are in the folder of their neighbour: `sceGsResetGraph` is in
`cdvd/`, `gfx_wait_paths_idle` in `libgcc/`, and the group and volume calls of 989snd in `startup/`.

## The start of the program

1. The boot code clears the memory, sets up the stack and the heap, and prepares the kernel: `boot_init_timer_records`,
   `kernel_install_entries` and `boot_setup_tlb_for_mem_size`. On old consoles this patches system calls.
2. `run_boot_binaries` runs a boot program, loads the next one with `load_boot_bin_chunks`, clears the caches, and starts
   again. This never ends, so the game has no exit. A level is such a program too ([system.md](system.md)).

## Reads and calls that wait

- The IOP does the disc, the pads, the memory card and the sound. A call packs its arguments, sends them with
  `sceSifCallRpc` or a DMA, and the answer comes later. `...Sync` functions ask if the answer is there.
- `snd_send_command_sync.c` sends one sound command and waits. The other sound commands are collected, and `snd_Pump`
  sends them together ([audio.md](audio.md)).
- The memory card has one command at a time. `mc_update_state` starts it and asks with `sceMcSync` in the next frames, so
  the game goes on while it saves ([memory_card.md](memory_card.md)).

## Reading this code

- The libraries were built with another compiler than the game (Sony's 2.9-ee). `config/cflags.txt` has the options.
- Names that begin with `sce`, `snd_`, or that are in the C standard are the names of the libraries. Other names here are
  descriptions.
- Do not tidy the logic of library code: a port replaces it. Its use in the game is what is worth reading.
- Parts of `libc/`, `libgcc/` and `sound/` come from open projects. The head of each file has the source and the licence,
  and it has to stay.
