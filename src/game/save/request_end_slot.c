#include "common.h"
#include "structs/hero.h"
/* request_end_slot returns -1 when g_request_enabled_flag is zero; otherwise 1 when the stack g_game_mode_stack (depth
 * g_mode_stack_depth) is empty or g_requested_game_mode is not -2; otherwise it stores its two arguments in
 * g_pending_mode_arg_a and g_pending_mode_arg_b, pops the top word of the stack into g_requested_game_mode, clears g_pending_mode_done_flag and
 * returns 0.
 *
 * Built with -G8 (the file name says so), where the three spellings of a global give retail's
 * three kinds of access:
 *   - `sda`: cc1 emits a bare symbol after its `.extern`, and gas makes it a $gp access;
 *   - `nosda` (g_request_enabled_flag): cc1 splits the address itself, a `lui` into a temporary and the load
 *     off its `%lo`;
 *   - a plain extern of at most 8 bytes (g_requested_game_mode): a bare symbol whose `.extern` comes last, so
 *     gas expands it as `lui $r,%hi ; lw $r,%lo($r)` (a store goes through $at).
 * The stack is declared with 2 elements. A sized array is one `la` in cc1's output, which gas
 * expands to an adjacent lui + addiu; with `g_game_mode_stack[]` cc1 splits the pair itself and the
 * scheduler moves the lui away from its addiu.
 */
extern int g_mode_stack_depth __attribute__((sda));
extern int g_pending_mode_arg_a __attribute__((sda));
extern int g_pending_mode_arg_b __attribute__((sda));
extern int g_pending_mode_done_flag __attribute__((sda));
extern int g_requested_game_mode;
extern int g_game_mode_stack[2];

/* Finishes the current request and brings back the one that was waiting on the stack, if any. */
int request_end_slot(int value, int index)
{
    int count = g_mode_stack_depth;
    int status;

    if (g_requested_game_mode != -2)
        status = 1;
    else
        status = 0;
    if (count == 0)
        status = 1;
    if (g_hero.health.hp == 0)
        status = -1;
    if (status == 0) {
        g_pending_mode_arg_a = value;
        g_pending_mode_arg_b = index;
        g_requested_game_mode = g_game_mode_stack[--g_mode_stack_depth];
        g_pending_mode_done_flag = 0;
    }
    return status;
}
