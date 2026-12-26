#include "common.h"
#include "structs/moby.h"
#include "pvars/snivelak_turret.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakSwitchFlyVars {
    /* 0x00 */ u8 pad_00[0x1F0];
    /* 0x1F0 */ void *unk_1F0;
    /* 0x1F4 */ u8 pad_1F4[0x70];
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 unk_274;
} SnivelakSwitchFlyVars;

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

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakPartVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x1CA];
    /* 0x1F0 */ void *unk_1F0;
    /* 0x1F4 */ u8 pad_1F4[0x44];
    /* 0x238 */ void *unk_238;
    /* 0x23C */ void *unk_23C;
    /* 0x240 */ u8 pad_240[0x2C];
    /* 0x26C */ s32 unk_26C;
} SnivelakPartVars;

typedef int TI128 __attribute__((mode(TI)));


extern void moby_set_state(void *, s32, s32);

extern void euler_rotation_basis(void *, void *);

extern void multiply_matrix3x3(void *, void *, void *);

extern void transform_vector(void *, void *, void *);

extern s32 g_snivelak_attach_rotation __attribute__((sda));

extern s32 g_snivelak_attach_offset __attribute__((sda));

extern s32 g_snivelak_voice_cue_count __attribute__((sda));

extern char g_hero_l16_moby[] __attribute__((nosda));

extern float g_snivelak_hover_height_offset __attribute__((sda));

extern float g_snivelak_hover_limit __attribute__((nosda));

extern void anim_start_blended(void *, s32, s32, void *);

extern u32 g_current_map_index[1];

extern float g_snivelak_angle_limit __attribute__((sda));

extern float g_snivelak_angle_rate __attribute__((sda));

extern char g_camera_l16_position[];

extern void moby_set_controller_speed_limits(void *, float, float, float, float);

extern s32 FloatToInt(float);

extern float fast_vec_dist(void *, void *);

extern void moby_update_ground_check(void *);

extern void math_update_wrapped_angle_offset(void *, void *, void *, float, float, float);

extern void gfx_update_color_fade(void *, void *);

extern void *moby_get_hit(void *, s32, s32);

extern s32 FastDecTimer(void *);

extern float moby_update_aim_target_strength(void *, void *);

extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);

extern void DeleteMoby(void *);

extern void SetDeathBits(void *, s32, s32);


extern float math_interpolate_between_limits(s32, s32, float, float);

extern void vec_store_transformed_entry(void *, s32, void *, float, float);

extern void moby_init_child_from_parent(void *, void *);

extern void math_approach_target_with_braking(void *, float, float, float, float);

extern char *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, float, float,
                          s32, s32, s32, s32);

extern char g_snivelak_voice_cues[] __attribute__((nosda));

extern char g_str_snivelak_voice_debug_a[] __attribute__((nosda));

extern char g_str_snivelak_voice_debug_b[] __attribute__((nosda));

extern void STUB_printf(void *);

extern s32 snd_resume_music_stream(void);

extern int fast_dec_word_timer(void *);

extern void snd_play_unplayed_voice_line(void *, s32, s32);

extern s32 math_random_int_range(s32, s32);

extern float math_random_angle(void);

extern void gfx_draw_beam_quads_glows_alt(void *, s32, s32, s32, float, float, float, s32, void *);

/* Raises the handle's measured flag, rebuilds the motion record from the level's
   pair of measured vectors and submits both halves of the sub-object. */
/* Sets up a child object so it starts on the parent's position and direction. */
void snivelak_attach_child_to_parent_pose(Moby *child, u8 *parent)
{
    u8 basis[0x30];

    moby_set_state(child, 1, -1);
    child->flags |= MOBY_OWN_MATRIX;
    euler_rotation_basis(basis, &g_snivelak_attach_rotation);
    multiply_matrix3x3(child->rot_rows, parent, basis);
    transform_vector(child->position, &g_snivelak_attach_offset, parent);
}

/* Raises the level's one-shot flag while the counter is low, then hands the sub-object
   its tail record. */
/* Plays voice lines and a sound when the hero reaches certain moments of the fight. */
void snivelak_play_voice_cues(Moby *moby)
{
    u8 *vars;
    u8 *hero;
    u8 *voice;

    vars = moby->pvars;
    hero = g_hero_l16_moby;
    if (*(s32 *)(hero + 0x2294) == 0x39) {
        if (*(s32 *)(hero + 0x1B8) == 0) {
            STUB_printf(g_str_snivelak_voice_debug_a);
            snd_play_unplayed_voice_line(moby, 0x1C, 0x20);
            g_snivelak_voice_cue_count++;
        }
    }
    voice = g_snivelak_voice_cues;
    if (*(s16 *)(voice + 0x72) == 3 && *(s16 *)(voice + 0x6C) < 0x1770) {
        STUB_printf(g_str_snivelak_voice_debug_b);
        snd_resume_music_stream();
    }
    fast_dec_word_timer(vars + 0x350);
}

