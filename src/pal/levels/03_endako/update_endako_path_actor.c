#include "names.h"
/* func_PAL_L03_00422624, the PAL copy of func_L03_0041D258: the same C at 50 Hz, with the random timers
   scaled, the 20-frame blends at 17, the 60-frame test at 50, the rates and speeds rescaled, and case 5
   of the second switch clearing the s16 fields state+0x356 and state+0x354 as in USA v2.00. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateEndakoPathActorPalVars {
    /* 0x00 */ u8 pad_00[0x1F0];
    /* 0x1F0 */ f32 unk_1F0;
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ u8 pad_1F8[0xC];
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ u8 pad_208[0x78];
    /* 0x280 */ f32 unk_280;
    /* 0x284 */ u8 pad_284[0x4];
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ u8 pad_28C[0x74];
    /* 0x300 */ f32 unk_300;
    /* 0x304 */ u8 pad_304[0x4];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ u8 pad_30C[0x24];
    /* 0x330 */ s16 unk_330;
    /* 0x332 */ s16 timer;
    /* 0x334 */ u8 pad_334[0x2];
    /* 0x336 */ s16 unk_336;
    /* 0x338 */ u8 pad_338[0x4];
    /* 0x33C */ f32 unk_33C;
    /* 0x340 */ u8 pad_340[0x8];
    /* 0x348 */ f32 unk_348;
    /* 0x34C */ s32 unk_34C;
    /* 0x350 */ s32 voice_index;
    /* 0x354 */ s16 unk_354;
    /* 0x356 */ s16 unk_356;
} UpdateEndakoPathActorPalVars;

typedef int Quad __attribute__((mode(TI)));
extern f32 ApproachValue(void *, float, float);
extern void rivet_bot_init_check_hit_pal(void *), rivet_bot_move_along_path_pal(void *), part_fire_blend_particles_pal(void *);
extern int flag_set_second_pending(void *), flag_set_first_pending(void *);
extern int math_random_int_range(int, int), FastDecTimer(void *);
extern void moby_set_state(void *, int, int), anim_start_blended_pal(void *, int, int, int);
extern float vec_distance_xy(void *, void *), fast_arc_tan(float, float), math_random_float_range(float, float), math_random_signed_float_range(float, float);
extern int moby_dispatch_action_by_kind(void *, void *), math_is_value_within_step_pal(void *, float);
extern void matrix_mul_vec3(void *, void *, void *), FastVecAdd(void *, void *, void *), FastVecSub(void *, void *, void *), vec_scale_to_length(void *, void *, float);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern void part_spawn_effect_burst(void *, int, int, int, int, int, int, void *);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int), SetDeathBits_pal(void *, int, int), DeleteMoby(void *);
/* Integer and FP arguments retain their independent EE register-bank order. */
extern f32 math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern void moby_compute_local_point(void *, void *, float, float, float);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern char *trail_projectile_spawn_pal(void *, void *, void *, int);
extern u8 g_sound_l03_slot_table[];
extern u8 g_effect_descriptor_default[] __attribute__((sda));
extern float g_rivet_bot_helper_arg __attribute__((sda));
extern float g_rivet_bot_second_value __attribute__((sda));
extern float g_rivet_bot_shot_speed __attribute__((sda));
/* The transform reads one complete vector; the file uses -G16 for its address. */
extern u8 g_rivet_bot_spawn_offset[16] __attribute__((sda));

