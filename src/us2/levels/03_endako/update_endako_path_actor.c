#include "common.h"
#include "units.h"
#include "game/particles.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
/* UpdateEndakoPathActor_us2, the USA v2.00 copy of UpdateEndakoPathActor: the same C, where case 5 of the
   second switch clears the s16 fields state+0x356 and state+0x354 in two places: inside the
   flag_set_first_pending test, and in a new `if (entity[0x60] & 2)` before the 12.0f test. */
#include "pvars/endako_path_actor.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/voice.h"

extern void rivet_bot_init_check_hit(void *), rivet_bot_move_along_path(void *), part_fire_blend_particles(void *);
/* Integer and FP arguments retain their independent EE register-bank order. */
extern f32 math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern char *trail_projectile_spawn(void *, void *, void *, int);
extern u8 g_zero_vector_l03[] __attribute__((sda));
extern float g_rivet_bot_helper_arg __attribute__((sda));
extern float g_rivet_bot_second_value __attribute__((sda));
extern float g_rivet_bot_shot_speed __attribute__((sda));
/* The transform reads one complete vector; the file uses -G16 for its address. */
extern u8 g_rivet_bot_spawn_offset[16] __attribute__((sda));

/* Advance the path actor's behaviour, movement, animation and attack effects. */
void UpdateEndakoPathActor_us2(Moby *entity)
{
    EndakoPathActorVars *vars = entity->pvars;
    float spawnPosition[4] __attribute__((aligned(16)));
    float targetPosition[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float effectPosition[4] __attribute__((aligned(16)));
    int flags, hit;

    rivet_bot_init_check_hit(entity);

    switch (entity->behavior) {
    case ENDAKO_ACTOR_IS_CALM:
        if (flag_set_second_pending(entity))
            vars->timer = math_random_int_range(20, 60);
        if ((vars->aim.found == 1 || vars->was_hit != 0) && FastDecTimer(&vars->timer)) {
            moby_set_state(entity, ENDAKO_ACTOR_STARTS_WALK, ENDAKO_ACTOR_FIGHTS);
            if (entity->next_seq != 1)
                anim_start_blended(entity, 1, 0, 20);
            vars->was_hit = 0;
        }
        break;
    case ENDAKO_ACTOR_IS_ALERT:
        if (flag_set_second_pending(entity))
            vars->look_delay = math_random_int_range(120, 150);
        if (vars->aim.found == 1 || vars->was_hit) {
            moby_set_state(entity, ENDAKO_ACTOR_AIMS, ENDAKO_ACTOR_FIGHTS);
            if (entity->next_seq != 4)
                anim_start_blended(entity, 4, 0, 20);
            vars->was_hit = 0;
        } else if (!vars->look_delay) {
            if (vec_distance_xy(entity->position, g_hero.motion.pos) > 24.0f) {
                moby_set_state(entity, ENDAKO_ACTOR_STANDS, ENDAKO_ACTOR_IS_CALM);
                if (entity->next_seq != 0)
                    anim_start_blended(entity, 0, 0, 20);
            } else {
                moby_set_state(entity, ENDAKO_ACTOR_WALKS, ENDAKO_ACTOR_FIGHTS);
                if (entity->next_seq != 3)
                    anim_start_blended(entity, 3, 0, 20);
            }
        }
        break;
    case ENDAKO_ACTOR_FIGHTS:
        if (flag_set_second_pending(entity))
            vars->attack_delay = math_random_int_range(400, 500);
        if (vars->aim.found != 1 && entity->state == ENDAKO_ACTOR_AIMS && !vars->attack_delay) {
            moby_set_state(entity, ENDAKO_ACTOR_LOOKS_AROUND, ENDAKO_ACTOR_IS_ALERT);
            if (entity->next_seq != 2)
                anim_start_blended(entity, 2, 0, 20);
        }
        break;
    case ENDAKO_ACTOR_WAS_HIT:
        flags = moby_dispatch_action_by_kind(entity, &vars->reaction.fade.timer);
        if ((flags & 1) || (entity->next_seq == 8 && math_is_value_within_step(entity, 8.0f))) {
            matrix_mul_vec3(spawnPosition, g_rivet_bot_spawn_offset, entity->rot_rows);
            FastVecAdd(spawnPosition, spawnPosition, entity->position);
            part_spawn_explosion_with_sparks(entity, spawnPosition, -1, 0.5f, 13.0f);
            FastVecSub(targetPosition, entity->position, g_hero.motion.pos);
            targetPosition[2] = 0;
            vec_scale_to_length(targetPosition, targetPosition, PER_SEC(6));
            part_spawn_effect_burst(entity, 0xA0D, 5, 0, 0, 0, 0, g_zero_vector_l03);
            PlayMobySound(6, 0, entity);
            if (vars->slot != -1) {
                if (g_sound_state.voices[vars->slot].moby == entity && g_sound_state.voices[vars->slot].state)
                    snd_stop_voice(vars->slot);
            }
            vars->slot = -1;
            SetDeathBits(entity, 0, 3);
            DeleteMoby(entity);
            return;
        }
        if (flags & 2) {
            moby_set_state(entity, ENDAKO_ACTOR_AIMS, ENDAKO_ACTOR_FIGHTS);
            if (entity->next_seq != 4)
                anim_start_blended(entity, 4, 0, 20);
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
            float angle = fast_arc_tan(vars->aim.position[0] - entity->position[0],
                                        vars->aim.position[1] - entity->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, &vars->move.turn_velocity,
                          DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        }
        moby_set_state(entity, ENDAKO_ACTOR_WALKS, -1);
        if (entity->next_seq != 3)
            anim_start_blended(entity, 3, 0, 20);
        break;
    case ENDAKO_ACTOR_WALKS:
        {
            u8 *rotation = &entity->rot[2];
            float angle = fast_arc_tan(vars->aim.position[0] - entity->position[0],
                                        vars->aim.position[1] - entity->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, &vars->move.turn_velocity,
                          DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        }
        rivet_bot_move_along_path(entity);
        if (entity->state_time > 60) {
            moby_set_state(entity, ENDAKO_ACTOR_AIMS, -1);
            if (entity->next_seq != 4)
                anim_start_blended(entity, 4, 0, 20);
        }
        break;
    case ENDAKO_ACTOR_AIMS:
        if (flag_set_first_pending(entity)) {
            vars->throw_distance = 4.0f;
            vars->throw_speed = math_random_float_range(3.5f, 4.5f) * PER_SEC(1);
            vars->unk_356 = 0;
            vars->unk_354 = 0;
        }
        {
            u8 *rotation = &entity->rot[2];
            float angle = fast_arc_tan(vars->aim.position[0] - entity->position[0],
                                        vars->aim.position[1] - entity->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, &vars->move.turn_velocity,
                          DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        }
        rivet_bot_move_along_path(entity);
        {
            float first = fast_arc_tan(vars->throw_distance, g_rivet_bot_helper_arg);
            float second = g_rivet_bot_second_value;
            float value;

            vars->joint0_turn.goal[0] = first;
            value = fast_arc_tan(vars->throw_distance, second);
            vars->joint1_turn.goal[2] = value;
            vars->joint0_turn.goal[2] = -value;
            vars->joint1_turn.goal[0] = -vars->joint0_turn.goal[0];
        }
        ApproachValue(&vars->throw_distance, 16.0f, vars->throw_speed);
        hit = 0;
        if (math_is_value_within_step(entity, 1.0f)) {
            hit = 1;
            moby_transform_joint_to_world(entity, 2, spawnPosition);
        } else if (math_is_value_within_step(entity, 11.0f)) {
            hit = 1;
            moby_transform_joint_to_world(entity, 3, spawnPosition);
        }
        if (hit) {
            float *target = targetPosition;
            float spread = math_random_signed_float_range(0, 0.5f);

            moby_compute_local_point(entity, target, vars->throw_distance, spread, 0);
            FastVecSub(direction, targetPosition, spawnPosition);
            vec_scale_to_length(direction, direction, g_rivet_bot_shot_speed * PER_SEC(1));
            coll_sweep_from_object(entity, spawnPosition, 1, 0, 1, 0, 0.666f, (float)vars->info.damage, 1.0f);
            trail_projectile_spawn(entity, spawnPosition, direction, vars->info.damage);
            *(VecQuad *)effectPosition = 0;
            effectPosition[0] = 2.5f;
            effectPosition[2] = 0.5f;
            matrix_mul_vec3(effectPosition, effectPosition, entity->rot_rows);
            FastVecAdd(effectPosition, effectPosition, entity->position);
            coll_sweep_from_object(entity, effectPosition, 1, 0, 1, 0, 1.5f, (float)vars->info.damage, 3.0f);
        }
        if (entity->anim_flags & MOBY_ANIM_ENDED) {
            vars->unk_356 = 0;
            vars->unk_354 = 0;
        }
        if (vars->throw_distance >= 12.0f) {
            moby_set_state(entity, ENDAKO_ACTOR_SHOOTS, -1);
            if (entity->next_seq != 5)
                anim_start_blended(entity, 5, 0, 20);
        }
        break;
    case ENDAKO_ACTOR_SHOOTS:
        {
            u8 *rotation = &entity->rot[2];
            float angle = fast_arc_tan(vars->aim.position[0] - entity->position[0],
                                        vars->aim.position[1] - entity->position[1]);

            math_approach_target_with_direction_mode(rotation, angle, &vars->move.turn_velocity,
                          DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        }
        rivet_bot_move_along_path(entity);
        if (entity->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(entity, ENDAKO_ACTOR_AIMS, -1);
            if (entity->next_seq != 4)
                anim_start_blended(entity, 4, 0, 20);
        }
        break;
    }
    part_fire_blend_particles(entity);
}
