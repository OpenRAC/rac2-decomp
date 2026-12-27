#include "common.h"
#include "moby_classes.h"
#include "pvars/cuboid_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/math.h"

extern Moby *g_moby_pool_start_l16;


/* Waits for its linked object or trigger, then wakes the eight targets it lists. */
void UpdateCuboidTrigger(Moby *obj) {
    CuboidTriggerVars *vars = obj->pvars;
    int i;
    Moby *linked_moby;

    switch (obj->state) {
    case 0:
        if (vars->cuboid_index == -1 && vars->watched_group == -1) {
            moby_set_state(obj, 4, -1);
        } else if (vars->cuboid_index != -1) {
            moby_set_state(obj, 1, -1);
        } else {
            moby_set_state(obj, 2, -1);
        }
        break;
    case 1:
        linked_moby = &g_moby_pool_start_l16[vars->linked_moby];
        if (linked_moby == 0 || linked_moby->state == MOBY_FREE || linked_moby->state == MOBY_DELETED) {
            if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) != 0) {
                for (i = 0; i < 8; i++) {
                    if (((int *)vars)[4 + i] != -1) {
                        Moby *entry = &g_moby_pool_start_l16[((int *)vars)[4 + i]];
                        if (entry->oclass == MOBY_CLASS_GUARD) {
                            *(int *)((entry->pvars) + 0x24C) = 1;
                        } else {
                            entry->command = 1;
                        }
                    }
                }
                moby_set_state(obj, 4, -1);
            }
        }
        break;
    case 2:
        if (moby_count_group_not_in_state(vars->watched_group, -1) == 0) {
            for (i = 0; i < 8; i++) {
                if (((int *)vars)[4 + i] != -1) {
                    Moby *entry = &g_moby_pool_start_l16[vars->linked_moby_2];
                    if (entry->oclass == MOBY_CLASS_GUARD) {
                        *(int *)((entry->pvars) + 0x24C) = 1;
                    } else {
                        entry->command = 1;
                    }
                }
            }
            moby_set_state(obj, 4, -1);
        }
        break;
    case 3:
    case 4:
        break;
    }
}
