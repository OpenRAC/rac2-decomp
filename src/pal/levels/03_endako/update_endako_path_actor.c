#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
/* UpdateEndakoPathActor_pal, the PAL copy of UpdateEndakoPathActor: the same C at 50 Hz, with the random timers
   scaled, the 20-frame blends at 17, the 60-frame test at 50, the rates and speeds rescaled, and case 5
   of the second switch clearing the s16 fields state+0x356 and state+0x354 as in USA v2.00. */
#include "pvars/endako_path_actor.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/voice.h"

extern void rivet_bot_init_check_hit_pal(void *), rivet_bot_move_along_path_pal(void *), part_fire_blend_particles_pal(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern int math_is_value_within_step_pal(void *, float);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern void SetDeathBits_pal(void *, int, int);
/* Integer and FP arguments retain their independent EE register-bank order. */
extern f32 math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern char *trail_projectile_spawn_pal(void *, void *, void *, int);
extern u8 g_zero_vector_l03[] __attribute__((sda));
extern float g_rivet_bot_helper_arg __attribute__((sda));
extern float g_rivet_bot_second_value __attribute__((sda));
extern float g_rivet_bot_shot_speed __attribute__((sda));
/* The transform reads one complete vector; the file uses -G16 for its address. */
extern u8 g_rivet_bot_spawn_offset[16] __attribute__((sda));

/* Advance the path actor's behaviour, movement, animation and attack effects. */
void UpdateEndakoPathActor_pal(Moby *entity)
{
    EndakoPathActorVars *state = entity->pvars;
    float spawnPosition[4] __attribute__((aligned(16)));
    float targetPosition[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float effectPosition[4] __attribute__((aligned(16)));
    int flags, hit;

    rivet_bot_init_check_hit_pal(entity);

    switch (entity->behavior) {
    case ENDAKO_ACTOR_IS_CALM:
        if (flag_set_second_pending(entity))
            state->timer = PAL_FRAMES(math_random_int_range(20, 60));
        if ((state->aim.found == 1 || state->was_hit != 0) && FastDecTimer(&state->timer)) {
            moby_set_state(entity, ENDAKO_ACTOR_STARTS_WALK, ENDAKO_ACTOR_FIGHTS);
            if (entity->next_seq != 1)
                anim_start_blended_pal(entity, 1, 0, 17);
            state->was_hit = 0;
        }
        break;
    case ENDAKO_ACTOR_IS_ALERT:
        if (flag_set_second_pending(entity))
            state->look_delay = PAL_FRAMES(math_random_int_range(120, 150));
        if (state->aim.found == 1 || state->was_hit) {
            moby_set_state(entity, ENDAKO_ACTOR_AIMS, ENDAKO_ACTOR_FIGHTS);
            if (entity->next_seq != 4)
                anim_start_blended_pal(entity, 4, 0, 17);
            state->was_hit = 0;
        } else if (!state->look_delay) {
            if (vec_distance_xy(entity->position, g_hero.motion.pos) > 24.0f) {
                moby_set_state(entity, ENDAKO_ACTOR_STANDS, ENDAKO_ACTOR_IS_CALM);
                if (entity->next_seq != 0)
                    anim_start_blended_pal(entity, 0, 0, 17);
            } else {
                moby_set_state(entity, ENDAKO_ACTOR_WALKS, ENDAKO_ACTOR_FIGHTS);
                if (entity->next_seq != 3)
                    anim_start_blended_pal(entity, 3, 0, 17);
            }
        }
        break;
    case ENDAKO_ACTOR_FIGHTS:
        if (flag_set_second_pending(entity))
            state->attack_delay = PAL_FRAMES(math_random_int_range(400, 500));
        if (state->aim.found != 1 && entity->state == ENDAKO_ACTOR_AIMS && !state->attack_delay) {
            moby_set_state(entity, ENDAKO_ACTOR_LOOKS_AROUND, ENDAKO_ACTOR_IS_ALERT);
            if (entity->next_seq != 2)
                anim_start_blended_pal(entity, 2, 0, 17);
        }
        break;
    case ENDAKO_ACTOR_WAS_HIT:
        flags = moby_dispatch_action_by_kind(entity, &state->reaction.fade.timer);
        if ((flags & 1) || (entity->next_seq == 8 && math_is_value_within_step_pal(entity, 8.0f))) {
            matrix_mul_vec3(spawnPosition, g_rivet_bot_spawn_offset, entity->rot_rows);
            FastVecAdd(spawnPosition, spawnPosition, entity->position);
            part_spawn_explosion_with_sparks_pal(entity, spawnPosition, -1, 0.5f, 13.0f);
            FastVecSub(targetPosition, entity->position, g_hero.motion.pos);
            targetPosition[2] = 0;
            vec_scale_to_length(targetPosition, targetPosition, 0.120000005f);
            part_spawn_effect_burst(entity, 0xA0D, 5, 0, 0, 0, 0, g_zero_vector_l03);
            PlayMobySound(6, 0, entity);
            if (state->slot != -1) {
                if (g_sound_state.voices[state->slot].moby == entity && g_sound_state.voices[state->slot].state)
                    snd_stop_voice(state->slot);
            }
            state->slot = -1;
            SetDeathBits_pal(entity, 0, 3);
            DeleteMoby(entity);
            return;
        }
        if (flags & 2) {
            moby_set_state(entity, ENDAKO_ACTOR_AIMS, ENDAKO_ACTOR_FIGHTS);
            if (entity->next_seq != 4)
                anim_start_blended_pal(entity, 4, 0, 17);
        }
        break;
    }

    switch (entity->state) {
    case ENDAKO_ACTOR_STANDS:
    case ENDAKO_ACTOR_LOOKS_AROUND:
        break;
    case ENDAKO_ACTOR_STARTS_WALK:
        {
            u8 *rotation = &entity->rot[2];
            float angle = fast_arc_tan(state->aim.position[0] - entity->position[0],
                                        state->aim.position[1] - entity->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, &state->move.turn_velocity,
                          PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        }
        moby_set_state(entity, ENDAKO_ACTOR_WALKS, -1);
        if (entity->next_seq != 3)
            anim_start_blended_pal(entity, 3, 0, 17);
        break;
    case ENDAKO_ACTOR_WALKS:
        {
            u8 *rotation = &entity->rot[2];
            float angle = fast_arc_tan(state->aim.position[0] - entity->position[0],
                                        state->aim.position[1] - entity->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, &state->move.turn_velocity,
                          PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        }
        rivet_bot_move_along_path_pal(entity);
        if (entity->state_time > PAL_FRAMES(60)) {
            moby_set_state(entity, ENDAKO_ACTOR_AIMS, -1);
            if (entity->next_seq != 4)
                anim_start_blended_pal(entity, 4, 0, 17);
        }
        break;
    case ENDAKO_ACTOR_AIMS:
        if (flag_set_first_pending(entity)) {
            state->throw_distance = 4.0f;
            state->throw_speed = math_random_float_range(3.5f, 4.5f) * PAL_SPEED(PER_SEC(1));
            state->unk_356 = 0;
            state->unk_354 = 0;
        }
        {
            u8 *rotation = &entity->rot[2];
            float angle = fast_arc_tan(state->aim.position[0] - entity->position[0],
                                        state->aim.position[1] - entity->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, &state->move.turn_velocity,
                          PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        }
        rivet_bot_move_along_path_pal(entity);
        {
            float first = fast_arc_tan(state->throw_distance, g_rivet_bot_helper_arg);
            float second = g_rivet_bot_second_value;
            float value;

            state->joint0_turn.goal[0] = first;
            value = fast_arc_tan(state->throw_distance, second);
            state->joint1_turn.goal[2] = value;
            state->joint0_turn.goal[2] = -value;
            state->joint1_turn.goal[0] = -state->joint0_turn.goal[0];
        }
        ApproachValue(&state->throw_distance, 16.0f, state->throw_speed);
        hit = 0;
        if (math_is_value_within_step_pal(entity, 1.0f)) {
            hit = 1;
            moby_transform_joint_to_world(entity, 2, spawnPosition);
        } else if (math_is_value_within_step_pal(entity, 11.0f)) {
            hit = 1;
            moby_transform_joint_to_world(entity, 3, spawnPosition);
        }
        if (hit) {
            float *target = targetPosition;
            float spread = math_random_signed_float_range(0, 0.5f);

            moby_compute_local_point(entity, target, state->throw_distance, spread, 0);
            FastVecSub(direction, targetPosition, spawnPosition);
            vec_scale_to_length(direction, direction, g_rivet_bot_shot_speed * PAL_SPEED(PER_SEC(1)));
            coll_sweep_from_object(entity, spawnPosition, 1, 0, 1, 0, 0.666f, (float)state->info.damage, 1.0f);
            trail_projectile_spawn_pal(entity, spawnPosition, direction, state->info.damage);
            *(VecQuad *)effectPosition = 0;
            effectPosition[0] = 2.5f;
            effectPosition[2] = 0.5f;
            matrix_mul_vec3(effectPosition, effectPosition, entity->rot_rows);
            FastVecAdd(effectPosition, effectPosition, entity->position);
            coll_sweep_from_object(entity, effectPosition, 1, 0, 1, 0, 1.5f, (float)state->info.damage, 3.0f);
        }
        if (entity->anim_flags & MOBY_ANIM_ENDED) {
            state->unk_356 = 0;
            state->unk_354 = 0;
        }
        if (state->throw_distance >= 12.0f) {
            moby_set_state(entity, ENDAKO_ACTOR_SHOOTS, -1);
            if (entity->next_seq != 5)
                anim_start_blended_pal(entity, 5, 0, 17);
        }
        break;
    case ENDAKO_ACTOR_SHOOTS:
        {
            u8 *rotation = &entity->rot[2];
            float angle = fast_arc_tan(state->aim.position[0] - entity->position[0],
                                        state->aim.position[1] - entity->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, &state->move.turn_velocity,
                          PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        }
        rivet_bot_move_along_path_pal(entity);
        if (entity->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(entity, ENDAKO_ACTOR_AIMS, -1);
            if (entity->next_seq != 4)
                anim_start_blended_pal(entity, 4, 0, 17);
        }
        break;
    }
    part_fire_blend_particles_pal(entity);
}
