#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/armed_enemy.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/camera.h"
#include "pal_frames.h"

typedef struct {
    unsigned char reserved[0x60];
    volatile unsigned char animation_flags;
} ActorAnimationFlags;

typedef struct { char pad[0x10]; Vec4f position; } ActorPosition;

/* The animation flag byte belongs to the incoming actor. All six measured
 * reads use this one field view, including the two snapshots taken before the
 * distance comparison even on its abandon path. This is a partial view, never
 * an owning allocation. */

extern int g_armed_enemy_attack_counter __attribute__((sda));
extern void armed_enemy_update_pal(char *), armed_enemy_return_to_idle_pal(char *), moby_start_anim_fast_pal(char *), moby_start_anim_slow_pal(char *), armed_enemy_finish_frame(char *), armed_enemy_update_attack_variant(char *);
extern void armed_enemy_pick_point_near_target(char *, float *), armed_enemy_release_held_object_pal(char *, VecQuad *), enemy_release_effect_record(char *), moby_set_anim_type_three_pal(void *, int, int);
extern int AimAtGroupEntityInConeL02_pal(char *), armed_enemy_try_close_attack_pal(char *), arena_get_state_word(char *);
extern char *arena_get_camera_point(char *);
/* Retail forwards the final dot product in F0. */
extern void anim_start_blended_pal(char *, int, int, int);
extern int moby_turn_toward_target_l01_pal(char *, char *);
extern int moby_step_controller_pal(void *, void *, float);
extern int moby_turn_toward_target_and_step_pal(char *, float *, float);
extern int moby_step_at_own_position_factor_pal(u8 *, float);
extern int moby_step_at_own_position_pal(char *);
/* This interleaving preserves the four integer and four FP argument banks. */
extern void part_spawn_masked_debris_pal(char *, int, float *, float, float, float, float, u8);

