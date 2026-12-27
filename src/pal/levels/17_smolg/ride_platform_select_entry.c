#include "common.h"
#include "pvars/ride_platform.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hero.h"

extern LevelPath *g_paths_l17[];
extern float g_platform_move_speed __attribute__((sda));
/* Checks the five entry slots of a ride platform. When one is selected, the platform moves to
   that slot's start point, turns to face along it and switches to its moving state (PAL: 50 Hz
   timings). */
void ride_platform_select_entry_pal(Moby *self) {
    RidePlatformVars *data = self->pvars;
    LevelPath *target;
    int i;
    for (i = 0; i < 5; i++) {
        if ((data->triggers[i] != -1 || data->selection == i) &&
            (IsPointInCuboid(g_hero.motion.pos, data->triggers[i]) || data->selection == i)) {
            self->collision = self->pclass->collision;
            self->flags = (self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            self->collision = self->pclass->collision;
            if (data->entry_paths[i] != -1) {
                target = g_paths_l17[data->entry_paths[i]];
                qcopy(self->position, target->points);
                self->rot[2] = fast_arc_tan(target->points[1].x - self->position[0], target->points[1].y - self->position[1]);
            } else if (data->middle_paths[i] != -1) {
                if (vec_distance_xy(self->position, g_paths_l17[data->middle_paths[i]]->points) > 2.0f) {
                    target = g_paths_l17[data->middle_paths[i]];
                    qcopy(self->position, target->points);
                    self->rot[2] = fast_arc_tan(target->points[1].x - self->position[0], target->points[1].y - self->position[1]);
                }
            }
            self->command = i;
            self->state = 2;
            self->draw_dist = 0x80;
            data->speed_squared = g_platform_move_speed * PAL_SPEED(PER_SEC(1));
            data->path_point = 1;
            data->selection = -1;
            return;
        }
    }
}
