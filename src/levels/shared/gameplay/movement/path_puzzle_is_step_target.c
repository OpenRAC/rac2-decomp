#include "common.h"
/* path_puzzle_is_step_target (172 bytes, 8 levels): whether a1 is one of the targets the
   controller's current entry names: kinds 1 and 2 keep one target per step, kind 3 two
   fixed ones (only at step 0). */
#include "structs/moby.h"
#include "pvars/timed_path_puzzle.h"

/* The private data of the object, as far as this file uses it. */

extern s32 g_path_puzzle_step_count __attribute__((sda));
extern s32 g_path_entries[];

/* Says whether the given object is one of the targets the current puzzle step asks for. */
s32 path_puzzle_is_step_target(Moby *moby, s32 candidate)
{
    TimedPathPuzzleVars *vars = moby->pvars;
    s32 entry_offset;
    s32 kind;
    s32 i;

    if (vars->length == g_path_puzzle_step_count - 1)
        return 0;
    entry_offset = vars->cursor * 16;
    kind = *(s32 *)((char *)g_path_entries + entry_offset);
    switch (kind) {
    case 1:
    case 2:
        i = vars->depth + 1;
        if (candidate != *(s32 *)((i * 4 + entry_offset) + (char *)g_path_entries))
            break;
        return 1;
    case 3:
        if (vars->depth != 0)
            return 0;
        if (candidate == *(s32 *)((char *)g_path_entries + entry_offset + 4))
            return 1;
        if (candidate == *(s32 *)((char *)g_path_entries + entry_offset + 8))
            return 1;
        break;
    }
    return 0;
}
