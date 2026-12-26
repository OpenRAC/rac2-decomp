#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WaterFloaterVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x18];
    /* 0x20 */ f32 tilt_phase;
    /* 0x24 */ f32 turn_phase;
    /* 0x28 */ f32 unk_28;
} WaterFloaterVars;

typedef int Snapshot128 __attribute__((mode(TI)));
extern u8 g_str_water_floater_debug[];
extern float g_water_floater_scale __attribute__((sda));
extern float g_water_floater_angle_a __attribute__((sda));
extern float g_water_floater_angle_b __attribute__((sda));
extern float g_water_floater_speed __attribute__((sda));
extern float g_water_floater_limit __attribute__((sda));
extern float g_water_floater_push_radius __attribute__((sda));
extern void STUB_printf(void *,int,int);
extern float level_get_water_height(void);
extern float math_random_angle(void);
extern void moby_set_state(void *,int,int);
extern void moby_scale_owner_words_by_angles(void *,void *,void *,float,float,float);
extern float math_step_damped_spring(float *,float *,float,float,float,float);
extern float vec_distance_xy(void *,void *);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
/* Initializes a floating object and keeps its motion above the water surface. */
/* Drifts on the water, bobbing with the waves. It is nudged aside when the hero gets close. */
void water_floater_update(Moby *moby)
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
        if (level_get_water_height() > 0.0f) {
            vars->tilt_phase = math_random_angle();
            vars->turn_phase = math_random_angle();
            vars->unk_28 = 0.02f;
            qcopy(vars, moby->position);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        /* Retail takes two position snapshots before updating movement. */
        *(Snapshot128 *)snapshots[0] = *(Snapshot128 *)moby->position;
        *(Snapshot128 *)snapshots[1] = *(Snapshot128 *)snapshots[0];
        water_height = level_get_water_height();
        moby_scale_owner_words_by_angles(moby, &vars->tilt_phase, &vars->turn_phase, g_water_floater_scale,
                      g_water_floater_angle_a * 0.00029088825f,
                      g_water_floater_angle_b * 0.00029088825f);
        math_step_damped_spring(moby->position, (float *)((u8 *)vars + 0x10), *(float *)vars,
                          g_water_floater_speed * 0.00027777778f, g_water_floater_limit, 3.0f);
        math_step_damped_spring(&moby->position[1], (float *)((u8 *)vars + 0x14), vars->unk_04,
                          g_water_floater_speed * 0.00027777778f, g_water_floater_limit, 3.0f);
        hero_distance = vec_distance_xy(moby->position, g_hero.motion.pos);
        if (hero_distance < g_water_floater_push_radius &&
            g_hero.motion.pos[2] < moby->position[2] + 0.8f) {
            FastVecSub(push_vec, moby->position, g_hero.motion.pos);
            push_vec[2] = 0;
            vec_scale_to_length(push_vec, push_vec, (g_water_floater_push_radius - hero_distance) * 0.08f);
            FastVecAdd(moby->position, moby->position, push_vec);
        }
        delta = water_height + vars->unk_28 - moby->position[2];
        if (delta > 0.050000004f)
            delta = 0.050000004f;
        else if (delta < -0.050000004f)
            delta = -0.050000004f;
        moby->position[2] += delta;
        break;
    }
}
