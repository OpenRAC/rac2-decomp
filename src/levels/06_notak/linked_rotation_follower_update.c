#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct NotakLinkedRotationVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 length;
    /* 0x20 */ s32 voice_index;
    /* 0x24 */ f32 unk_24;
} NotakLinkedRotationVars;

extern float g_spark_burst_threshold __attribute__((sda));

extern float g_level_float_param __attribute__((sda));

extern int func_0035CBA0(char *, int, int);

extern void func_L06_0045BE30(char *, int, float, float, float, float);

extern int func_003A0948(int, int, char *);

extern void func_00350388(char *);

extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern int math_random_int_below(int);
extern void FastVecAdd(void *, void *, void *);
extern void part_spawn_spinning_effect_record(void *, void *, int, float, float);
extern float g_facing_speed_a_min __attribute__((sda));
extern float g_facing_speed_a_max __attribute__((sda));
extern float g_facing_lift_a_min __attribute__((sda));
extern float g_facing_lift_a_max __attribute__((sda));
extern float g_facing_speed_b_min __attribute__((sda));
extern float g_facing_speed_b_max __attribute__((sda));
extern float g_facing_lift_b_min __attribute__((sda));
extern float g_facing_lift_b_max __attribute__((sda));
extern int g_facing_effect_kind_a __attribute__((sda));
extern int g_facing_effect_kind_b __attribute__((sda));
extern int g_facing_effect_odds __attribute__((sda));

extern u8 *g_moby_l06_table MACRO_ADDR;
extern SoundVoices g_sound_state;
extern void func_003514C8(void *, int, void *);
extern void FastVecSub(float *, const float *, const float *);
extern float FastVecLength(void *);
extern float math_fabs(float);
extern float FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float);
extern char *chained_segment_spawn(char *);
extern int snd_is_voice_playing_for_owner(char *, int);
extern void snd_stop_voice(int);

extern u8 *g_region_table MACRO_ADDR;
extern char g_str_spawn_link_debug_a[];
extern char g_str_spawn_link_debug_b[];
extern char g_str_spawn_link_debug_c[];
extern char g_str_spawn_link_debug_d[];
extern u8 *g_path_list[];

extern void STUB_printf(char *, ...);
extern int func_001163B0(void);
extern void path_l06_compute_segment_lengths(char *a0);
extern int actor_classify_headroom(char *a0, char *a1);
extern void actor_start_size_anim(unsigned char *a0, u8 *a1);

/* Turns this part to follow the progress value of the object it is linked to, and plays a sound while it moves. */
void linked_rotation_follower_update(Moby *moby) {
    NotakLinkedRotationVars *vars = moby->pvars;
    Moby *other;
    float tmp[4];
    switch (moby->state) {
    case 0:
        vars->unk_08 = moby->rot[2];
        vars->unk_18 = moby->rot[1];
        vars->unk_10 = 0;
        func_003514C8(moby, 0, tmp);
        FastVecSub(tmp, tmp, moby->position);
        {
            float length = FastVecLength(tmp);
            vars->unk_04 -= length;
            vars->length = length;
        }
        if (vars->unk_0C == 0.0f) vars->unk_0C = 1.0f;
        chained_segment_spawn(moby);
        vars->unk_24 = 0;
        moby->state = 1;
        break;
    case 1:
        if (*(int *)vars != -1) {
            other = g_moby_l06_table + *(int *)vars * 256;
            if (other) {
                char *link_vars = other->pvars;
                if (math_fabs(vars->unk_0C) > 0.0f)
                    vars->unk_14 = *(float *)link_vars * (vars->unk_0C * 3.1415927f);
                else vars->unk_14 = 0;
                moby->rot[2] = FastAddRotations(vars->unk_08, vars->unk_14);
                if (*(float *)link_vars > 0.6f)
                    moby->rot[1] = fast_subtract_rotations(vars->unk_18, (*(float *)link_vars - 0.6f) * 0.13089971244335175f);
                if (vars->unk_10 == 0) {
                    if (*(float *)link_vars != vars->unk_24 && *(float *)link_vars != 1.0f && *(float *)link_vars != 0.0f) {
                        if (!snd_is_voice_playing_for_owner(moby, vars->voice_index))
                            vars->voice_index = func_003A0948(0, 4, moby);
                    } else if (snd_is_voice_playing_for_owner(moby, vars->voice_index)) {
                        if (vars->voice_index != -1) {
                        VoicePoolRow *sound = VOICE_ROW(vars->voice_index);
                        if ((char *)sound->voice.moby == moby && sound->voice.state) snd_stop_voice(vars->voice_index);
                        }
                        vars->voice_index = -1;
                    }
                }
                vars->unk_24 = *(float *)link_vars;
            }
        }
        if (vars->unk_10) func_003514C8((void *)vars->unk_10, 0, moby->position);
        break;
    }
}

