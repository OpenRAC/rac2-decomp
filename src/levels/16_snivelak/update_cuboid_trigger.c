#include "common.h"
#include "pvars/cuboid_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern char *g_moby_instance_table;

extern void moby_set_state(char *, int, int);
extern int IsPointInCuboid(char *, int);
extern int moby_count_group_not_in_state(int, int);

/* Waits for its linked object or trigger, then wakes the eight targets it lists. */
void UpdateCuboidTrigger(Moby *obj) {
    CuboidTriggerVars *vars = obj->pvars;
    int i;
    char *linked_moby;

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
        linked_moby = g_moby_instance_table + (vars->linked_moby << 8);
        if (linked_moby == 0 || *(u8 *)(linked_moby + 0x20) == 0xFE || *(u8 *)(linked_moby + 0x20) == 0xFD) {
            if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index) != 0) {
                for (i = 0; i < 8; i++) {
                    if (((int *)vars)[4 + i] != -1) {
                        Moby *entry = g_moby_instance_table + (((int *)vars)[4 + i] << 8);
                        if (entry->oclass == 0xEA3) {
                            *(int *)(((char *)entry->pvars) + 0x24C) = 1;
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
                    Moby *entry = g_moby_instance_table + (vars->linked_moby_2 << 8);
                    if (entry->oclass == 0xEA3) {
                        *(int *)(((char *)entry->pvars) + 0x24C) = 1;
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
