#include "names.h"
/* func_L02_003EA4E0: a Maktar platform's state handler (activation, swing, travel, release and
   the scrolling surface), a nine-state switch. The activation timer is read into one local that
   is incremented and stored while a copy keeps the old value for the test: retail's
   daddu copy / addiu. The usual `timer = field++` gives an andi 0xFFFF instead.
   -O2 -G8 -ffunction-sections (config/cflags.txt). */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarNebulaSwingPlatformVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 *unk_28;
    /* 0x2C */ s32 sound;
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
} MaktarNebulaSwingPlatformVars;

typedef int Quad __attribute__((mode(TI)));
extern int g_swing_platform_initialized __attribute__((sda));
extern int g_swing_platform_direction __attribute__((sda));
extern float g_swing_platform_speed __attribute__((sda));
extern float g_swing_platform_angle_step __attribute__((sda));
extern int g_frame_l02_counter;
/* Prefix view of the shared owner flag; the whole object remains unqualified. */
typedef struct { unsigned char pad[3]; unsigned char active; } OwnerFlagView;
extern OwnerFlagView g_game_flag_table __attribute__((nosda));
extern char g_sound_state[];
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
void swing_platform_update(Moby *actor) {
    MaktarNebulaSwingPlatformVars *state = actor->pvars;
    float angles[4], rotation[12], inverse[16], offset[4];
    float speed, distance, target;
    switch (actor->state) {
    case 0:
    swing_platform_init_group(actor);
    return;
    case 2:
    if (g_swing_platform_initialized == 0) {
        unsigned int timer, next;
        if (!flag_is_third_pending_set(actor)) return;
        next = actor->state_time;
        timer = next;
        next++;
        actor->state_time = next;
        if (timer < 6) return;
    }
    if (state->unk_04) { g_game_flag_table.active = 1; MemcardSave(0, -1); }
    state->sound = PlayMobySound(0, 4, actor);
    group_set_moby_states_from_mode(actor);
    return;
    case 3:
    if (!(math_fabs((float)g_frame_l02_counter - *((float *)state->unk_28)) > 10.0f)) return;
    if (swing_platform_is_leading(actor)) {
        *state->unk_28 = (float)g_frame_l02_counter;
        moby_set_state(actor, 4, -1);
        actor->flags = (actor->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        actor->collision = actor->pclass->collision;
        state->unk_0C = 0;
    }
    return;
    case 4:
    speed = 0.016666668f;
    if (flag_set_first_pending(actor)) speed = 60.0f;
    qzero(angles);
    angles[2] = state->unk_30[3];
    euler_rotation_basis(rotation, angles);
    matrix_from_basis_rows(inverse, rotation);
    FastVecSub(offset, actor->position, state->unk_30);
    matrix_mul_vec3(offset, offset, inverse);
    distance = math_fabs(offset[1]);
    if (distance <= math_fabs(state->unk_0C)) {
        offset[1] = 0;
        moby_set_state(actor, 5, -1);
    } else math_step_value_toward_target(offset + 1, &state->unk_0C, 0.0f, speed, speed, 1.0f);
    matrix_mul_vec3(offset, offset, rotation);
    FastVecAdd(actor->position, state->unk_30, offset);
    return;
    case 5:
    if (flag_set_first_pending(actor)) {
        qcopy(state->unk_40, actor->position);
        state->unk_10 = 0;
        state->unk_0C = 0;
    }
    distance = math_fabs(state->unk_10 - 1.0f);
    if (distance < math_fabs(state->unk_0C)) {
        state->unk_10 = 1.0f;
        moby_set_state(actor, 6, -1);
    } else math_step_value_toward_target(&state->unk_10, &state->unk_0C, 1.0f, 0.0027777778f, 0.0027777778f, 0.16666667f);
    lerp_vector(actor->position, state->unk_40, state->unk_30, state->unk_10);
    actor->rot[2] = FastAddRotations(state->unk_30[3], (1.0f - state->unk_10) * 1.5707965f);
    actor->rot[0] = (1.0f - state->unk_10) * 3.1415927f;
    return;
    case 7:
    if (group_are_mobys_settled(actor)) {
        int index = state->sound;
        if (index != -1) {
            char *slot = g_sound_state + index * 0x70;
            if (*(char **)(slot + 0x88) == actor && *(unsigned char *)(slot + 0x74)) snd_stop_voice(index);
        }
        state->sound = -1;
        group_reset_moby_hit_points(actor);
        moby_set_state(actor, 8, -1);
    }
    return;
    case 8:
    target = (float)g_swing_platform_direction * 0.06666667f;
    ApproachValue(&g_swing_platform_speed, target, 0.0044444446f);
    vec_scale_to_length(angles, actor->rot_rows[1], g_swing_platform_speed);
    if (group_update_effect_mobys(actor, angles)) {
        if (g_swing_platform_speed == target) {
            if (FastVecDot(g_hero.motion.velocity, angles) < -0.001f) {
                if (++state->unk_20 > 30) g_swing_platform_direction = -g_swing_platform_direction;
            } else state->unk_20 = 0;
        } else state->unk_20 = 0;
    }
    ((PlatState *)state)->f[5] = FastAddRotations(state->unk_14, g_swing_platform_angle_step * 0.00029088825f);
    state->unk_18 += g_swing_platform_speed * 0.5f;
    if (state->unk_18 > 1.0f) state->unk_18 -= 1.0f;
    else if (state->unk_18 < -1.0f) state->unk_18 += 1.0f;
    ApproachValue(((char *)state + 0x1C), 1.0f, 0.016666668f);
    gfx_add_draw_callback_first(gfx_draw_energy_sheet, actor);
    case 1:
    case 6:
        return;
    }
}
