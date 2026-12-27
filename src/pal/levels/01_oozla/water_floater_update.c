#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/water_floater.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern u8 g_str_water_floater_debug[];
extern float g_water_floater_scale __attribute__((sda));
extern float g_water_floater_angle_a __attribute__((sda));
extern float g_water_floater_angle_b __attribute__((sda));
extern float g_water_floater_speed __attribute__((sda));
extern float g_water_floater_limit __attribute__((sda));
extern float g_water_floater_push_radius __attribute__((sda));
extern void STUB_printf(void *,int,int);
extern float level_get_water_height_pal(void);
extern float math_step_damped_spring_pal(float *,float *,float,float,float,float);

/* Initializes a floating object and keeps its motion above the water surface. */
void water_floater_update_pal(Moby *moby)
{
    WaterFloaterVars *vars = moby->pvars;
    float snapshots[2][4] __attribute__((aligned(16)));
    float push_vec[4] __attribute__((aligned(16)));
    float water_height, hero_distance, delta;

    if (!vars) {
        STUB_printf(g_str_water_floater_debug, moby->oclass, moby->uid);
        return;
    }
    switch (moby->state) {
    case 0:
        if (level_get_water_height_pal() > 0.0f) {
            vars->tilt_phase = math_random_angle();
            vars->turn_phase = math_random_angle();
            vars->height_offset = 0.02f;
            qcopy(vars, moby->position);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        /* Retail takes two position snapshots before updating movement. */
        vec_copy(snapshots[0], moby->position);
        vec_copy(snapshots[1], snapshots[0]);
        water_height = level_get_water_height_pal();
        moby_wobble(moby, &vars->tilt_phase, &vars->turn_phase, g_water_floater_scale,
                      g_water_floater_angle_a * PAL_SPEED(DEG_PER_SEC(1)),
                      g_water_floater_angle_b * PAL_SPEED(DEG_PER_SEC(1)));
        math_step_damped_spring_pal(moby->position, (float *)vars->velocity, vars->goal_x,
                          g_water_floater_speed * PAL_ACCEL(PER_SEC_SQ(1)), g_water_floater_limit, 3.0f);
        math_step_damped_spring_pal(&moby->position[1], (float *)(&vars->velocity[1]), vars->goal_y,
                          g_water_floater_speed * PAL_ACCEL(PER_SEC_SQ(1)), g_water_floater_limit, 3.0f);
        hero_distance = vec_distance_xy(moby->position, g_hero.motion.pos);
        if (hero_distance < g_water_floater_push_radius &&
            g_hero.motion.pos[2] < moby->position[2] + 0.8f) {
            FastVecSub(push_vec, moby->position, g_hero.motion.pos);
            push_vec[2] = 0;
            vec_scale_to_length(push_vec, push_vec, (g_water_floater_push_radius - hero_distance) * 0.08f);
            FastVecAdd(moby->position, moby->position, push_vec);
        }
        delta = water_height + vars->height_offset - moby->position[2];
        if (delta > 0.060000002f)
            delta = 0.060000002f;
        else if (delta < -0.060000002f)
            delta = -0.060000002f;
        moby->position[2] += delta;
        break;
    }
}
