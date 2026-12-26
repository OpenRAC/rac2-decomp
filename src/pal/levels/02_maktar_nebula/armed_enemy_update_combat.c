#include "common.h"
#include "structs/moby.h"
/* The animation flag byte belongs to the incoming actor. All six measured
 * reads use this one field view, including the two snapshots taken before the
 * distance comparison even on its abandon path. This is a partial view, never
 * an owning allocation. */
typedef struct {
    unsigned char reserved[0x60];
    volatile unsigned char animation_flags;
} ActorAnimationFlags;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad quad; float f[4]; } Vector;
typedef struct { float x, y, z, w; } Position;
typedef struct { char pad[0x10]; Position position; } ActorPosition;
typedef struct { char pad[0x80]; Vector position; } PlayerPosition;
extern char g_hero_state[] NOT_SDA;
extern int g_armed_enemy_attack_counter __attribute__((sda));
extern void armed_enemy_update_pal(char *), armed_enemy_return_to_idle_pal(char *), moby_start_anim_fast_pal(char *), moby_start_anim_slow_pal(char *), armed_enemy_finish_frame(char *), armed_enemy_update_attack_variant(char *);
extern void armed_enemy_pick_point_near_target(char *, float *), armed_enemy_release_held_object_pal(char *, Quad *), enemy_release_effect_record(char *), moby_set_anim_type_three_pal(void *, int, int);
extern int AimAtGroupEntityInConeL02_pal(char *), armed_enemy_try_close_attack_pal(char *), flag_set_first_pending(u8 *), flag_set_second_pending(u8 *), math_random_int_below(int), arena_get_state_word(char *), coll_point_inside_record_volume(void *, int), cam_hook_return_minus_one(char *);
extern char *arena_get_camera_point(char *);
extern float fast_arc_tan(float, float), vec_distance_xy(void *, void *), FastDiffRots(float, float), moby_get_anim_value(char *);
/* Retail forwards the final dot product in F0. */
extern float vec_normalized_direction_dot(char *, char *);
extern void moby_set_state(u8 *, int, int), anim_start_blended_pal(char *, int, int, int);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern int moby_step_controller_pal(void *, void *, float);
extern int moby_turn_toward_target_and_step_pal(char *, float *, float);
extern void AttachManipulator(u8 *, u32, u8 *), FastMemSet(char *, int, int), vec_random_direction(float *, float, float);
extern int moby_step_at_own_position_factor_pal(u8 *, float);
extern int moby_step_at_own_position_pal(char *);
extern unsigned long moby_dispatch_action_by_kind(void *, void *);
/* This interleaving preserves the four integer and four FP argument banks. */
extern void part_spawn_masked_debris_pal(char *, int, float *, float, float, float, float, u8);
extern void part_queue_moby_for_glow(char *, int, void (*)(char *));
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);

