#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateTargetedProjectileBurstsVars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ void *selected_150;
    /* 0x154 */ u8 pad_154[0x3C];
    /* 0x190 */ f32 unk_190[4];
    /* 0x1A0 */ u8 pad_1A0[0x10];
    /* 0x1B0 */ void *selected_1B0;
    /* 0x1B4 */ f32 unk_1B4;
    /* 0x1B8 */ s32 sound;
} UpdateTargetedProjectileBurstsVars;

extern int g_hero_vehicle_mode;
extern struct {
    u8 reserved[0x158];
    float yaw;
} D_L20_001B9E80;
extern u32 g_frame_l20_counter;
extern float g_turret_l20_shot_speed __attribute__((sda));
extern float g_turret_l20_muzzle_offset[4] SDATA(D_L20_001B2430);

extern void DeleteMoby(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float vec_length_xy(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void vec_set_length_xy(void *, void *, float);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float ApproachValue(float *, float, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void turret_update_health_aim(char *);
extern int flag_set_first_pending(u8 *);
extern int PlayMobySound(int, int, char *);
extern float turret_move_toward_target(char *);
extern void moby_set_state(u8 *, int, int);
extern void anim_start_blended(u8 *, int, int, int);
extern u8 *FindLastGroupMemberInRange(u8 *, u8 *);
extern int math_random_int_below(int);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern float coll_probe_ground_height_below(void *, int, float);
extern char *projectile_l20_spawn(u8 *, void *, void *, float);
extern void turret_update_bob_aim(char *);

/* Alternates between target selection and directed projectile bursts. */
void UpdateTargetedProjectileBursts(Moby *moby)
{
    float target[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    UpdateTargetedProjectileBurstsVars *state = moby->pvars;
    u8 *selected;
    float *aim;
    float angle, radius, savedHeight, distance;
    turret_update_health_aim((char *)moby);
    if (g_hero_vehicle_mode == 2) { DeleteMoby(moby); return; }
    switch (moby->state) {
    case 2:
        if (flag_set_first_pending(moby)) state->sound = PlayMobySound(0, 4, (char *)moby);
        moby->parent->collision = 0;
        if (turret_move_toward_target((char *)moby) < 0.1f) moby_set_state(moby, 3, -1);
        moby->parent->collision = moby->parent->pclass->collision;
        break;
    case 3:
        if (moby->state_time > 60) moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq) anim_start_blended(moby, 0, 0, 15);
            selected = FindLastGroupMemberInRange(moby->parent, moby);
            state->selected_1B0 = selected;
            if (math_random_int_below(2)) state->selected_1B0 = 0;
            selected = state->selected_1B0;
            aim = state->unk_140;
            if (selected) {
                state->selected_150 = selected;
                qcopy(aim, selected + 0x10);
            }
            angle = FastAddRotations(g_hero_l20_extra_state.yaw, math_random_signed_float_range(20.0f, 70.0f) * 0.017453294f);
            radius = math_random_float_range(5.0f, 15.0f);
            savedHeight = state->unk_190[2];
            state->unk_190[0] = FastCos(angle) * radius;
            state->unk_190[1] = FastSin(angle) * radius;
            state->unk_190[2] = 0.0f;
            FastVecAdd(state->unk_190, state->unk_190, aim);
            if (g_hero.ground_point[2] != 0.0f) {
                g_hero.ground_point[2] += math_random_float_range(1.5f, 2.5f);
                state->unk_190[2] = g_hero.ground_point[2];
            } else state->unk_190[2] = savedHeight;
        }
        if (turret_move_toward_target((char *)moby) < 0.1f) moby_set_state(moby, 5, -1);
        break;
    case 5:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 15);
            if ((int)state->selected_1B0) state->unk_1B4 = 0.0f;
            else state->unk_1B4 = -math_random_float_range(4.0f, 6.0f);
            PlayMobySound(1, 0, (char *)moby);
        }
        if ((g_frame_l20_counter & 15) == (((int)moby >> 8) & 15)) {
            FastVecSub(target, state->unk_140, moby->position);
            target[2] = 0.0f;
            distance = vec_length_xy(target) + state->unk_1B4;
            if (distance < 1.0f) distance = 1.0f;
            vec_set_length_xy(target, target, distance);
            FastVecAdd(target, target, moby->position);
            target[2] = coll_probe_ground_height_below(target, 0, 0.5f);
            if (target[2] == 0.0f) target[2] = state->unk_140[2];
            matrix_mul_vec3(origin, g_turret_l20_muzzle_offset, moby->rot_rows);
            FastVecAdd(origin, origin, moby->position);
            FastVecSub(velocity, target, origin);
            vec_scale_to_length(velocity, velocity, g_turret_l20_shot_speed * 0.016666668f);
            projectile_l20_spawn(moby, origin, velocity, (float)((u8 *)state)[0x34]);
            ApproachValue(&state->unk_1B4, 4.0f, 1.0f);
        }
        if (state->unk_1B4 >= 4.0f) moby_set_state(moby, 4, -1);
        break;
    }
    turret_update_bob_aim((char *)moby);
}
