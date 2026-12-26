#include "include_asm.h"

#include "common.h"
#include "pvars/maktar_nebula_swing_platform.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern int g_swing_platform_initialized __attribute__((sda));
extern int g_swing_platform_direction __attribute__((sda));
extern float g_swing_platform_speed __attribute__((sda));
extern float g_swing_platform_angle_step __attribute__((sda));
extern int g_frame_l02_counter;
typedef struct { unsigned char pad[3]; unsigned char active; } OwnerFlagView;
extern OwnerFlagView g_game_flag_table __attribute__((nosda));
extern SoundVoices g_sound_state;
extern void swing_platform_init_group(void *);
extern int flag_is_third_pending_set(void *);
extern int MemcardSave(int, int);
extern int PlayMobySound(int, int, void *);
extern void group_set_moby_states_from_mode(void *);
extern float math_fabs(float);
extern int swing_platform_is_leading(void *);
extern void moby_set_state(void *, int, int);
extern int flag_set_first_pending(void *);
extern void euler_rotation_basis(void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern float FastAddRotations(float, float);
extern int group_are_mobys_settled(void *);
extern void snd_stop_voice(int);
extern void group_reset_moby_hit_points(void *);
extern float ApproachValue(float *, float, float);
extern void vec_scale_to_length(void *, void *, float);
extern int group_update_effect_mobys(void *, void *);
extern float FastVecDot(void *, void *);
extern void gfx_add_draw_callback_first(void (*)(char *), void *);
extern void gfx_draw_energy_sheet(char *);
typedef union { int i[0x20]; float f[0x20]; } PlatState;

/* Updates the platform's activation, swing, travel and scrolling surface. */
void swing_platform_update_pal(Moby *moby) {
    MaktarNebulaSwingPlatformVars *state = moby->pvars;
    float angles[4], rotation[12], inverse[16], offset[4];
    float speed, distance, target_speed;
    switch (moby->state) {
    case 0:
    swing_platform_init_group(moby);
    return;
    case 2:
    if (g_swing_platform_initialized == 0) {
        unsigned int timer, next;
        if (!flag_is_third_pending_set(moby)) return;
        next = moby->state_time;
        timer = next;
        next++;
        moby->state_time = next;
        if (timer < 6) return;
    }
    if (state->unk_04) { g_game_flag_table.active = 1; MemcardSave(0, -1); }
    state->sound = PlayMobySound(0, 4, moby);
    group_set_moby_states_from_mode(moby);
    return;
    case 3:
    if (!(math_fabs((float)g_frame_l02_counter - *(float *)state->unk_28) > 8.0f)) return;
    if (swing_platform_is_leading(moby)) {
        *(float *)state->unk_28 = (float)g_frame_l02_counter;
        moby_set_state(moby, 4, -1);
        moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        moby->collision = moby->pclass->collision;
        state->unk_0C = 0;
    }
    return;
    case 4:
    speed = 0.024f;
    if (flag_set_first_pending(moby)) speed = 6e+01f;
    qzero(angles);
    angles[2] = state->unk_30[3];
    euler_rotation_basis(rotation, angles);
    matrix_from_basis_rows(inverse, rotation);
    FastVecSub(offset, moby->position, state->unk_30);
    matrix_mul_vec3(offset, offset, inverse);
    distance = math_fabs(offset[1]);
    if (distance <= math_fabs(state->unk_0C)) {
        offset[1] = 0;
        moby_set_state(moby, 5, -1);
    } else math_step_value_toward_target(offset + 1, &state->unk_0C, 0.0f, speed, speed, 1.2f);
    matrix_mul_vec3(offset, offset, rotation);
    FastVecAdd(moby->position, state->unk_30, offset);
    return;
    case 5:
    if (flag_set_first_pending(moby)) {
        qcopy(state->unk_40, moby->position);
        state->unk_10 = 0;
        state->unk_0C = 0;
    }
    distance = math_fabs(state->unk_10 - 1.0f);
    if (distance < math_fabs(state->unk_0C)) {
        state->unk_10 = 1.0f;
        moby_set_state(moby, 6, -1);
    } else math_step_value_toward_target(&state->unk_10, &state->unk_0C, 1.0f, 0.004f, 0.004f, 0.20000002f);
    lerp_vector(moby->position, state->unk_40, state->unk_30, state->unk_10);
    moby->rot[2] = FastAddRotations(state->unk_30[3], (1.0f - state->unk_10) * 1.5707965f);
    moby->rot[0] = (1.0f - state->unk_10) * 3.1415927f;
    return;
    case 7:
    if (group_are_mobys_settled(moby)) {
        int voice_index = state->sound;
        if (voice_index != -1) {
            VoicePoolRow *slot = VOICE_ROW(voice_index);
            if ((char *)slot->voice.moby == moby && slot->voice.state) snd_stop_voice(voice_index);
        }
        state->sound = -1;
        group_reset_moby_hit_points(moby);
        moby_set_state(moby, 8, -1);
    }
    return;
    case 8:
    target_speed = (float)g_swing_platform_direction * 0.080000006f;
    ApproachValue(&g_swing_platform_speed, target_speed, 0.0064000003f);
    vec_scale_to_length(angles, moby->rot_rows[1], g_swing_platform_speed);
    if (group_update_effect_mobys(moby, angles)) {
        if (g_swing_platform_speed == target_speed) {
            if (FastVecDot(g_hero.motion.velocity, angles) < -0.001f) {
                if (++state->unk_20 > 25) g_swing_platform_direction = -g_swing_platform_direction;
            } else state->unk_20 = 0;
        } else state->unk_20 = 0;
    }
    state->unk_14 = FastAddRotations(state->unk_14, g_swing_platform_angle_step * 0.0003490659f);
    state->unk_18 += g_swing_platform_speed * 0.5f;
    if (state->unk_18 > 1.0f) state->unk_18 -= 1.0f;
    else if (state->unk_18 < -1.0f) state->unk_18 += 1.0f;
    ApproachValue(&state->unk_1C, 1.0f, 0.020000001f);
    gfx_add_draw_callback_first(gfx_draw_energy_sheet, moby);
    case 1:
    case 6:
        return;
    }
}