/* Matches func_L02_003D0408 with PAL addresses, symbols, and 50Hz constants. */
void armed_enemy_update_combat_pal(Moby *self) {
    Vector target, scratch;
    char *state, *owner, *point;
    char *target_object;
    float heading, distance, turn, time, saved, target_x, target_y, self_x, self_y;
    unsigned long flags;
    long previous;
    int anim_flags;
    int state_byte = (u8)(s8)self->state;
    if (state_byte == 1 || !self || state_byte == 0xFE || state_byte == 0xFD) return;
    state = self->pvars;
    armed_enemy_update_pal(self);
    flags = 0;
    state_byte = (u8)(s8)self->state;
    if (state_byte == 1 || state_byte == 0xFE || state_byte == 0xFD) return;
    if (!*(short *)(state + 0x2F6)) {
        *(char **)(state + 0x2E0) = 0;
        if ((u8)(s8)self->behavior != 2 && (u8)(s8)self->behavior != 7 && (u8)(s8)self->behavior != 1) armed_enemy_return_to_idle_pal(self);
    }
    target_object = *(char **)(state + 0x2E0);
    if (target_object) {
        target.quad = *(Quad *)(target_object + 0x10);
        self_x = ((ActorPosition *)self)->position.x;
        self_y = ((ActorPosition *)self)->position.y;
        target_x = ((ActorPosition *)*(char **)(state + 0x2E0))->position.x;
        target_y = ((ActorPosition *)*(char **)(state + 0x2E0))->position.y;
        target_x -= self_x;
        target_y -= self_y;
        heading = fast_arc_tan(target_x, target_y);
    } else {
        target.quad = *(Quad *)(g_hero_state + 0x80);
        self_x = ((ActorPosition *)self)->position.x;
        self_y = ((ActorPosition *)self)->position.y;
        target_x = ((PlayerPosition *)g_hero_state)->position.f[0];
        target_y = ((PlayerPosition *)g_hero_state)->position.f[1];
        target_x -= self_x;
        target_y -= self_y;
        heading = fast_arc_tan(target_x, target_y);
    }
    distance = vec_distance_xy(self->position, &target);
    switch ((u8)(s8)self->behavior) {
    case 2:
        if (flag_set_second_pending((u8 *)self)) {
            owner = self->parent; point = arena_get_camera_point(owner);
            if ((u8)(s8)self->next_seq != 3) anim_start_blended_pal(self, 3, 0, 8);
            self->unk_BC = 0; armed_enemy_pick_point_near_target(self, (float *)point); self->state_time = 10000;
        }
        if ((u8)(s8)self->unk_BC == 1 && self->state_time > 250) {
            switch (math_random_int_below(2)) {
            case 0: if ((u8)(s8)self->next_seq != 1) anim_start_blended_pal(self, 1, 0, 8); break;
            case 1: if (self->next_seq) anim_start_blended_pal(self, 0, 0, 8); break;
            }
            self->state_time = math_random_int_below(83);
        }
        if (*(short *)(state + 0x2F6)) moby_start_anim_fast_pal(self);
        point = state + 0x2D0;
        if (!self->unk_BC) {
            if (vec_distance_xy(self->position, point) < 0.5f) { self->unk_BC = 1; break; }
        }
        moby_step_controller_pal(self, point, heading);
        break;
    case 5:
        if (((ActorAnimationFlags *)self)->animation_flags & 2) moby_start_anim_slow_pal(self);
        break;
    case 3:
        if (!AimAtGroupEntityInConeL02_pal(self)) {
            switch ((u8)(s8)self->seq) {
            case 2: moby_l01_turn_toward_target_pal(self, (char *)&target); break;
            case 3: moby_turn_toward_target_and_step_pal(self, target.f, *(float *)(state + 0x2E8)); break;
            }
        }
        break;
    case 4:
        if (distance > 14) moby_start_anim_fast_pal(self);
        else if (!armed_enemy_try_close_attack_pal(self)) {
            if (distance < 4) {
                turn = FastDiffRots(self->rot[2], heading);
                if (turn < 0.26179942f) { moby_set_state((u8 *)self, 11, -1); break; }
            }
            if ((u8)(s8)self->state == 11 && distance > 5) moby_set_state((u8 *)self, 10, -1);
        }
        break;
    case 6: moby_step_at_own_position_factor_pal((u8 *)self, heading); break;
    case 7:
        flags = moby_dispatch_action_by_kind(self, state + 0x50);
        if (*(float *)(state + 0x20) <= 1 && *(char **)(state + 0x2E4)) {
            scratch.quad = *(Quad *)(*(char **)(state + 0x2E4) + 0x10); armed_enemy_release_held_object_pal(self, &scratch.quad);
        }
        if (*(float *)(state + 0x20) <= 0 && !*(u8 *)(state + 0x291)) {
            FastMemSet(state + 0x290, 0, 64); AttachManipulator((u8 *)self, 3, (u8 *)(state + 0x290));
            *(float *)(state + 0x2B8) = 0.0001f; *(float *)(state + 0x2B4) = 0.0001f; *(float *)(state + 0x2B0) = 0.0001f; state[0x292] = 1;
            vec_random_direction(scratch.f, 0.020000001416f, 0.060000002384f);
            part_spawn_masked_debris_pal(self, 0x20, scratch.f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        }
        if (!(flags & 1UL)) {
            if (!(*(float *)(state + 0x20) <= 0 && self->state_time > 50)) break;
        }
        self->collision = 0; moby_set_anim_type_three_pal(self, 0, -1); part_queue_moby_for_glow(self, 0, enemy_release_effect_record);
        break;
    }
    switch ((u8)(s8)self->state) {
    case 3:
        if (flag_set_first_pending((u8 *)self)) {
            self->unk_BC = 0; if (self->next_seq) anim_start_blended_pal(self, 0, 0, 0); *(int *)(state + 0x13C) = -1;
        }
        if (!self->unk_BC && (int)self->state_time > (int)*(short *)(state + 0x2FC)) {
            if ((u8)(s8)self->next_seq != 3) anim_start_blended_pal(self, 3, 0, 8); self->unk_BC = 1;
        } else if ((u8)(s8)self->unk_BC == 1) {
            owner = self->parent;
            if (coll_point_inside_record_volume(self->position, arena_get_state_word(owner))) {
                moby_set_state((u8 *)self, 4, 2); *(int *)(state + 0x13C) = cam_hook_return_minus_one(self->parent);
            }
            point = arena_get_camera_point(self->parent); moby_l01_turn_toward_target_pal(self, point);
        }
        break;
    case 7:
        if (distance < 4 || self->state_time > 375 || *(int *)(state + 0x180) > 25) moby_start_anim_fast_pal(self);
        break;
    case 6:
        if (distance > 14) {
            moby_set_controller_speed_limits((u8 *)self, 0.00800000038f, 0.1240000054f, 0.0050265491f, 0.50265491f);
            moby_set_state((u8 *)self, 7, 3); if ((u8)(s8)self->next_seq != 3) anim_start_blended_pal(self, 3, 0, 8);
        } else if (distance < 4 || *(int *)(state + 0x180) > 25) moby_start_anim_slow_pal(self);
        break;
    case 10:
        time = moby_get_anim_value(self); turn = vec_normalized_direction_dot(self, (char *)&target);
        if (turn > 0.01f) { moby_set_state((u8 *)self, 9, -1); if ((u8)(s8)self->next_seq != 5) anim_start_blended_pal(self, 5, 0, 8); }
        else if (turn < -0.01f) { moby_set_state((u8 *)self, 8, -1); if ((u8)(s8)self->next_seq != 4) anim_start_blended_pal(self, 4, 0, 8); moby_step_at_own_position_factor_pal((u8 *)self, heading); break; }
        else if (distance < 4) moby_set_state((u8 *)self, 11, -1);
        else {
            if (time < 2) moby_set_controller_speed_limits((u8 *)self, 0.00800000038f, 0.0400000028f, 0.0050265491f, 0.50265491f);
            else if ((time > 10 && moby_get_anim_value(self) < 17) || !(time < 20)) goto face_target;
            moby_l01_turn_toward_target_pal(self, (char *)&target); break;
        }
face_target:
        moby_step_at_own_position_factor_pal((u8 *)self, heading); break;
    case 8:
        if (vec_normalized_direction_dot(self, (char *)&target) > -0.01f) {
            moby_set_state((u8 *)self, 10, -1); if ((u8)(s8)self->next_seq != 6) anim_start_blended_pal(self, 6, 0, 8); moby_step_at_own_position_pal(self);
        } else if (moby_get_anim_value(self) > 5) {
            saved = *(float *)(state + 0x130); *(float *)(state + 0x130) = 0.01745329424738884f;
            moby_step_at_own_position_factor_pal((u8 *)self, heading); *(float *)(state + 0x130) = saved;
        }
        break;
    case 9:
        if (vec_normalized_direction_dot(self, (char *)&target) < 0.01f) {
            moby_set_state((u8 *)self, 10, -1); if ((u8)(s8)self->next_seq != 6) anim_start_blended_pal(self, 6, 0, 8); moby_step_at_own_position_pal(self);
        } else if (moby_get_anim_value(self) > 5) {
            saved = *(float *)(state + 0x130); *(float *)(state + 0x130) = 0.01745329424738884f;
            moby_step_at_own_position_factor_pal((u8 *)self, heading); *(float *)(state + 0x130) = saved;
        }
        break;
    case 11:
        if (flag_set_first_pending((u8 *)self) && (u8)(s8)self->next_seq != 1) anim_start_blended_pal(self, 1, 0, 8);
        moby_step_at_own_position_factor_pal((u8 *)self, heading);
        /* fall through */
    case 19: case 20:
        if (flags & 2UL) armed_enemy_return_to_idle_pal(self);
        break;
    case 13:
        if (((ActorAnimationFlags *)self)->animation_flags & 2) { self->anim_speed = 0.5f; moby_set_state((u8 *)self, 14, -1); if ((u8)(s8)self->next_seq != 9) anim_start_blended_pal(self, 9, 0, 8); }
        break;
    case 14:
        if (distance < 4) {
            g_armed_enemy_attack_counter = 0; self->anim_speed = 1; moby_set_state((u8 *)self, 15, -1);
            if ((u8)(s8)self->next_seq != 10) anim_start_blended_pal(self, 10, 10, 8);
        } else {
            anim_flags = ((ActorAnimationFlags *)self)->animation_flags; previous = anim_flags;
            if (distance > 4) goto abandon_attack;
            if (!(previous & 2)) break;
            previous = g_armed_enemy_attack_counter++;
            if (previous < 3) break;
            g_armed_enemy_attack_counter = 0; self->anim_speed = 1;
            armed_enemy_return_to_idle_pal(self);
        }
        break;
    case 15: case 18:
        if (((ActorAnimationFlags *)self)->animation_flags & 2) {
            *(short *)(state + 0x2F8) = 0;
            if (*(char **)(g_hero_state + 0x249C) == self) {
                moby_set_state((u8 *)self, 12, 5); if ((u8)(s8)self->next_seq != 7) anim_start_blended_pal(self, 7, 0, 8);
            } else armed_enemy_return_to_idle_pal(self);
        }
        armed_enemy_update_attack_variant(self); break;
    case 16:
        if (((ActorAnimationFlags *)self)->animation_flags & 2) { self->anim_speed = 0.5f; moby_set_state((u8 *)self, 17, -1); if ((u8)(s8)self->next_seq != 12) anim_start_blended_pal(self, 12, 0, 8); }
        break;
    case 17:
        if (distance < 4) {
            g_armed_enemy_attack_counter = 0; self->anim_speed = 1; moby_set_state((u8 *)self, 18, -1);
            if ((u8)(s8)self->next_seq != 13) anim_start_blended_pal(self, 13, 10, 8);
        } else {
            anim_flags = ((ActorAnimationFlags *)self)->animation_flags; previous = anim_flags;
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
