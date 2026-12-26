#include "names.h"
/* func_L03_003E3750 (172 bytes, 8 levels): whether a1 is one of the targets the
   controller's current entry names: kinds 1 and 2 keep one target per step, kind 3 two
   fixed ones (only at step 0). */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PathPuzzle3Vars {
    /* 0x00 */ u8 pad_00[0x5E];
    /* 0x5E */ s16 unk_5E;
    /* 0x60 */ u8 pad_60[0x2];
    /* 0x62 */ s16 unk_62;
    /* 0x64 */ s16 unk_64;
} PathPuzzle3Vars;

extern s32 g_path_puzzle_step_count __attribute__((sda));
extern s32 g_path_entries[];

/* Says whether the given object is one of the targets the current puzzle step asks for. */
s32 path_puzzle_is_step_target(Moby *moby, s32 candidate)
{
    PathPuzzle3Vars *vars = moby->pvars;
    s32 entry_offset;
    s32 kind;
    s32 i;

    if (vars->unk_5E == g_path_puzzle_step_count - 1)
        return 0;
    entry_offset = vars->unk_62 * 16;
    kind = *(s32 *)((char *)g_path_entries + entry_offset);
    switch (kind) {
    case 1:
    case 2:
        i = vars->unk_64 + 1;
        if (candidate != *(s32 *)((i * 4 + entry_offset) + (char *)g_path_entries))
            break;
        return 1;
    case 3:
        if (vars->unk_64 != 0)
            return 0;
        if (candidate == *(s32 *)((char *)g_path_entries + entry_offset + 4))
            return 1;
        if (candidate == *(s32 *)((char *)g_path_entries + entry_offset + 8))
            return 1;
        break;
    }
    return 0;
}