/* Matches armed_enemy_update_combat with PAL addresses, symbols, and 50Hz constants. */
void armed_enemy_update_combat_pal(Moby *self) {
    Vec4 target, scratch;
    ArmedEnemyVars *state;
    Moby *owner;
    char *point;
    Moby *targetObject;
    float heading, distance, turn, time, saved, targetX, targetY, selfX, selfY;
    unsigned long flags;
    long previous;
    int animationFlags;
    int stateByte = (u8)(s8)self->state;
    if (stateByte == 1 || !self || stateByte == 0xFE || stateByte == 0xFD) return;
    state = self->pvars;
    armed_enemy_update_pal(self);
    flags = 0;
    stateByte = (u8)(s8)self->state;
    if (stateByte == 1 || stateByte == 0xFE || stateByte == 0xFD) return;
    if (!state->unk_2F6) {
        state->partner = 0;
        if ((u8)(s8)self->behavior != ARMED_ENEMY_WANDERS && (u8)(s8)self->behavior != ARMED_ENEMY_IS_HIT && (u8)(s8)self->behavior != 1) armed_enemy_return_to_idle_pal(self);
    }
    targetObject = state->partner;
    if (targetObject) {
        target.q = *(VecQuad *)targetObject->position;
        selfX = ((ActorPosition *)self)->position.x;
        selfY = ((ActorPosition *)self)->position.y;
        targetX = ((ActorPosition *)(state->partner))->position.x;
        targetY = ((ActorPosition *)(state->partner))->position.y;
        targetX -= selfX;
        targetY -= selfY;
        heading = fast_arc_tan(targetX, targetY);
    } else {
        target.q = *(VecQuad *)&g_hero.motion;
        selfX = ((ActorPosition *)self)->position.x;
        selfY = ((ActorPosition *)self)->position.y;
        targetX = g_hero.motion.pos[0];
        targetY = g_hero.motion.pos[1];
        targetX -= selfX;
        targetY -= selfY;
        heading = fast_arc_tan(targetX, targetY);
    }
    distance = vec_distance_xy(self->position, &target);
    switch ((u8)(s8)self->behavior) {
    case ARMED_ENEMY_WANDERS:
        if (flag_set_second_pending(self)) {
            owner = self->parent; point = arena_get_camera_point(owner);
            if ((u8)(s8)self->next_seq != 3) anim_start_blended_pal(self, 3, 0, PAL_FRAMES(10));
            self->command = 0; armed_enemy_pick_point_near_target(self, (float *)point); self->state_time = 10000;
        }
        if ((u8)(s8)self->command == 1 && self->state_time > PAL_FRAMES(300)) {
            switch (math_random_int_below(2)) {
            case 0: if ((u8)(s8)self->next_seq != 1) anim_start_blended_pal(self, 1, 0, PAL_FRAMES(10)); break;
            case 1: if (self->next_seq) anim_start_blended_pal(self, 0, 0, PAL_FRAMES(10)); break;
            }
            self->state_time = math_random_int_below(PAL_FRAMES(100));
        }
        if (state->unk_2F6) moby_start_anim_fast_pal(self);
        point = state->goal;
        if (!self->command) {
            if (vec_distance_xy(self->position, point) < 0.5f) { self->command = 1; break; }
        }
        moby_step_controller_pal(self, point, heading);
        break;
    case ARMED_ENEMY_GESTURES:
        if (((ActorAnimationFlags *)self)->animation_flags & 2) moby_start_anim_slow_pal(self);
        break;
    case ARMED_ENEMY_AIMS:
        if (!AimAtGroupEntityInConeL02_pal(self)) {
            switch ((u8)(s8)self->seq) {
            case 2: moby_turn_toward_target_l01_pal(self, &target); break;
            case 3: moby_turn_toward_target_and_step_pal(self, target.f, state->turn_direction); break;
            }
        }
        break;
    case ARMED_ENEMY_FIGHTS:
        if (distance > 14) moby_start_anim_fast_pal(self);
        else if (!armed_enemy_try_close_attack_pal(self)) {
            if (distance < 4) {
                turn = FastDiffRots(self->rot[2], heading);
                if (turn < DEG_PER_SEC(900)) { moby_set_state(self, ARMED_ENEMY_BACKS_AWAY, -1); break; }
            }
            if ((u8)(s8)self->state == ARMED_ENEMY_BACKS_AWAY && distance > 5) moby_set_state(self, ARMED_ENEMY_CIRCLES, -1);
        }
        break;
    case ARMED_ENEMY_IS_PUSHED: moby_step_at_own_position_factor_pal(self, heading); break;
    case ARMED_ENEMY_IS_HIT:
        flags = moby_dispatch_action_by_kind(self, &state->reaction.fade.timer);
        if (state->info.health <= 1 && state->child) {
            scratch.q = *(VecQuad *)state->child->position; armed_enemy_release_held_object_pal(self, &scratch.q);
        }
        if (state->info.health <= 0 && !state->joint3_part.attached) {
            FastMemSet(&state->joint3_part, 0, 64); AttachManipulator(self, 3, (u8 *)(&state->joint3_part));
            state->joint3_part.scale.f[2] = 0.0001f; state->joint3_part.scale.f[1] = 0.0001f; state->joint3_part.scale.f[0] = 0.0001f; state->joint3_part.scale_on = 1;
            vec_random_direction(scratch.f, PAL_SPEED(PER_SEC(1)), 0.060000002f);
            part_spawn_masked_debris_pal(self, 0x20, scratch.f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        }
        if (!(flags & 1UL)) {
            if (!(state->info.health <= 0 && self->state_time > PAL_FRAMES(60))) break;
        }
        self->collision = 0; moby_set_anim_type_three_pal(self, 0, -1); part_queue_moby_for_glow(self, 0, enemy_release_effect_record);
        break;
    }
    switch ((u8)(s8)self->state) {
    case ARMED_ENEMY_STANDS:
        if (flag_set_first_pending(self)) {
            self->command = 0; if (self->next_seq) anim_start_blended_pal(self, 0, 0, 0); state->move.area_path = -1;
        }
        if (!self->command && (int)self->state_time > (int)state->delay) {
            if ((u8)(s8)self->next_seq != 3) anim_start_blended_pal(self, 3, 0, PAL_FRAMES(10)); self->command = 1;
        } else if ((u8)(s8)self->command == 1) {
            owner = self->parent;
            if (coll_point_inside_record_volume(self->position, arena_get_state_word(owner))) {
                moby_set_state(self, 4, ARMED_ENEMY_WANDERS); state->move.area_path = cam_hook_return_minus_one(self->parent);
            }
            point = arena_get_camera_point(self->parent); moby_turn_toward_target_l01_pal(self, point);
        }
        break;
    case ARMED_ENEMY_RUNS:
        if (distance < 4 || self->state_time > PAL_FRAMES(450) || state->move.blocked_frames > PAL_FRAMES(30)) moby_start_anim_fast_pal(self);
        break;
    case ARMED_ENEMY_WALKS:
        if (distance > 14) {
            moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(20)), 0.124000005f, PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
            moby_set_state(self, ARMED_ENEMY_RUNS, ARMED_ENEMY_AIMS); if ((u8)(s8)self->next_seq != 3) anim_start_blended_pal(self, 3, 0, 8);
        } else if (distance < 4 || state->move.blocked_frames > 25) moby_start_anim_slow_pal(self);
        break;
    case ARMED_ENEMY_CIRCLES:
        time = moby_get_anim_value(self); turn = vec_normalized_direction_dot(self, (char *)&target);
        if (turn > 0.01f) { moby_set_state(self, ARMED_ENEMY_SIDESTEPS_RIGHT, -1); if ((u8)(s8)self->next_seq != 5) anim_start_blended_pal(self, 5, 0, PAL_FRAMES(10)); }
        else if (turn < -0.01f) { moby_set_state(self, ARMED_ENEMY_SIDESTEPS_LEFT, -1); if ((u8)(s8)self->next_seq != 4) anim_start_blended_pal(self, 4, 0, PAL_FRAMES(10)); moby_step_at_own_position_factor_pal(self, heading); break; }
        else if (distance < 4) moby_set_state(self, ARMED_ENEMY_BACKS_AWAY, -1);
        else {
            if (time < 2) moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(20)), PAL_SPEED(PER_SEC(2)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
            else if ((time > 10 && moby_get_anim_value(self) < 17) || !(time < 20)) goto face_target;
            moby_turn_toward_target_l01_pal(self, &target); break;
        }
face_target:
        moby_step_at_own_position_factor_pal(self, heading); break;
    case ARMED_ENEMY_SIDESTEPS_LEFT:
        if (vec_normalized_direction_dot(self, (char *)&target) > -0.01f) {
            moby_set_state(self, ARMED_ENEMY_CIRCLES, -1); if ((u8)(s8)self->next_seq != 6) anim_start_blended_pal(self, 6, 0, 8); moby_step_at_own_position_pal(self);
        } else if (moby_get_anim_value(self) > 5) {
            saved = state->move.walk_angle; state->move.walk_angle = DEG(1);
            moby_step_at_own_position_factor_pal(self, heading); state->move.walk_angle = saved;
        }
        break;
    case ARMED_ENEMY_SIDESTEPS_RIGHT:
        if (vec_normalized_direction_dot(self, (char *)&target) < 0.01f) {
            moby_set_state(self, ARMED_ENEMY_CIRCLES, -1); if ((u8)(s8)self->next_seq != 6) anim_start_blended_pal(self, 6, 0, 8); moby_step_at_own_position_pal(self);
        } else if (moby_get_anim_value(self) > 5) {
            saved = state->move.walk_angle; state->move.walk_angle = DEG(1);
            moby_step_at_own_position_factor_pal(self, heading); state->move.walk_angle = saved;
        }
        break;
    case ARMED_ENEMY_BACKS_AWAY:
        if (flag_set_first_pending(self) && (u8)(s8)self->next_seq != 1) anim_start_blended_pal(self, 1, 0, PAL_FRAMES(10));
        moby_step_at_own_position_factor_pal(self, heading);
        /* fall through */
    case 19: case 20:
        if (flags & 2UL) armed_enemy_return_to_idle_pal(self);
        break;
    case ARMED_ENEMY_STARTS_SPIN:
        if (((ActorAnimationFlags *)self)->animation_flags & 2) { self->anim_speed = 0.5f; moby_set_state(self, ARMED_ENEMY_SPINS, -1); if ((u8)(s8)self->next_seq != 9) anim_start_blended_pal(self, 9, 0, 8); }
        break;
    case ARMED_ENEMY_SPINS:
        if (distance < 4) {
            g_armed_enemy_attack_counter = 0; self->anim_speed = 1; moby_set_state(self, ARMED_ENEMY_ENDS_SPIN, -1);
            if ((u8)(s8)self->next_seq != 10) anim_start_blended_pal(self, 10, 10, 8);
        } else {
            animationFlags = ((ActorAnimationFlags *)self)->animation_flags; previous = animationFlags;
            if (distance > 4) goto abandon_attack;
            if (!(previous & 2)) break;
            previous = g_armed_enemy_attack_counter++;
            if (previous < 3) break;
            g_armed_enemy_attack_counter = 0; self->anim_speed = 1;
            armed_enemy_return_to_idle_pal(self);
        }
        break;
    case ARMED_ENEMY_ENDS_SPIN: case ARMED_ENEMY_ENDS_SWING:
        if (((ActorAnimationFlags *)self)->animation_flags & 2) {
            state->unk_2F8 = 0;
            if (g_hero.damage_source_moby == self) {
                moby_set_state(self, ARMED_ENEMY_LAUGHS, ARMED_ENEMY_GESTURES); if ((u8)(s8)self->next_seq != 7) anim_start_blended_pal(self, 7, 0, 8);
            } else armed_enemy_return_to_idle_pal(self);
        }
        armed_enemy_update_attack_variant(self); break;
    case ARMED_ENEMY_STARTS_SWING:
        if (((ActorAnimationFlags *)self)->animation_flags & 2) { self->anim_speed = 0.5f; moby_set_state(self, ARMED_ENEMY_SWINGS, -1); if ((u8)(s8)self->next_seq != 12) anim_start_blended_pal(self, 12, 0, 8); }
        break;
    case ARMED_ENEMY_SWINGS:
        if (distance < 4) {
            g_armed_enemy_attack_counter = 0; self->anim_speed = 1; moby_set_state(self, ARMED_ENEMY_ENDS_SWING, -1);
            if ((u8)(s8)self->next_seq != 13) anim_start_blended_pal(self, 13, 10, 8);
        } else {
            animationFlags = ((ActorAnimationFlags *)self)->animation_flags; previous = animationFlags;
            if (distance > 4) {
abandon_attack:
                self->anim_speed = 1; armed_enemy_return_to_idle_pal(self);
            } else if (previous & 2) {
                previous = g_armed_enemy_attack_counter++;
                if (previous > 2) { g_armed_enemy_attack_counter = 0; self->anim_speed = 1; armed_enemy_return_to_idle_pal(self); }
            }
        }
        break;
    }
    armed_enemy_finish_frame(self);
}
