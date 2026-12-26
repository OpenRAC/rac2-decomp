#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern char *g_path_l17_table[];
extern float g_platform_move_speed __attribute__((sda));
extern int IsPointInCuboid(void *, int);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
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
   that slot's start point, turns to face along it and switches to its moving state (PAL: 50 Hz
   timings). */
void ride_platform_select_entry_pal(Moby *self) {
    Moby *moby = (Moby *)self;
    SelectData *data = moby->pvars;
    char *target;
    int i;
    for (i = 0; i < 5; i++) {
        if ((data->triggers[i] != -1 || data->current == i) &&
            (IsPointInCuboid(&g_hero.motion, data->triggers[i]) || data->current == i)) {
            moby->collision = *(int *)(((char *)moby->pclass) + 0x10);
            moby->flags = (moby->flags & 0xFFBE) | 0x1000;
            moby->collision = *(int *)(((char *)moby->pclass) + 0x10);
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
            moby->unk_BC = i;
            moby->state = 2;
            moby->draw_dist = 0x80;
            data->cooldown = g_platform_move_speed * 0.020000001f;
            data->active = 1;
            data->current = -1;
            return;
        }
    }
}
