#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YetiVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x3];
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 pad_2A[0x4];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x14];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x5];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x1C];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0xC8];
    /* 0x150 */ u8 unk_150;
    /* 0x151 */ u8 unk_151;
    /* 0x152 */ u8 pad_152[0x4];
    /* 0x156 */ u8 unk_156;
    /* 0x157 */ u8 pad_157[0x19];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x4];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ u8 pad_180[0x8];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0x2B];
    /* 0x1B7 */ u8 unk_1B7;
    /* 0x1B8 */ u8 pad_1B8[0x58];
    /* 0x210 */ f32 range[4];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ u8 pad_230[0x38];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ u8 pad_26C[0x4];
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ u8 pad_274[0x4];
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ s32 unk_27C;
} YetiVars;

extern void moby_set_state(void *, int, int);
extern int g_active_yeti_count __attribute__((sda));
extern int g_frame_l19_counter;
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern float coll_probe_ground_height_below(void *, int, float);
extern float math_random_signed_float_range(float, float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void group_mark_entities(void *);
extern int weapon_select_aim_target(void *, int, float, float, void *, int);

/* Sets up a Y.E.T.I. on its first frame (speed, turning and size). Returns 1 when the Y.E.T.I. is done and should be removed. (PAL version) */
int yeti_init_stats_pal(Moby *moby)
{
    YetiVars *vars = moby->pvars;
    if (moby->state == 0) {
        g_active_yeti_count = 0;
        vars->unk_48 = FloatToInt(15.0f);
        vars->unk_4A = FloatToInt(14.4f);
        vars->unk_29 = 1;
        if (math_random_int_below(2)) moby->flags|=MOBY_MIRRORED;
        moby->scale*=1.45f;
        moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        moby->flags = (moby->flags|MOBY_HIDDEN)&~MOBY_IS_TARGET;
        moby->in_view = 0;
        moby->collision = 0;
        vars->unk_268 = 0;
        vars->unk_270 = math_random_signed_float_range(5.0f, 25.0f)*0.0174532942474f;
        qcopy(vars->range, moby->position);
        vars->unk_150 = 25;
        vars->unk_188 = 3;
        vars->unk_156 = 9;
        vars->unk_151 = 14;
        vars->unk_17C = 0.15f;
        vars->unk_30 = 1.5f;
        vars->unk_170 = 0.5f;
        vars->unk_174 = 0.5f;
        vars->unk_1B7 = 1;
        vars->unk_2E = 1;
        if (vars->unk_24 == 0) {
            vars->unk_24 = 1;
            vars->unk_20 = 1.0f;
        }
        vars->unk_84 = 0.5f;
        vars->unk_54 = 0.8f;
        vars->unk_50 = 1.0f;
        vars->unk_58 = 0.75f;
        vars->unk_5C = 0.75f;
        vars->unk_60 = 1.57079648972f;
        vars->unk_80 = 0.52359885f;
        moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.010053098f, 1.0053098f);
        moby_set_state(moby, 1, 0);
        if (moby->next_seq != 12) anim_start_blended_pal(moby, 12, 0, 0);
    }
    if (vars->unk_2E == 2) {
        g_active_yeti_count--;
        return 1;
    }
    if (moby_apply_damage_to_object_pal(moby, (char *)vars + 0x140, 0)) group_mark_entities(moby);
    if (g_frame_l19_counter >= 6) {
        vars->unk_278 = weapon_select_aim_target(moby, vars->unk_228, vars->unk_22C, 10.0f, vars->range, 0);
        vars->unk_27C = weapon_select_aim_target(moby, vars->unk_220, vars->unk_224, 10.0f, vars->range, 0);
    }
    return 0;
}
