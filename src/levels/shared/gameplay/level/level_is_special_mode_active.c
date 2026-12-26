#include "common.h"
#include "enums/level.h"
#include "structs/hero.h"

/* A -G8 unit (the profile from the file's name): a plain extern of at most eight bytes is then
   one assembler operand, and with its .extern only at the end of the file the assembler
   expands it to the retail's absolute lui + load through the destination register. -G0
   splits the address into a high-part register of its own. */

extern s32 g_current_map_index;
extern int level_run_mode_update_three(void);

/* returns 1 when a global state word is 49 and a global mode word is 4 or 11, otherwise 0; a callee returning nonzero short-circuits the result to 0 */
/* Says whether the game is in one particular mode: a state value of 49 together with a second value of 4 or 11. */
int level_is_special_mode_active(void)
{
    int is_active = 0;
    int mode;
    if (level_run_mode_update_three() == 0 && g_hero.state.current == HERO_STATE_RIDE) {
        mode = g_current_map_index;
        if (mode == LEVEL_BARLOW || mode == LEVEL_JOBA) {
            is_active = 1;
        }
    }
    return is_active;
}
