#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "pvars/enemy_hoverbike.h"
#include "pvars/hoverbike_racer.h"
#include "game/render.h"
#include "globals/racer_trail_entry.h"

extern Moby *g_moby_pool_start_l04;
extern LevelPath *g_paths_l04[];
extern int g_current_lap[] __attribute__((sda));
extern int g_race_time_ticks[] __attribute__((sda));

/* Collects the racers, sorts their recorded times, and records each rank and
   the next racer in the ordered list. */
void race_sort_racers_by_finish_time(Moby *player) {
    Moby *racers[24], **next_racer;
    HoverbikeRacerVars *vars = player->pvars;
    Moby *racer;
    EnemyHoverbikeVars *racer_vars;
    LevelPath *route;
    int *racer_slot = vars->racers;
    int i, j, racer_count = 1, finish_a, finish_b, slots_left;
    float length, distance;

    next_racer = racers + 1;
    vars->first_racer = player;
    racers[0] = player;
    for (slots_left = 19; slots_left >= 0; slots_left--, racer_slot++) {
        if (*racer_slot != -1) {
            racer = &g_moby_pool_start_l04[*racer_slot];
            racer_vars = racer->pvars;
            *next_racer++ = racer;
            racer_count++;
            if (racer_vars->finish_time == 0) {
                route = g_paths_l04[vars->primary];
                length = (float)route->count * route->points[0].w;
                distance = length - racer_vars->race_distance +
                           length * (float)(g_current_lap[0] - racer_vars->lap);
                if (distance <= 0.0f) {
                    distance = math_random_float_range(10.0f, 20.0f);
                }
                racer_vars->finish_time = FloatToInt(distance * 3.0f);
                if (racer_vars->finish_time < 6) {
                    racer_vars->finish_time = 6;
                }
                racer_vars->finish_time += g_race_time_ticks[0];
            }
        }
    }
    {
        int i;
        for (i = 0; i < racer_count - 1; i++) {
            for (j = 0; j < racer_count - i - 1; j++) {
                finish_a = 0;
                finish_b = 0;
                {
                    Moby *racer = racers[j];
                    if (racer->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
                        finish_a = g_race_time_ticks[0];
                    } else if (racer->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) {
                        finish_a = ((EnemyHoverbikeVars *)racer->pvars)->finish_time;
                    }
                }
                {
                    Moby *racer = racers[j + 1];
                    if (racer->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
                        finish_b = g_race_time_ticks[0];
                    } else if (racer->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) {
                        finish_b = ((EnemyHoverbikeVars *)racer->pvars)->finish_time;
                    }
                }
                if (finish_b < finish_a) {
                    Moby *racer = racers[j];
                    racers[j] = racers[j + 1];
                    racers[j + 1] = racer;
                }
            }
        }
    }
    vars->first_racer = racers[0];
    for (i = 0; i < racer_count; i++) {
        Moby *racer;
        EnemyHoverbikeVars *racer_vars;
        racer = racers[i];
        if (racer->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
            vars->place = i + 1;
            if (i == racer_count - 1) {
                vars->next_racer = 0;
            } else {
                vars->next_racer = racers[i + 1];
            }
        } else if (racer->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) {
            racer_vars = racer->pvars;
            racer_vars->place = i + 1;
            if (i == racer_count - 1) {
                racer_vars->next_racer = 0;
            } else {
                racer_vars->next_racer = racers[i + 1];
            }
        }
    }
}

/* Copies one quadword (16 bytes) from src to dst. */

extern RacerTrailEntry g_racer_trail_pool[] __attribute__((sda));
extern int g_race_bike_mode __attribute__((sda));
extern void *g_race_controller __attribute__((sda));
extern void trail_update_active_entries(void *);
/* Moves the trails left behind by the racers: drops them to the ground, ages them, adds new points and fades finished ones away. */
void racer_update_trails(void)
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
            gravity = PER_SEC_SQ(7);
            point = trail->points[j];
            age = &trail->ages[j];
            velocity = trail->velocities[j];
            /* velocities[j][2], addressed from the point as retail does. */
            if ((*age)++ > 10)
                ((float *)((char *)point + 0x80))[2] -= gravity;
            impulse_scale = 1.0f;
            impulse_scale -= (*age - 5) * 0.01f;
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
                    trail->lifetime * PER_SEC(2));
            }
        }
    }
    gfx_add_draw_callback_first(trail_update_active_entries, g_race_controller);
}
