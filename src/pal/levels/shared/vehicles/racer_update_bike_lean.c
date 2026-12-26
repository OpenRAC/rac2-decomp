#include "include_asm.h"

#include "common.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void FastVecSub(void *, void *, void *);
extern float func_L00_002EE290(void *);
extern float math_fabs(float);
extern float math_approach_with_velocity(void *, void *, float, float, float, float, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void func_PAL_002A0F68(void *);
extern void func_002A0F48(void *);
extern void *moby_spawn_at_parent_pose(void *, int, float);
extern int vec_apply_scaled_value(void *, float);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void bike_animate_boost_flame_streak(void *);
extern void *part_spawn_object_following_effect(void *, void *, unsigned int, float, int, int, float, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern float func_L00_002EE290(void *);
extern void emit_trail_effects_pal(void *, void *, void *, float);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void FastVecSub(void *, void *, void *);

/* Leans the bike into its turns, keeps its child (rider) moby posed on it, and draws the boost flame and the race-item effect. */
void racer_update_bike_lean_pal(Moby *moby, EnemyHoverbikeVars *vars)
{
    float point[4];
    float end[4];
    float total = vars->speed_138 + vars->unk_13C;
    float a, b, c, angle, factor;
    if (total < 0.10000001f) total = 0.10000001f;
    a = vars->unk_130 * 11.459153f;
    b = total * 2.2573361f;
    c = vars->unk_130 * 23.873238f;
    a = a * math_fabs(a);
    c = 1.0f - (1.0f - c) * (1.0f - c);
    if (b > 1.0f) b = 1.0f;
    if (vars->target_roll != 0.0f) {
        if (math_fabs(moby->rot[0] - vars->target_roll) < 0.003f) vars->target_roll = 0.0f;
        factor = vars->rate_scale;
        angle = vars->target_roll;
    } else {
        factor = 1.0f;
        angle = (factor - b) * a + b * c;
        if (angle > factor) angle = factor;
        if (angle < -1.0f) angle = -1.0f;
        angle *= -0.52359885f;
    }
    math_approach_with_velocity(moby->rot, (unsigned char *)vars + 0x128, angle, factor * 0.050400004f, 0.648f, factor * 0.03316126f, 0);
    if ((unsigned char *)vars->child) {
        Moby *child = (unsigned char *)vars->child;
        if ((child->anim_flags & 2) && child->seq) anim_start_blended_pal(child, 0, 0, 2);
        *(short *)((unsigned char *)vars->child + 0x32) = 30;
        ((unsigned char *)vars->child)[0x31] = 1;
        *(VecQuad *)((unsigned char *)vars->child + 0x10) = *(VecQuad *)moby->position;
        *(VecQuad *)((unsigned char *)vars->child + 0xf0) = *(VecQuad *)moby->rot;
        ((unsigned char *)vars->child)[0x30] = 0;
        func_PAL_002A0F68((void *)vars->child);
        func_002A0F48((void *)vars->child);
        *(unsigned short *)((unsigned char *)vars->child + 0x34) |= 6;
    } else vars->child = moby_spawn_at_parent_pose(moby, 0x8ef, 0.25f);
    if (((unsigned char *)vars->target)[0xbc] == 5) {
        if (vec_apply_scaled_value(moby, 20.0f) != -1) {
            gfx_add_draw_callback_third(bike_animate_boost_flame_streak, moby);
            part_spawn_object_following_effect(vars->unk_200, moby, 0x3096ffff, 94500.0f, -1, 0, 0.01f, 2, 0, -1);
            part_spawn_object_following_effect(vars->unk_210, moby, 0x3096ffff, 94500.0f, -1, 0, 0.01f, 2, 0, -1);
            part_spawn_object_following_effect(vars->unk_220, moby, 0x3096ffff, 94500.0f, -1, 0, 0.01f, 2, 0, -1);
        }
    }
    if (vars->unk_244) {
        FastVecSub(point, (unsigned char *)vars->target + 0x10, moby->position);
        if (func_L00_002EE290(point) < 100.0f) {
            *(VecQuad *)(point) = *(VecQuad *)moby->position;
            point[2] -= 0.25f;
            *(VecQuad *)(end) = *(VecQuad *)moby->position;
            emit_trail_effects_pal(moby, end, vars->unk_0D0, vars->speed_138 + vars->unk_13C);
        }
    }
}


