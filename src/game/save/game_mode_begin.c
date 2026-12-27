#include "common.h"
#include "structs/level_chunks.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "structs/hero.h"
/* game_mode_begin starts a request for slot `index`. Its result is the first of these that applies:
 * -1 when g_request_enabled_flag is zero; -3 when index is not negative and g_game_mode_blocked[index] is non-zero; -2
 * when mode is 1 and the stack g_game_mode_stack already holds 8 words (g_game_mode_stack_depth); 0 when g_requested_game_mode
 * holds -2; -1 otherwise. It clears *flag first when flag is not null. Only a result of 0 goes
 * on: it records a2, a3, flag and index in g_requested_mode_arg_a, g_requested_mode_arg_b, g_requested_mode_done_flag and g_requested_game_mode,
 * sets g_occl_fallback_mode to 2 or 3 (and calls menu_set_setting with the same value when index is 4) for
 * index 3 or 4 under the g_current_map_index / g_level_chunks conditions below, and, when mode is 1, pushes
 * g_current_game_mode on the stack.
 *
 * Built with -G8 (the file name says so); see game_mode_end (game_mode_end.c) for the three kinds
 * of access:
 *   - `sda` is a $gp access in every use (g_game_mode_stack_depth and the four stores);
 *   - `nosda` is `lui` into a temporary and a load off its `%lo`;
 *   - a plain extern of at most 8 bytes is a bare symbol: `lui $r,%hi ; lw $r,%lo($r)` in
 *     ordinary flow and a one-instruction $gp access in a branch delay slot, which is why retail
 *     reads g_current_map_index both ways.
 * The two arrays are declared with 2 elements so that their addresses are one `la` (lui + addiu)
 * rather than a high part held in a register of its own.
 */
extern int g_game_mode_stack_depth __attribute__((sda));
extern int g_requested_mode_arg_a __attribute__((sda));
extern int g_requested_mode_arg_b __attribute__((sda));
extern int g_requested_mode_done_flag __attribute__((sda));
extern int g_occl_fallback_mode;
extern int g_requested_game_mode;
extern int g_current_map_index;
extern int g_current_game_mode;
extern LevelChunks g_level_chunks __attribute__((nosda));
extern int g_game_mode_blocked[2];
extern int g_game_mode_stack[2];
extern void menu_set_setting(int);

/* Starts a request for a slot, unless one is already running or the slot is blocked, and returns a code saying whether it started. */
int game_mode_begin(int index, int mode, int argA, int argB, unsigned char *flag)
{
    int result;
    int entry;

    if (flag != 0)
        *flag = 0;
    result = -1;
    if (g_requested_game_mode == GAME_MODE_NONE)
        result = 0;
    if (mode == 1 && !(g_game_mode_stack_depth < 8))
        result = -2;
    entry = index >= 0 ? g_game_mode_blocked[index] : 0;
    if (entry != 0)
        result = -3;
    if (g_hero.health.hp == 0)
        result = -1;
    if (result != 0)
        return result;
    g_requested_mode_arg_a = argA;
    g_requested_mode_arg_b = argB;
    g_requested_mode_done_flag = (int)flag;
    g_requested_game_mode = index;
    if ((g_current_map_index == LEVEL_TABORA && g_level_chunks.current == 1) || (g_current_map_index == LEVEL_GRELBIN && g_level_chunks.current == 0)) {
        if ((unsigned)(index - 3) < 2) {
            g_occl_fallback_mode = 2;
            if (index == 4)
                menu_set_setting(2);
        }
    }
    if ((unsigned)(g_current_map_index - 22) < 2) {
        if ((unsigned)(index - 3) < 2) {
            g_occl_fallback_mode = 3;
            if (index == 4)
                menu_set_setting(3);
        }
    }
    if (mode == 1) {
        g_game_mode_stack[g_game_mode_stack_depth++] = g_current_game_mode;
    }
    return result;
}