/* func_L16_00413EC8 is defined in L16_00403900.c (this unit has no $gp access for it). */

/* Two timed transitions of the same handle: the first drops the swung state once the
   measured clock passes the level's threshold, the second raises it below the other. */
/* Switches the boss between a flying state and a hovering state depending on how high the hero is. */
void snivelak_switch_fly_hover_state(Moby *moby)
{
    SnivelakSwitchFlyVars *vars;
    u8 *hero;

    vars = moby->pvars;
    if (vars->unk_26C != 0) {
        if (vars->unk_264 + g_snivelak_hover_height_offset > g_snivelak_hover_limit) {
            vars->unk_26C = 0;
            vars->unk_270 = moby->state;
            vars->unk_274 = moby->behavior;
            moby_set_state(moby, 0x10, 4);
        }
    } else {
        hero = g_hero_l16_moby;
        if (*(s32 *)(hero + 0x2294) != 0x81
            && vars->unk_264 + g_snivelak_hover_height_offset < *(float *)(hero + 0xD8)) {
            vars->unk_268 = 0;
            vars->unk_26C = 1;
            if (moby->next_seq != 0x16)
                anim_start_blended(moby, 0x16, 0, 0x1E);
            if (*(u8 *)(((u8 *)vars->unk_1F0) + 0x43) == 0xA)
                anim_start_blended(vars->unk_1F0, 0, 0, 0x1E);
        }
    }
}

/* func_L16_0040DAE0 is defined in L16_00403900.c (this unit has no $gp access for it). */

/* Arms the object the level has just spawned: the entry latch, the two measured speed
   ratios, the object's own timer, then the two children and the hero sensor. */
/* Updates the Snivelak boss each frame: setup, hearing the hero, taking damage; returns 1 when it dies. */
s32 snivelak_boss_update(Moby *moby)
{
    SnivelakBossVars *vars;
    u8 *hit;
    float speedA;
    float speedB;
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
        speedB = vars->speed_b;
        speedA = (speedB + speedB) * 0.00027777778f;
        speedB = speedB * 0.016666668f;
        vars->unk_50 = 0;
        vars->unk_88 = vars->unk_88 | 0x17;
        vars->unk_2E = 1;
        vars->unk_84 = 0.5f;
        vars->unk_54 = 1.0f;
        vars->unk_58 = 0.40000001f;
        vars->unk_5C = 0.40000001f;
        vars->unk_60 = 1.5707965f;
        vars->unk_80 = 1.5533432f;
        moby_set_controller_speed_limits(moby, speedA, speedB, 0.0017453295f, 0.20943955f);
        moby_set_state(moby, 1, 0);
        if (moby->next_seq != 0)
            anim_start_blended(moby, 0, 0, 0);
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
                  g_snivelak_angle_rate * 0.00029088825f, -1.0f);
    gfx_update_color_fade(moby, (u8 *)vars + 0x140);
    hit = moby_get_hit(moby, 0x10000, 0);
    if (FastDecTimer((u8 *)vars + 0x26) == 0)
        hit = 0;
    if (hit != 0) {
        float v = *(float *)(hit + 0x2C);

        if (vars->unk_1E8 != 0.0f
            && *(u8 **)(hit + 0x20) != 0
            && moby->oclass == *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA))
            *(float *)(hit + 0x2C) = v * vars->unk_1E8;
        moby->hit_slot = MOBY_NO_HIT;
    }
    damage = moby_update_aim_target_strength(moby, hit);
    moby->hit_slot = MOBY_NO_HIT;
    vars->unk_20 = vars->unk_20 - damage;
    if ((float)vars->unk_24 * 0.33000001f <= damage || vars->unk_20 <= 0.0f) {
        if (moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 3);
        moby_set_state(moby, 9, 3);
    }
    if (vars->unk_2E == 2) {
        DeleteMoby(vars->unk_274);
        SetDeathBits(moby, 0, 3);
        return 1;
    }
    zero = 0.0f;
    vars->unk_260 = weapon_select_aim_target(moby, vars->unk_250, vars->unk_254, zero, 0, 0);
    vars->unk_2B4 = weapon_select_aim_target(moby, vars->unk_2B0, zero, zero, 0, 0);
    return 0;
}

