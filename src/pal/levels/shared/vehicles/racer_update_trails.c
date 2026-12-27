#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "globals/racer_trail_entry.h"
#include "pvars/hoverbike_racer.h"

/* racer_update_trails_pal, the PAL copy of racer_update_trails: the same C. */

/* Collects the racers, sorts their recorded times, and records each rank and
   the next racer in the ordered list. */

extern RacerTrailEntry g_racer_trail_pool[] __attribute__((sda));
extern int g_race_bike_mode __attribute__((sda));
extern void *g_race_controller __attribute__((sda));
extern void trail_update_active_entries(void *);
/* Moves the trails left behind by the racers: drops them to the ground, ages them, adds new points and fades finished ones away (PAL). */
void racer_update_trails_pal(void)
{
    float offset[4] __attribute__((aligned(16)));
    float floor_z, impulse_scale;
    RacerTrailEntry *trail;
    float *point, *velocity;
    float gravity;
    short *age;
    int i, j, count;
    Moby *owner;
    for (i = 0; i < 140; i++) {
        trail = &g_racer_trail_pool[i];
        if (!trail->active)
            continue;
        owner = trail->owner;
        count = trail->count;
        if (owner->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
            /* Through a pointer, as retail keeps the &g_hero base in a register. */
            floor_z = g_hero.ground_z + 0.1f;
        } else {
            floor_z = owner->position[2] - 0.25f;
        }
        for (j = 0; j < count; j++) {
            float widthStep = 0.0009f;
            gravity = PAL_ACCEL(PER_SEC_SQ(7));
            point = trail->points[j];
            age = &trail->ages[j];
            velocity = trail->velocities[j];
            /* velocities[j][2], addressed from the point as retail does. */
            if ((*age)++ > 8)
                ((float *)((char *)point + 0x80))[2] -= gravity;
            impulse_scale = 1.0f;
            impulse_scale -= (*age - 4) * 0.01f;
            FastVecAdd(point, point, velocity);
            FastVecScale(offset, trail->impulse, impulse_scale);
            FastVecAdd(point, point, offset);
            if (point[2] < floor_z) {
                point[2] = floor_z;
                trail->landed[j] = 1;
            }
            point[3] = trail->ages[0] * widthStep + 0.01f + *age * widthStep;
        }
        if (count < 8 &&
            ((((Moby *)trail->owner)->oclass == MOBY_CLASS_HOVERBIKE_RACE && g_race_bike_mode) ||
             (((Moby *)trail->owner)->oclass == MOBY_CLASS_ENEMY_HOVERBIKE &&
              ((HoverbikeRacerVars *)((Moby *)trail->owner)->pvars)->course_mobys[2]))) {
            if (trail->ages[count - 1] < 3)
                continue;
            point = trail->points[count];
            matrix_mul_vec3(offset, trail->origin, trail->owner->rot_rows[0]);
            FastVecAdd(point, trail->offset, offset);
            FastVecAdd(point, point, trail->impulse);
            qcopy(trail->velocities[count], offset);
            point[3] = 0.005f;
            trail->ages[count] = 0;
            trail->count++;
        } else if (trail->landed[count - 1] == 1) {
            if (fast_dec_word_timer(&trail->lifetime)) {
                trail->active = 0;
            } else {
                trail->colour = FastTweenColor(0x00858585, 0x80858585,
                    trail->lifetime * 0.04f);
            }
        }
    }
    gfx_add_draw_callback_first(trail_update_active_entries, g_race_controller);
}
