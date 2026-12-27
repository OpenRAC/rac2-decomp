#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "pvars/ranged_enemy.h"
#include "pvars/chickenbot.h"

extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern char *g_moby_group_lists_l02[];
extern int g_moby_group_count_l02 __attribute__((sda));
typedef int L02Word;
extern L02Word g_moby_group_count_l02 __attribute__((sda));
extern int g_moby_group_count_l02 __attribute__((sda));

/* Sets every entity of the object's group to state 1 with a 0xB4 timer. */
void moby_set_group_state_timer_pal(unsigned char *owner) {
    unsigned short *cursor;
    Moby *entity;

    if (owner[0x21] == 0xFF)
        return;
    cursor = (unsigned short *)g_moby_group_lists_l02[owner[0x21]];
    while (owner[0x21] != 0xFF && owner[0x21] <= g_moby_group_count_l02 && cursor != 0 &&
           ((cursor != 0 && (short)cursor[-1] >= 0) || cursor == (unsigned short *)g_moby_group_lists_l02[owner[0x21]])) {
        RangedEnemyVars *vars;

        entity = &g_moby_pool_start_l02[*cursor & 0x7FFF];
        if (entity == 0)
            break;
        vars = entity->pvars;
        vars->idle_frames = 1;
        vars->timer_386 = 0x96;
        cursor++;
    }
}

extern int g_spherical_world_l02 __attribute__((sda));

/* Runs the kind's entry hook: the first when the level flag is set, the second when the third
   argument is clear, the third with the object's own angle otherwise. */
int moby_run_entry_hook_by_mode_pal(Moby *moby, char *target, int mode) {
    ChickenbotVars *vars = moby->pvars;
    int result;

    if (g_spherical_world_l02)
        result = moby_aim_at_target_offset(moby, target);
    else if (mode == 0)
        result = moby_turn_toward_target_l01(moby, target);
    else
        result = moby_turn_toward_target_and_step(moby, target, vars->weave_angle);
    return result;
}