/* Resolves the table entries a spawn record names; returns 1 after reporting a missing one. */
int spawn_record_resolve_links(u8 *moby, u8 *vars)
{
    s32 path_idx_a, path_idx_b, anchor_idx, home_idx;
    u8 *path_a, *path_b;

    path_idx_a = *(s32 *)(vars + 0x100);
    if (path_idx_a == -1) {
        STUB_printf(g_str_spawn_link_debug_a, (moby - g_moby_l06_table) >> 8);
        return 1;
    }
    path_a = g_path_list[path_idx_a];
    *(u8 **)(vars + 0x118) = path_a;
    path_l06_compute_segment_lengths((char *)path_a);
    path_idx_b = *(s32 *)(vars + 0x134);
    if (path_idx_b == -1) {
        STUB_printf(g_str_spawn_link_debug_b, (moby - g_moby_l06_table) >> 8);
        return 1;
    }
    path_b = g_path_list[path_idx_b];
    *(u8 **)(vars + 0x138) = path_b;
    path_l06_compute_segment_lengths((char *)path_b);
    anchor_idx = *(s32 *)(vars + 0x108);
    if (anchor_idx == -1) {
        STUB_printf(g_str_spawn_link_debug_c, (moby - g_moby_l06_table) >> 8);
        return 1;
    }
    *(u8 **)(vars + 0x11C) = g_moby_l06_table + (anchor_idx << 8) + 0x18;
    moby[0xBC] = actor_classify_headroom((char *)moby, (char *)vars);
    home_idx = *(s32 *)(vars + 0x104);
    if (home_idx == -1) {
        STUB_printf(g_str_spawn_link_debug_d, (moby - g_moby_l06_table) >> 8);
        return 1;
    }
    qcopy(vars + 0xE0, g_region_table + 0x30 + (home_idx << 7));
    qcopy(vars + 0xD0, moby + 0x10);
    actor_start_size_anim(moby, vars);
    *(s32 *)(vars + 0x124) = func_001163B0() % 120;
    if (func_001163B0() & 1)
        *(f32 *)(vars + 0x130) = 0.3490659f;
    else
        *(f32 *)(vars + 0x130) = -0.3490659f;
    *(s32 *)(vars + 0x13C) = 0;
    vars[0x29] = 1;
    return 0;
}

/* Spits out a few small particles in front of the object, along the direction it is facing. */
void part_emit_facing(Moby *moby) {
    float velocity[4], pos[4], offset[4];
    qcopy(pos, moby->position);
    pos[2] += 3.3f + math_random_float_range(-0.05f, 0.05f);
    pos[0] += math_random_float_range(-0.1f, 0.1f);
    pos[1] += math_random_float_range(-0.1f, 0.1f);
    offset[0] = FastCos(moby->rot[2]) * 1.5f;
    offset[1] = FastSin(moby->rot[2]) * 1.5f;
    offset[2] = 0;
    FastVecAdd(pos, pos, offset);
    velocity[0] = FastCos(moby->rot[2]) * math_random_float_range(g_facing_speed_a_min * 0.0166666675f, g_facing_speed_a_max * 0.0166666675f);
    velocity[1] = FastSin(moby->rot[2]) * math_random_float_range(g_facing_speed_a_min * 0.0166666675f, g_facing_speed_a_max * 0.0166666675f);
    velocity[2] = 0;
    velocity[2] = math_random_float_range(g_facing_lift_a_min * 0.0166666675f, g_facing_lift_a_max * 0.0166666675f);
    part_spawn_spinning_effect_record(pos, velocity, g_facing_effect_kind_b, 0.5f, 50.4f);
    part_spawn_spinning_effect_record(pos, velocity, g_facing_effect_kind_b, 0.5f, 50.4f);
    if (math_random_int_below(g_facing_effect_odds) != 1) {
    velocity[0] = FastCos(moby->rot[2]) * math_random_float_range(g_facing_speed_a_min * 0.0166666675f, g_facing_speed_a_max * 0.0166666675f);
    velocity[1] = FastSin(moby->rot[2]) * math_random_float_range(g_facing_speed_a_min * 0.0166666675f, g_facing_speed_a_max * 0.0166666675f);
    velocity[2] = 0;
    velocity[2] = math_random_float_range(g_facing_lift_a_min * 0.0166666675f, g_facing_lift_a_max * 0.0166666675f);
        part_spawn_spinning_effect_record(pos, velocity, g_facing_effect_kind_a, 0.5f, 50.4f);
    }
    if (math_random_int_below(g_facing_effect_odds) != 1) {
    velocity[0] = FastCos(moby->rot[2]) * math_random_float_range(g_facing_speed_b_min * 0.0166666675f, g_facing_speed_b_max * 0.0166666675f);
    velocity[1] = FastSin(moby->rot[2]) * math_random_float_range(g_facing_speed_b_min * 0.0166666675f, g_facing_speed_b_max * 0.0166666675f);
    velocity[2] = 0;
    velocity[2] = math_random_float_range(g_facing_lift_b_min * 0.0166666675f, 0.0300000012f);
        part_spawn_spinning_effect_record(pos, velocity, g_facing_effect_kind_a, 0.75f, 50.4f);
    }
    if (math_random_int_below(g_facing_effect_odds) == 1) {
    velocity[0] = FastCos(moby->rot[2]) * math_random_float_range(g_facing_speed_b_min * 0.0166666675f, g_facing_speed_b_max * 0.0166666675f);
    velocity[1] = FastSin(moby->rot[2]) * math_random_float_range(g_facing_speed_b_min * 0.0166666675f, g_facing_speed_b_max * 0.0166666675f);
    velocity[2] = 0;
    velocity[2] = math_random_float_range(g_facing_lift_b_min * 0.0166666675f, g_facing_lift_b_max * 0.0166666675f);
        part_spawn_spinning_effect_record(pos, velocity, g_facing_effect_kind_a, 0.75f, 50.4f);
    }
}