/* Advance the path actor's behaviour, movement, animation and attack effects. */
void UpdateEndakoPathActor_pal(Moby *moby)
{
    UpdateEndakoPathActorPalVars *state = moby->pvars;
    float spawn_position[4] __attribute__((aligned(16)));
    float target_position[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float effect_position[4] __attribute__((aligned(16)));
    int flags, hit;

    rivet_bot_init_check_hit_pal(moby);

    switch (moby->behavior) {
    case 0:
        if (flag_set_second_pending(moby))
            state->timer = ((s32)(math_random_int_range(20, 60)) * 5 + 2) / 6;
        if ((state->unk_204 == 1 || state->unk_336 != 0) && FastDecTimer(&state->timer)) {
            moby_set_state(moby, 3, 2);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 17);
            state->unk_336 = 0;
        }
        break;
    case 1:
        if (flag_set_second_pending(moby))
            state->unk_330 = ((s32)(math_random_int_range(120, 150)) * 5 + 2) / 6;
        if (state->unk_204 == 1 || state->unk_336) {
            moby_set_state(moby, 5, 2);
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 17);
            state->unk_336 = 0;
        } else if (!state->unk_330) {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) > 24.0f) {
                moby_set_state(moby, 1, 0);
                if (moby->next_seq != 0)
                    anim_start_blended_pal(moby, 0, 0, 17);
            } else {
                moby_set_state(moby, 4, 2);
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 17);
            }
        }
        break;
    case 2:
        if (flag_set_second_pending(moby))
            state->unk_34C = ((s32)(math_random_int_range(400, 500)) * 5 + 2) / 6;
        if (state->unk_204 != 1 && moby->state == 5 && !state->unk_34C) {
            moby_set_state(moby, 2, 1);
            if (moby->next_seq != 2)
                anim_start_blended_pal(moby, 2, 0, 17);
        }
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(moby, (u8 *)state + 0x50);
        if ((flags & 1) || (moby->next_seq == 8 && math_is_value_within_step_pal(moby, 8.0f))) {
            matrix_mul_vec3(spawn_position, g_rivet_bot_spawn_offset, moby->rot_rows);
            FastVecAdd(spawn_position, spawn_position, moby->position);
            part_spawn_explosion_with_sparks_pal(moby, spawn_position, -1, 0.5f, 13.0f);
            FastVecSub(target_position, moby->position, g_hero.motion.pos);
            target_position[2] = 0;
            vec_scale_to_length(target_position, target_position, 0.120000005f);
            part_spawn_effect_burst(moby, 0xA0D, 5, 0, 0, 0, 0, g_effect_descriptor_default);
            PlayMobySound(6, 0, moby);
            if (state->voice_index != -1) {
                u8 *sound = g_sound_l03_slot_table + state->voice_index * 0x70;
                if (*(u8 **)(sound + 0x88) == moby && sound[0x74])
                    snd_stop_voice(state->voice_index);
            }
            state->voice_index = -1;
            SetDeathBits_pal(moby, 0, 3);
            DeleteMoby(moby);
            return;
        }
        if (flags & 2) {
            moby_set_state(moby, 5, 2);
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 17);
        }
        break;
    }

    switch (moby->state) {
    case 1:
    case 2:
        break;
    case 3:
        {
            u8 *rotation = &moby->rot[2];
            float angle = fast_arc_tan(state->unk_1F0 - moby->position[0],
                                        state->unk_1F4 - moby->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, (u8 *)state + 0x1B4,
                          0.005026549f, 0.005026549f, 0.25132746f, 0);
        }
        moby_set_state(moby, 4, -1);
        if (moby->next_seq != 3)
            anim_start_blended_pal(moby, 3, 0, 17);
        break;
    case 4:
        {
            u8 *rotation = &moby->rot[2];
            float angle = fast_arc_tan(state->unk_1F0 - moby->position[0],
                                        state->unk_1F4 - moby->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, (u8 *)state + 0x1B4,
                          0.005026549f, 0.005026549f, 0.25132746f, 0);
        }
        rivet_bot_move_along_path_pal(moby);
        if (moby->state_time > 50) {
            moby_set_state(moby, 5, -1);
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 17);
        }
        break;
    case 5:
        if (flag_set_first_pending(moby)) {
            state->unk_33C = 4.0f;
            state->unk_348 = math_random_float_range(3.5f, 4.5f) * 0.020000001f;
            state->unk_356 = 0;
            state->unk_354 = 0;
        }
        {
            u8 *rotation = &moby->rot[2];
            float angle = fast_arc_tan(state->unk_1F0 - moby->position[0],
                                        state->unk_1F4 - moby->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, (u8 *)state + 0x1B4,
                          0.005026549f, 0.005026549f, 0.25132746f, 0);
        }
        rivet_bot_move_along_path_pal(moby);
        {
            float first = fast_arc_tan(state->unk_33C, g_rivet_bot_helper_arg);
            float second = g_rivet_bot_second_value;
            float value;

            state->unk_280 = first;
            value = fast_arc_tan(state->unk_33C, second);
            state->unk_308 = value;
            state->unk_288 = -value;
            state->unk_300 = -state->unk_280;
        }
        ApproachValue(&state->unk_33C, 16.0f, state->unk_348);
        hit = 0;
        if (math_is_value_within_step_pal(moby, 1.0f)) {
            hit = 1;
            moby_transform_joint_to_world(moby, 2, spawn_position);
        } else if (math_is_value_within_step_pal(moby, 11.0f)) {
            hit = 1;
            moby_transform_joint_to_world(moby, 3, spawn_position);
        }
        if (hit) {
            float *target = target_position;
            float spread = math_random_signed_float_range(0, 0.5f);

            moby_compute_local_point(moby, target, state->unk_33C, spread, 0);
            FastVecSub(direction, target_position, spawn_position);
            vec_scale_to_length(direction, direction, g_rivet_bot_shot_speed * 0.020000001f);
            coll_sweep_from_object(moby, spawn_position, 1, 0, 1, 0, 0.6660000085830688f, (float)((u8 *)state)[0x34], 1.0f);
            trail_projectile_spawn_pal(moby, spawn_position, direction, ((u8 *)state)[0x34]);
            *(Quad *)effect_position = 0;
            effect_position[0] = 2.5f;
            effect_position[2] = 0.5f;
            matrix_mul_vec3(effect_position, effect_position, moby->rot_rows);
            FastVecAdd(effect_position, effect_position, moby->position);
            coll_sweep_from_object(moby, effect_position, 1, 0, 1, 0, 1.5f, (float)((u8 *)state)[0x34], 3.0f);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            state->unk_356 = 0;
            state->unk_354 = 0;
        }
        if (state->unk_33C >= 12.0f) {
            moby_set_state(moby, 6, -1);
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 17);
        }
        break;
    case 6:
        {
            u8 *rotation = &moby->rot[2];
            float angle = fast_arc_tan(state->unk_1F0 - moby->position[0],
                                        state->unk_1F4 - moby->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, (u8 *)state + 0x1B4,
                          0.005026549f, 0.005026549f, 0.25132746f, 0);
        }
        rivet_bot_move_along_path_pal(moby);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 5, -1);
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 17);
        }
        break;
    }
    part_fire_blend_particles_pal(moby);
}
