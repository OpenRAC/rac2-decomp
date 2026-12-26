#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakBossVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x19];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x5];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x1C];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0xC4];
    /* 0x150 */ u8 unk_150;
    /* 0x151 */ u8 pad_151[0x1F];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x4];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ u8 pad_180[0x8];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0x5C];
    /* 0x1E8 */ f32 unk_1E8;
    /* 0x1EC */ u8 pad_1EC[0x64];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ f32 unk_254;
    /* 0x258 */ u8 pad_258[0x8];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ u8 pad_264[0x10];
    /* 0x274 */ void *unk_274;
    /* 0x278 */ u8 pad_278[0x14];
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ u8 pad_290[0x10];
    /* 0x2A0 */ f32 speed_b;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ u8 pad_2A8[0x4];
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
} SnivelakBossVars;

extern void moby_set_state(void *, s32, s32);
extern s32 g_snivelak_attach_rotation __attribute__((sda));
extern s32 g_snivelak_attach_offset __attribute__((sda));
extern s32 g_snivelak_voice_cue_count __attribute__((sda));
extern void anim_start_blended_pal(void *, s32, s32, void *);
extern u32 g_current_map_index[1];
extern float g_snivelak_angle_limit __attribute__((sda));
extern float g_snivelak_angle_rate __attribute__((sda));
extern char g_camera_l16_position[];
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern s32 FloatToInt(float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern void math_update_wrapped_angle_offset(void *, void *, void *, float, float, float);
extern void gfx_update_color_fade_pal(void *, void *);
extern void *moby_get_hit(void *, s32, s32);
extern s32 FastDecTimer(void *);
extern float moby_update_aim_target_strength_pal(void *, void *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern void DeleteMoby(void *);
extern void SetDeathBits_pal(void *, s32, s32);
extern s32 math_random_int_range(s32, s32);
extern u8 *g_linked_node_state_ptr __attribute__((nosda));
extern s32 g_frame_l16_counter[] __attribute__((sda));
extern s32 moby_pack_handle(void *);
extern u8 g_snivelak_shot_origin[] __attribute__((nosda));
extern u8 g_turret_aim_vector[] __attribute__((nosda));

/* func_L16_0040DAE0 is defined in L16_00403900.c (this unit has no $gp access for it). */

/* Arms the object the level has just spawned: the entry latch, the two measured speed
   ratios, the object's own timer, then the two children and the hero sensor. */
s32 snivelak_boss_update_pal(Moby *moby)
{
    SnivelakBossVars *vars;
    u8 *effect_slot;
    float speed_rate_a;
    float speed_rate_b;
    float zero;
    float damage;

    vars = moby->pvars;
    if (moby->state == 0) {
        if (g_current_map_index[0] == 0x10
            && (moby->uid == 0x27 || moby->uid == 0x114))
            vars->unk_2AC = 1;
        if (vars->unk_2AC != 0)
            vars->unk_28C = moby->position[2] + 300.0f;
        vars->unk_150 = 8;
        vars->unk_188 = 3;
        vars->unk_17C = 0.15000001f;
        vars->unk_2A4 = 0;
        vars->unk_170 = 0.5f;
        vars->unk_174 = 0.5f;
        if (vars->unk_24 == 0) {
            vars->unk_24 = 5;
            vars->unk_20 = 5.0f;
        }
        speed_rate_b = vars->speed_b;
        speed_rate_a = (speed_rate_b + speed_rate_b) * 0.00040000002f;
        speed_rate_b = speed_rate_b * 0.020000001f;
        vars->unk_50 = 0;
        vars->unk_88 = vars->unk_88 | 0x17;
        vars->unk_2E = 1;
        vars->unk_84 = 0.5f;
        vars->unk_54 = 1.0f;
        vars->unk_58 = 0.40000001f;
        vars->unk_5C = 0.40000001f;
        vars->unk_60 = 1.5707965f;
        vars->unk_80 = 1.5533432f;
        moby_set_controller_speed_limits(moby, speed_rate_a, speed_rate_b, 0.0025132746f, 0.25132746f);
        moby_set_state(moby, 1, 0);
        if (moby->next_seq != 0)
            anim_start_blended_pal(moby, 0, 0, 0);
        vars->unk_48 = FloatToInt(17.0f);
        vars->unk_4A = FloatToInt(32.0f);
    }
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_l16_position) < 24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x16;
        }
    }
    math_update_wrapped_angle_offset(moby, (u8 *)vars + 0x284, (u8 *)vars + 0x278, g_snivelak_angle_limit,
                  g_snivelak_angle_rate * 0.0003490659f, -1.0f);
    gfx_update_color_fade_pal(moby, (u8 *)vars + 0x140);
    effect_slot = moby_get_hit(moby, 0x10000, 0);
    if (FastDecTimer((u8 *)vars + 0x26) == 0)
        effect_slot = 0;
    if (effect_slot != 0) {
        float effect_strength = *(float *)(effect_slot + 0x2C);

        if (vars->unk_1E8 != 0.0f
            && *(u8 **)(effect_slot + 0x20) != 0
            && moby->oclass == *(s16 *)(*(u8 **)(effect_slot + 0x20) + 0xAA))
            *(float *)(effect_slot + 0x2C) = effect_strength * vars->unk_1E8;
        moby->hit_slot = MOBY_NO_HIT;
    }
    damage = moby_update_aim_target_strength_pal(moby, effect_slot);
    moby->hit_slot = MOBY_NO_HIT;
    vars->unk_20 = vars->unk_20 - damage;
    if ((float)vars->unk_24 * 0.33000001f <= damage || vars->unk_20 <= 0.0f) {
        if (moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 2);
        moby_set_state(moby, 9, 3);
    }
    if (vars->unk_2E == 2) {
        DeleteMoby(vars->unk_274);
        SetDeathBits_pal(moby, 0, 3);
        return 1;
    }
    zero = 0.0f;
    vars->unk_260 = weapon_select_aim_target(moby, vars->unk_250, vars->unk_254, zero, 0, 0);
    vars->unk_2B4 = weapon_select_aim_target(moby, vars->unk_2B0, zero, zero, 0, 0);
    return 0;
}
