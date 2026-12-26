#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateTodanoShuttlePlatformVars {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u32 unk_70;
    /* 0x74 */ u8 pad_74[0x68];
    /* 0xDC */ u32 unk_DC;
    /* 0xE0 */ u8 pad_E0[0x8];
    /* 0xE8 */ s32 cuboid_index;
    /* 0xEC */ s32 extent;
    /* 0xF0 */ u8 pad_F0[0x40];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ s32 timer;
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ f32 unk_140;
} UpdateTodanoShuttlePlatformVars;

typedef union {
    f32 f[4];
    u32 q __attribute__((mode(TI)));
} VecDDA8;

extern u8 *D_L12_001B2E9C_gp SDATA(D_L12_001B2E9C);
typedef struct {
    u8 pad[0x38];
    f32 z;
    u8 pad3C[0x44];
} NodeDDA8;
extern NodeDDA8 *g_path_waypoint_table;
extern NodeDDA8 *D_L12_001B2F8C_gp SDATA(D_L12_001B2F8C);
extern s32 g_frame_l12_counter;
extern s32 D_L12_001B29C8_gp SDATA(D_L12_001B29C8);
extern f32 g_speed_gate_braking SDATA(D_L12_001B1DE8);
extern f32 g_speed_gate_limit SDATA(D_L12_001B1DF8);
extern f32 g_speed_gate_distance SDATA(D_L12_001B1DE0);
extern s32 g_speed_gate_direction_flag SDATA(D_L12_001B1DE4);
extern s32 g_speed_gate_first_value SDATA(D_L12_001B1DF0);
extern s32 g_speed_gate_second_value;
/* Integer and FP argument order is preserved independently by the EE ABI. */
extern void pushable_moby_update(void *, void *, f32, f32, f32, s32);
extern void moby_update_empty_alt(void *);
extern s32 IsPointInCuboid(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern f32 FastVecDot(void *, void *);
extern f32 math_fabs(f32);
extern void math_approach_target_with_braking(void *, f32, f32, f32, f32);
extern void vec_scale_to_length(void *, void *, f32);
extern f32 fast_vec_dist(void *, void *);
extern s32 fast_dec_word_timer(void *);
extern f32 IntToFloat(s32);
extern s32 PulseColor(s32, s32, f32);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* Moves between the two node-relative endpoints and pauses before reversing. */
void UpdateTodanoShuttlePlatform(Moby *self)
{
    UpdateTodanoShuttlePlatformVars *vars = self->pvars;
    f32 oldPos[4] __attribute__((aligned(16)));
    f32 oldRot[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    VecDDA8 motion;
    VecDDA8 temp;
    f32 work[4] __attribute__((aligned(16)));
    f32 speed, oldSpeed, angle;
    s32 *node_ids, i;

    vars->unk_70|=2;
    qcopy(oldPos, self->position);
    qcopy(oldRot, self->rot);
    switch (self->state) {
    case 0:
        self->flags|=MOBY_IS_TARGET;
        vars->unk_DC|=1;
        self->state=1;
        vars->unk_140=vars->unk_13C=g_speed_gate_limit;
        break;
    case 1:
        {
            s32 delay;

            /* The compiler retains this short delay and pads its loop. */
            for (delay = 0; delay < 2; delay++) {}
        }
        pushable_moby_update(self, (u8 *)vars + 0x50, 1.5f, 1.5f, 0.1f, vars->extent);
        node_ids=(s32 *)((u8 *)vars + 0xE0);
        for (i = 0; i < 2; i++, node_ids++) {
            if (*node_ids != -1)
                moby_update_empty_alt(D_L12_001B2E9C_gp + (*node_ids << 8));
        }
        if (vars->cuboid_index!=-1 && IsPointInCuboid(self->position, vars->cuboid_index)) {
            vars->timer=60;
            moby_set_state(self, 3,-1);
            self->flags&=~MOBY_IS_TARGET;
            vars->unk_130=1.0f;
        }
        break;
    case 2:
        temp.q = 0;
        temp.f[0]=vars->unk_130;
        motion.q=temp.q;
        matrix_mul_vec3(&motion, &motion, &g_path_waypoint_table[vars->cuboid_index]);
        FastVecAdd(&motion, &motion,(u8 *)&g_path_waypoint_table[vars->cuboid_index]+0x30);
        speed=vec_distance_xy(self->position, &motion);
        if (g_hero.ground_moby!=self && g_frame_l12_counter%30==0) {
            FastVecSub(&temp, self->position, &motion);
            angle=FastVecDot(&temp, g_hero.motion.displacement);
            if (math_fabs(angle)<vars->unk_134*0.9f) {
                if (vars->unk_13C>3.0f) vars->unk_13C-=0.5f;
                if (vars->unk_140<9.0f) vars->unk_140+=0.5f;
            } else {
                if (vars->unk_13C<9.0f) vars->unk_13C+=0.5f;
                if (vars->unk_140>3.0f) vars->unk_140-=0.5f;
            }
        }
        oldSpeed=vars->unk_134;
        math_approach_target_with_braking(&vars->unk_134, speed, vars->unk_13C*0.00027777778f, vars->unk_140*0.00027777778f, g_speed_gate_braking*0.016666668f);
        FastVecSub(delta, &motion, self->position);
        delta[2]=0;
        vec_scale_to_length(delta, delta, vars->unk_134);
        qcopy(&temp, g_hero.motion.pos);
        if (math_fabs(temp.f[2]-g_path_waypoint_table[vars->cuboid_index].z)<2.5f)
            temp.f[2]=D_L12_001B2F8C_gp[vars->cuboid_index].z;
        if (IsPointInCuboid(&temp, vars->cuboid_index)) {
            FastVecSub(work, &temp, self->position);
            {
                s32 positive;

                if (FastVecDot(work, delta) >= 0.0f)
                    positive = 1;
                else
                    positive = 0;
                if (positive == g_speed_gate_direction_flag &&
                    fast_vec_dist(&temp, self->position) < g_speed_gate_distance) {
                    vars->unk_134 = oldSpeed;
                    break;
                }
            }
        }
        FastVecAdd(self->position, self->position, delta);
        if (speed<0.01f) {
            vars->timer=60;
            vars->unk_130=-vars->unk_130;
            moby_set_state(self, 3,-1);
        }
        break;
    case 3:
        if (fast_dec_word_timer(&vars->timer)) moby_set_state(self, 2,-1);
        break;
    }
    if (self->in_view) {
        angle=IntToFloat(D_L12_001B29C8_gp%60);
        {
            f32 denominator = IntToFloat(60);

            angle *= 6.2831855f;
            {
                s32 first = g_speed_gate_first_value;
                s32 second = g_speed_gate_second_value;

                angle /= denominator;
                self->glow_color = PulseColor(first, second, angle - 3.1415927f);
            }
        }
    }
    FastVecSub(delta, self->position, oldPos);
    mat_combine_and_store((u8 *)vars + 0xA0, delta, oldRot, self->rot);
}
