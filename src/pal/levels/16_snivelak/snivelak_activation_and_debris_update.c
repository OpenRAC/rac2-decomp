#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakActivationAndDebrisUpdateVars {
    /* 0x00 */ u8 pad_00[0x1F0];
    /* 0x1F0 */ f32 unk_1F0[4];
    /* 0x200 */ u8 pad_200[0x38];
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ u8 pad_23C[0x2];
    /* 0x23E */ s16 timer;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ u8 pad_248[0x4];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 pad_250[0x104];
    /* 0x354 */ s32 unk_354;
} SnivelakActivationAndDebrisUpdateVars;

/* func_PAL_L16_00411710, the PAL copy of func_L16_0040C840: the same C, where the frame counts and
   rates take PAL's 50 Hz values and all three timer rolls are scaled by 5/6. */
/* Preserve the observed integer/FP argument banks and the dispatcher's 64-bit flags. */
extern void small_enemy_part_update_pal(u8 *), turret_l16_aim_at_hero_pal(u8 *), EmitSnivelakBoneParticles_pal(u8 *);
extern int math_random_int_below(int), math_random_int_range(int, int), FastDecTimer(short *);
extern void moby_set_state(void *, u8, int), anim_start_blended_pal(void *, int, int, int);
typedef struct {
    u8 reserved_00[0x18];
    u8 enabled, count, kind;
    u8 reserved_1b[0x65];
    u8 payload[1];
} DispatchContext;
typedef unsigned long DispatchFlags;
extern DispatchFlags moby_dispatch_action_by_kind(
    void *, DispatchContext *);
extern void vec_random_direction(void *, float, float), FastVecAdd(void *, void *, void *);
extern float math_fabs(float), math_random_float_range(float, float), math_random_signed_float_range(float, float);
extern u8 *cam_moby_create_pal(void *, int, int, int, void *, void *, void *, int, float, float);
extern void moby_init_child_from_parent(void *, void *), hero_copy_field_to_moby(void *), moby_fade_out_update(void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern char *part_l13_spawn_flash_pal(void *, int, int, int, int, int, int, int, float, int, int);
extern void SetDeathBits_pal(void *, int, int), DeleteMoby(void *);
extern int math_is_value_within_step_pal(void *, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern u8 *snivelak_spawn_spark_projectile_pal(void *, void *, void *, int, float);
extern int path_check_entry_for_moby_pal(char *, int);
extern float g_particle_template[] __attribute__((sda));
/* Partial view of the shared effect controls: retail forms this base once. */
extern struct {
    u8 pad000[0x160];
    float strength;
    u8 pad164[4];
    int duration, timer;
    u8 pad170[0x10];
    float damping;
    u8 pad184[4];
    int lifetime;
} D_L16_001B99C0;

/* Updates the object's activation states, death debris and timed aiming sequence. */
void snivelak_activation_and_debris_update_pal(Moby *moby)
{
    SnivelakActivationAndDebrisUpdateVars *state = moby->pvars;
    float velocity[4] __attribute__((aligned(16)));
    float aim[4] __attribute__((aligned(16)));
    DispatchFlags flags;
    u8 *child;
    int i;
    small_enemy_part_update_pal(moby);
    switch (moby->behavior) {
    case 0:
        state->timer = math_random_int_below(30);
        if (state->unk_240 == 1 && FastDecTimer((short *)&state->timer)) {
            if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 8);
            moby_set_state(moby, 3, 2);
            break;
        }
        if (state->unk_244) {
            moby_set_state(moby, 2, 1);
            state->unk_244 = 0;
            if (state->unk_238 < 250)
                state->unk_238 = ((s32)(math_random_int_range(480, 600)) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (state->unk_354 != 1 && state->unk_240 != 1)
            break;
        moby_set_state(moby, 3, 2);
        break;
    case 2:
        if (state->unk_240 == 1) break;
        if (state->unk_354 == 1) break;
        moby_set_state(moby, 2, 1);
        state->unk_238 = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(moby, (DispatchContext *)((u8 *)state + 0x140));
        if ((flags & 1UL) == 1UL) {
            for (i = 0; i < 4; i++) {
                vec_random_direction(velocity, 0.16000001f, 0.24000001f);
                velocity[2] = math_fabs(velocity[2]);
                velocity[2] *= 1.5f;
                FastVecAdd(velocity, velocity, g_particle_template);
                child = cam_moby_create_pal(moby, 1, moby->oclass, i,
                    moby->position, moby->rot, velocity, 255, 30.0f, 15.0f);
                *(void (**)(void *))(child + 0x64) = moby_fade_out_update;
            }
            child = CreateMoby(0x10ce);
            moby_init_child_from_parent(child, moby);
            *(float *)(child + 0x18) = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            hero_copy_field_to_moby(child);
            part_l13_spawn_flash_pal(moby->position, 0, 45, 40, 40, 40, 45, 1, 1.0f, 1, 1);
            g_camera_l16_state.lifetime = 75;
            g_camera_l16_state.strength = 0.2f;
            g_camera_l16_state.duration = 50;
            g_camera_l16_state.damping = 0.1f;
            g_camera_l16_state.timer = 0;
            velocity[0] = math_random_signed_float_range(0.5f, 4.0f) * 0.020000001f;
            velocity[1] = math_random_signed_float_range(0.0f, 4.0f) * 0.020000001f;
            velocity[2] = math_random_float_range(7.0f, 9.0f) * 0.020000001f;
            velocity[2] = math_fabs(velocity[2]);
            velocity[2] *= 3.0f;
            FastVecAdd(velocity, velocity, g_particle_template);
            child = cam_moby_create_pal(moby, 3, 0xecb, 0, moby->position,
                moby->rot, velocity, 255, 180.0f, 25.0f);
            hero_copy_field_to_moby(child);
            SetDeathBits_pal(moby, 0, 3);
            DeleteMoby(moby);
            return;
        }
        if ((flags & 2UL) == 2UL) {
            if (state->unk_240 == 1 || state->unk_354 == 1) {
                if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 8);
                moby_set_state(moby, 3, 2);
            } else {
                moby_set_state(moby, 2, 1);
                state->unk_238 = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
            }
        }
        break;
    }
    switch (moby->state) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        if (math_is_value_within_step_pal(moby, 1.0f)) {
            moby_transform_joint_to_world((char *)moby, 2, (char *)velocity);
            FastVecSub(aim, state->unk_1F0, velocity);
            vec_scale_to_length(aim, aim, 0.50000006f);
            snivelak_spawn_spark_projectile_pal(moby, aim, velocity, 0, 2.0f);
        }
        if (state->unk_24C != -1)
            path_check_entry_for_moby_pal((char *)moby, state->unk_24C);
        if (moby->state_time > 180) {
            if (moby->next_seq) anim_start_blended_pal(moby, 0, 0, 8);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (state->unk_24C != -1)
            path_check_entry_for_moby_pal((char *)moby, state->unk_24C);
        if (moby->state_time > 180) {
            if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 8);
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    turret_l16_aim_at_hero_pal(moby);
    EmitSnivelakBoneParticles_pal(moby);
}
