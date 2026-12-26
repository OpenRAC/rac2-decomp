#include "names.h"
/* func_PAL_L02_003F4D60, the PAL copy of func_L02_003F0798: the same C, where rename func_L02_003F1298 becomes func_PAL_L02_003F5860; rename func_002A7470 becomes func_PAL_002A7E68; rename func_L01_00321178 becomes func_PAL_L01_00323068; rename func_L02_003FC248 becomes func_PAL_L02_004009A0; rename func_L02_003F18E8 becomes func_PAL_L02_003F5EB0; rename func_002B5278 becomes func_PAL_002B5E30; rename func_L02_003F1BA8 becomes func_PAL_L02_003F6170; rename func_002B4FF0 becomes func_PAL_002B5BA8; rename func_002B50E0 becomes func_PAL_002B5C98. */
/* func_PAL_L02_003F4D60: the combat actor update (animation, steering and attack states).
   Its own unit for -frac2-hazard-labels: two branches target the mtc1 hazard nop. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CombatActorVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x117];
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ u8 pad_150[0x350];
    /* 0x4A0 */ f32 target[4];
    /* 0x4B0 */ void *unk_4B0;
    /* 0x4B4 */ f32 unk_4B4;
    /* 0x4B8 */ u8 pad_4B8[0x14];
    /* 0x4CC */ f32 unk_4CC;
    /* 0x4D0 */ s32 unk_4D0;
    /* 0x4D4 */ u8 pad_4D4[0x16];
    /* 0x4EA */ s16 unk_4EA;
    /* 0x4EC */ s16 unk_4EC;
    /* 0x4EE */ s16 sub_state;
    /* 0x4F0 */ s16 unk_4F0;
} CombatActorVars;

extern void moby_set_state(u8 *, int, int);
extern int math_random_int_below(int);
extern void anim_start_blended_pal(char *, int, int, int);
extern float fast_arc_tan(float, float);
extern s32 flag_set_first_pending(u8 *);
typedef int ActorVectorQuad __attribute__((mode(TI)));
extern void swaying_actor_update_pal(char *);
extern void actor_update_hit_timer(char *);
extern void actor_record_position_history(char *);
extern void actor_tear_down_pal(char *);
extern void actor_pick_approach_point(char *, char *);
extern void actor_save_state_and_switch(char *);
extern int moby_turn_toward_nearby_enemy_pal(char *);
extern char *arena_get_camera_point(char *);
extern s32 arena_get_state_word(char *);
extern void moby_set_anim_type_three_pal(char *, int, int);
extern int coll_point_inside_record_volume(void *, int);
extern int cam_hook_return_minus_one(char *);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern void widget_submit_effects(char *);
extern float vec_distance_xy(void *, void *);
extern float FastDiffRots(float, float);
extern int flag_set_second_pending(u8 *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern int moby_step_at_own_position_factor_pal(u8 *, float);
extern int moby_turn_toward_target_and_step_pal(char *, float *, float);
extern int moby_step_controller_pal(void *, void *, float);
extern float moby_get_anim_value(char *);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);

extern int moby_dispatch_action_by_kind(void *, void *);

