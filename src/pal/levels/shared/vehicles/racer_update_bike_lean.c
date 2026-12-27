#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"

#include "pvars/enemy_hoverbike.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/particles.h"
#include "game/vehicles.h"
extern float vector_length_sq(void *);
extern float math_approach_with_velocity(void *, void *, float, float, float, float, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void func_PAL_002A0F68(void *);
extern int vec_apply_scaled_value(void *, float);
extern void *part_spawn_object_following_effect(void *, void *, unsigned int, float, int, int, float, int, int, int);
extern float vector_length_sq(void *);
extern void emit_trail_effects_pal(void *, void *, void *, float);

/* Leans the bike into its turns, keeps its child (rider) moby posed on it, and draws the boost flame and the race-item effect. */
void racer_update_bike_lean_pal(Moby *moby, EnemyHoverbikeVars *vars)
{
    float offset[4];
    float end[4];
    float speed = vars->speed_138 + vars->effect_speed;
    float steer_term, speed_factor, steer_blend, angle, factor;
    if (speed < PAL_SPEED(PER_SEC(5))) speed = PAL_SPEED(PER_SEC(5));
    steer_term = vars->turn_speed * 11.459153f;
    speed_factor = speed * 2.2573361f;
    steer_blend = vars->turn_speed * 23.873238f;
    steer_term = steer_term * math_fabs(steer_term);
    steer_blend = 1.0f - (1.0f - steer_blend) * (1.0f - steer_blend);
    if (speed_factor > 1.0f) speed_factor = 1.0f;
    if (vars->target_roll != 0.0f) {
        if (math_fabs(moby->rot[0] - vars->target_roll) < 0.003f) vars->target_roll = 0.0f;
        factor = vars->rate_scale;
        angle = vars->target_roll;
    } else {
        factor = 1.0f;
        angle = (factor - speed_factor) * steer_term + speed_factor * steer_blend;
        if (angle > factor) angle = factor;
        if (angle < -1.0f) angle = -1.0f;
        angle *= -DEG(30);
    }
    math_approach_with_velocity(moby->rot, &vars->roll_velocity, angle, factor * PAL_ACCEL(0.035f), 0.648f, factor * 0.03316126f, 0);
    if ((unsigned char *)vars->child) {
        Moby *child = (unsigned char *)vars->child;
        if ((child->anim_flags & MOBY_ANIM_ENDED) && child->seq) anim_start_blended_pal(child, 0, 0, 2);
        vars->child->draw_dist = 30;
        ((unsigned char *)vars->child)[0x31] = 1;
        vec_copy(vars->child->position, moby->position);
        vec_copy(vars->child->rot, moby->rot);
        ((unsigned char *)vars->child)[0x30] = 0;
        func_PAL_002A0F68(vars->child);
        refresh_moby_spatial_bounds(vars->child);
        vars->child->flags |= MOBY_NO_UPDATE | MOBY_NO_BOUNDS;
    } else vars->child = moby_spawn_at_parent_pose(moby, MOBY_CLASS_ENEMY_HOVERBIKE_RACER, 0.25f);
    if (((unsigned char *)vars->target)[0xbc] == 5) {
        if (vec_apply_scaled_value(moby, 20.0f) != -1) {
            gfx_add_draw_callback_third(bike_animate_boost_flame_streak, moby);
            part_spawn_object_following_effect(vars->left_trail, moby, 0x3096ffff, 94500.0f, -1, 0, 0.01f, 2, 0, -1);
            part_spawn_object_following_effect(vars->right_trail, moby, 0x3096ffff, 94500.0f, -1, 0, 0.01f, 2, 0, -1);
            part_spawn_object_following_effect(vars->middle_trail, moby, 0x3096ffff, 94500.0f, -1, 0, 0.01f, 2, 0, -1);
        }
    }
    if (vars->near_hero) {
        FastVecSub(offset, vars->target->position, moby->position);
        if (vector_length_sq(offset) < 100.0f) {
            vec_copy((offset), moby->position);
            offset[2] -= 0.25f;
            vec_copy((end), moby->position);
            emit_trail_effects_pal(moby, end, vars->velocity, vars->speed_138 + vars->effect_speed);
        }
    }
}
