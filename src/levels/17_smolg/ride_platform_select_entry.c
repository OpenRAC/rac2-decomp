#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
extern char *g_path_l17_table[];
extern float g_platform_move_speed __attribute__((sda));
typedef struct {
    char pad[0x90];
    float cooldown;
    int active;
    char pad98[0xC];
    int current;
    char gap[8];
    int triggers[5], targets[5], fallback[5];
} SelectData;
/* Checks the five entry slots of a ride platform. When one is selected, the platform moves to
   that slot's start point, turns to face along it and switches to its moving state. */
void ride_platform_select_entry(Moby *self) {
    SelectData *data = self->pvars;
    char *target;
    int i;
    for (i = 0; i < 5; i++) {
        if ((data->triggers[i] != -1 || data->current == i) &&
            (IsPointInCuboid(g_hero.motion.pos, data->triggers[i]) || data->current == i)) {
            self->collision = self->pclass->collision;
            self->flags = (self->flags & 0xFFBE) | 0x1000;
            self->collision = self->pclass->collision;
            if (data->targets[i] != -1) {
                target = g_path_l17_table[data->targets[i]];
                qcopy(self->position, target + 0x10);
                self->rot[2] = fast_arc_tan(*(float *)(target + 0x20) - self->position[0], *(float *)(target + 0x24) - self->position[1]);
            } else if (data->fallback[i] != -1) {
                if (vec_distance_xy(self->position, g_path_l17_table[data->fallback[i]] + 0x10) > 2.0f) {
                    target = g_path_l17_table[data->fallback[i]];
                    qcopy(self->position, target + 0x10);
                    self->rot[2] = fast_arc_tan(*(float *)(target + 0x20) - self->position[0], *(float *)(target + 0x24) - self->position[1]);
                }
            }
            self->command = i;
            self->state = 2;
            self->draw_dist = 0x80;
            data->cooldown = g_platform_move_speed * PER_SEC(1);
            data->active = 1;
            data->current = -1;
            return;
        }
    }
}