extern void moby_bob_along_sine_wave(void *);
extern float g_snivelak_part_threshold __attribute__((nosda));
extern u8 *g_linked_node_state_ptr __attribute__((nosda));
extern float g_snivelak_camera_distance __attribute__((sda));
extern float g_snivelak_camera_height __attribute__((sda));
extern void follow_camera_set_distance(s32, float, float);
extern void follow_camera_set_height(float, float);
extern float IntToFloat(s32);
extern void hud_start_overlay(s32, s32, float);
extern s32 g_frame_l16_counter[] __attribute__((sda));
extern u8 *snivelak_spawn_rock_projectile(void *, s32);
extern s32 moby_pack_handle(void *);
extern void moby_set_light_color(void *, s32);
extern void value_set_and_smooth(void *, void *, s32, s32, float);
extern void moby_transform_joint_point(void *, s32, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern char *SpawnEA7Moby(void *, void *, void *, s32, float);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern float g_snivelak_shot_speed __attribute__((sda));
extern u8 g_snivelak_shot_origin[] __attribute__((nosda));
extern void FastVecScale(void *, void *, float);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastAddRotations(float, float);
extern void moby_update_eased_node(void *, void *, s32, float, float);
extern u8 g_turret_aim_vector[] __attribute__((nosda));
extern float g_turret_ease_rate_a __attribute__((sda));
extern float g_turret_ease_rate_b __attribute__((sda));

/* Updates a boss part each frame: follows the parent, makes sounds and moves the children. */
void snivelak_part_update(Moby *moby)
{
    SnivelakPartVars *state;
    s32 value;
    float rate;
    state = moby->pvars;
    if (state->unk_26C != 0)
        moby_bob_along_sine_wave(moby);
    if (moby->behavior != 0) {
        if (g_snivelak_part_threshold > 118.0f && *(s16 *)(g_linked_node_state_ptr + 0x86) == 0) {
            rate = 0.003f;
            follow_camera_set_distance(0, g_snivelak_camera_distance, rate);
            follow_camera_set_height(g_snivelak_camera_height, rate);
        }
        hud_start_overlay(11, 0, state->unk_20 / IntToFloat(state->unk_24));
        if ((g_frame_l16_counter[0] & 31) == (((s32)moby >> 8) & 31))
            snivelak_spawn_rock_projectile(moby, 0);
        moby_update_ground_check(moby);
    }
    gfx_update_color_fade(moby, (u8 *)state + 0x50);
    value = moby_pack_handle(moby);
    if (state->unk_1F0) moby_set_light_color(state->unk_1F0, value);
    if (state->unk_238) moby_set_light_color(state->unk_238, value);
    if (state->unk_23C) moby_set_light_color(state->unk_23C, value);
    if (moby->state_time < 0xFFFF) ++moby->state_time;
    value_set_and_smooth(state->unk_1F0, (u8 *)state + 0x390, 2, 1, 4.0f);
}



/* Aims the turret part at the hero and swivels it, limited to a safe angle. */
void turret_l16_aim_at_hero(Moby *moby)
{
    float partPos[4];
    float target[4];
    SnivelakTurretVars *state;
    u8 *aimPoint;
    float value;
    float scale;
    state = moby->pvars;
    fast_dec_word_timer((u8 *)state + 0x238);
    FastDecTimer((u8 *)state + 0x23C);
    if (moby->state_time < 0xFFFF) ++moby->state_time;
    moby_transform_joint_to_world(moby, 0, partPos);
    if (moby->state != 4) {
        aimPoint = (u8 *)state + 0x1F0;
        value = fast_vec_dist(partPos, aimPoint) - 1.0f;
        FastVecScale(target, g_turret_aim_vector, value + value);
        target[2] = 0.0f;
        FastVecAdd(target, target, aimPoint);
        FastVecSub(partPos, target, partPos);
        state->unk_2B8 = fast_subtract_rotations(fast_arc_tan(partPos[0], partPos[1]), moby->rot[2]);
        moby_transform_joint_to_world(moby, 1, partPos);
        FastVecSub(partPos, target, partPos);
        value = fast_subtract_rotations(-fast_arc_tan(vec_length_xy(partPos), partPos[2]), moby->rot[1]);
        if (value > 0.523598849773407f) value = 0.523598849773407f;
        else if (value < -0.523598849773407f) value = -0.523598849773407f;
        state->unk_334 = value;
        scale = 0.5f;
    } else {
        scale = 0.085f;
        state->unk_2B8 = FastAddRotations(state->unk_298, 0.523598849773407f);
    }
    moby_update_eased_node(moby, (u8 *)state + 0x250, 0, g_turret_ease_rate_a * scale, g_turret_ease_rate_b * scale);
    moby_update_eased_node(moby, (u8 *)state + 0x2D0, 1, g_turret_ease_rate_a * scale, g_turret_ease_rate_b * scale);
}