/* Update the combat actor's animation, steering and attack-state transitions. */
void combat_actor_update_pal(Moby *object) {
    float target[4] __attribute__((aligned(16)));
    CombatActorVars *state;
    char *target_object;
    int flags;
    float heading;
    float distance;
    float angle;
    float animation_frame;
    unsigned char phase;

    phase = object->state;
    if (phase == 1) return;
    if (object == 0) return;
    if (phase == 0xFE) return;
    if (phase == 0xFD) return;
    state = object->pvars;
    swaying_actor_update_pal(object);
    phase = object->state;
    if (phase == 1 || phase == 0xFE || phase == 0xFD) return;
    if (state->unk_4EA == 0) {
        state->unk_4B0 = 0;
        if (object->behavior == 4) {
            moby_set_state((u8 *)object, 4, 2);
            if (math_random_int_below(2)) {
                if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 8);
            } else if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 8);
        }
    }
    if (state->unk_4B0 != 0) {
        *(ActorVectorQuad *)target = *(ActorVectorQuad *)(((char *)state->unk_4B0) + 0x10);
        target_object = state->unk_4B0;
        heading = fast_arc_tan(*(float *)(target_object + 0x10) - object->position[0],
                                *(float *)(target_object + 0x14) - object->position[1]);
    } else {
        *(ActorVectorQuad *)target = *(ActorVectorQuad *)&g_hero.motion;
        heading = fast_arc_tan(g_hero.motion.pos[0] - object->position[0],
                                g_hero.motion.pos[1] - object->position[1]);
    }
    distance = vec_distance_xy(object->position, target);
    switch (object->behavior) {
    case 2:
        if (flag_set_second_pending((u8 *)object)) {
            if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
            object->unk_BC = 0;
            moby_set_controller_speed_limits((u8 *)object, 0.0032000002f, 0.080000006f,
                         0.0016755164f, 0.12566373f);
            actor_pick_approach_point(object, arena_get_camera_point(object->parent));
            object->state_time = 10000;
        }
        if (object->unk_BC == 1 && object->state_time > 250) {
            switch (math_random_int_below(5)) {
            case 0: if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 8); break;
            case 1: if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 8); break;
            case 2: if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 8); break;
            case 3: if (object->next_seq != 6) anim_start_blended_pal(object, 6, 0, 8); break;
            case 4: if (object->next_seq != 7) anim_start_blended_pal(object, 7, 0, 8); break;
            }
            object->state_time = math_random_int_below(83);
        }
        if (state->unk_4EA != 0) {
            moby_set_state((u8 *)object, 5, 4);
            if (math_random_int_below(2)) {
                if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, 8);
            } else if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, 8);
        }
        angle = fast_arc_tan(target[0] - object->position[0],
                             target[1] - object->position[1]);
        angle = FastDiffRots(object->rot[2], angle);
        if (angle > 2.7925272f) actor_save_state_and_switch(object);
        if (object->unk_BC == 0 && vec_distance_xy(object->position, state->target) < 0.5f)
            object->unk_BC = 1;
        else
            moby_l01_turn_toward_target_pal(object, state->target);
        break;
    case 5:
        flags = moby_dispatch_action_by_kind(object, (char *)state + 0x60);
        if ((object->seq == 16 && math_random_int_below(30) == 0) || (flags & 1)) {
            moby_set_anim_type_three_pal(object, 0, -1);
            actor_tear_down_pal(object);
        } else if (flags & 2)
            moby_set_state((u8 *)object, 7, 4);
        break;
    }
    switch (object->state) {
    case 3:
        if (flag_set_first_pending((u8 *)object)) {
            object->unk_BC = 0;
            if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 0);
            state->unk_14C = -1;
        }
        if (object->unk_BC == 0 &&
            object->state_time > state->unk_4F0) {
            if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
            object->unk_BC = 1;
        } else if (object->unk_BC == 1) {
            if (coll_point_inside_record_volume(object->position, arena_get_state_word(object->parent))) {
                moby_set_state((u8 *)object, 4, 2);
                state->unk_14C = cam_hook_return_minus_one(object->parent);
            }
            moby_l01_turn_toward_target_pal(object, arena_get_camera_point(object->parent));
        }
        break;
    case 5:
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state((u8 *)object, 7, -1);
        break;
    case 6:
        if (flag_set_first_pending((u8 *)object)) {
            if (object->next_seq != 10) anim_start_blended_pal(object, 10, 0, 8);
            moby_set_controller_speed_limits((u8 *)object, 0.0064000003f, 0.16000001f,
                         0.010053098f, 1.0053098f);
        }
        moby_step_at_own_position_factor_pal((u8 *)object, heading);
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state((u8 *)object, state->unk_4EC, state->sub_state);
        break;
    case 7:
        if (flag_set_first_pending((u8 *)object) && object->next_seq != 11)
            anim_start_blended_pal(object, 11, 0, 12);
        if (object->seq == 8 && distance > 15.0f) {
            if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 3);
            moby_set_controller_speed_limits((u8 *)object, 0.0064000003f, 0.16000001f,
                         0.0016755164f, 0.12566373f);
        } else if (object->seq == 11 && distance < 7.0f) {
            if (object->next_seq != 8) anim_start_blended_pal(object, 8, 0, 3);
            moby_set_controller_speed_limits((u8 *)object, 0.0064000003f, 0.040000003f,
                         0.0016755164f, 0.12566373f);
        }
        if (distance < 2.8f &&
            FastDiffRots(object->rot[2],
                          fast_arc_tan(target[0] - object->position[0],
                                        target[1] - object->position[1])) < 0.38397247f) {
            moby_set_state((u8 *)object, 8, -1);
            if (object->next_seq != 12) anim_start_blended_pal(object, 12, 4, 2);
            state->unk_4D0 = 0;
        } else if (distance > 2.8f) {
            if (!moby_turn_toward_nearby_enemy_pal(object))
                moby_turn_toward_target_and_step_pal(object, target, state->unk_4B4);
        } else
            moby_step_controller_pal(object, object->position, heading);
        angle = fast_arc_tan(target[0] - object->position[0],
                             target[1] - object->position[1]);
        angle = FastDiffRots(object->rot[2], angle);
        if (angle > 2.7925272f) actor_save_state_and_switch(object);
        break;
    case 8:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            state->unk_4CC = 8.0f;
            if (g_hero.damage_source_moby == object) {
                moby_set_state((u8 *)object, 9, -1);
                if (object->next_seq != 13) anim_start_blended_pal(object, 13, 0, 6);
            } else moby_set_state((u8 *)object, 7, -1);
        }
        animation_frame = moby_get_anim_value(object);
        if (object->seq == 12) {
            if (animation_frame >= 19.0f && animation_frame <= 25.0f) {
                coll_test_hit_at_bone(object, 0, 0.35f, (float)state->unk_34, 0x10001, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(object, 1, 0.15f, (float)state->unk_34, 0x10001, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(object, 2, 0.15f, (float)state->unk_34, 0x10001, 1.0f, 0, 1, 0);
            }
            if (object->seq == 12 && animation_frame >= 17.0f && animation_frame <= 25.0f) {
                gfx_add_draw_callback_first((void (*)(void *))widget_submit_effects, object);
                actor_record_position_history(object);
                state->unk_4CC = 25.0f;
            }
        }
        moby_step_controller_pal(object, object->position, heading);
        break;
    case 9:
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state((u8 *)object, 7, -1);
        break;
    }
    actor_update_hit_timer(object);
}
