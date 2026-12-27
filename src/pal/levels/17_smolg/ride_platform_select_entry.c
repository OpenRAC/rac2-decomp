#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hero.h"
extern LevelPath *g_paths_l17[];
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
   that slot's start point, turns to face along it and switches to its moving state (PAL: 50 Hz
   timings). */
void ride_platform_select_entry_pal(Moby *self) {
    Moby *moby = self;
    SelectData *data = moby->pvars;
    LevelPath *target;
    int i;
    for (i = 0; i < 5; i++) {
        if ((data->triggers[i] != -1 || data->current == i) &&
            (IsPointInCuboid(g_hero.motion.pos, data->triggers[i]) || data->current == i)) {
            moby->collision = moby->pclass->collision;
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = moby->pclass->collision;
            if (data->targets[i] != -1) {
                target = g_paths_l17[data->targets[i]];
                qcopy(self->position, target->points);
                self->rot[2] = fast_arc_tan(target->points[1].x - self->position[0], target->points[1].y - self->position[1]);
            } else if (data->fallback[i] != -1) {
                if (vec_distance_xy(self->position, g_paths_l17[data->fallback[i]]->points) > 2.0f) {
                    target = g_paths_l17[data->fallback[i]];
                    qcopy(self->position, target->points);
                    self->rot[2] = fast_arc_tan(target->points[1].x - self->position[0], target->points[1].y - self->position[1]);
                }
            }
            moby->command = i;
            moby->state = 2;
            moby->draw_dist = 0x80;
            data->cooldown = g_platform_move_speed * PAL_SPEED(PER_SEC(1));
            data->active = 1;
            data->current = -1;
            return;
        }
    }
}
