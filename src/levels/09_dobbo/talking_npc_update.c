#include "names.h"
/* An eight-state object update (Dobbo). A -G8 unit of its own: it reads $gp data and has a jump table.
 *
 * What the bytes show about the source:
 * - D_L09_001B25A0[2] is an element of a small-data array, not a scalar: (mem (const (plus sym 8)))
 *   is not a simple memory operand, so its stores are two-word macros that never enter a delay slot.
 *   Retail fixes only the element's address, 0x1B25A8; the array's base is a choice, not a measurement.
 * - updateJoint() takes the 0.3f as a parameter: inlined, the constant goes straight into $f13 at each
 *   call, where a literal argument would be one pseudo kept in $f20 across the first call.
 * - yawToHero() forms the hero's base only after the distance test, as a related value of its +0x80.
 * - status is a u64 local: a cast in the shift itself is narrowed back to a 32-bit srl.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TalkingNpcVars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ f32 pitch;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad_74[0x74];
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ u8 pad_EC[0x14];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ s16 timer_110;
    /* 0x112 */ s16 timer_112;
    /* 0x114 */ s16 timer_114;
    /* 0x116 */ u8 pad_116[0x2];
    /* 0x118 */ s32 cuboid_index;
} TalkingNpcVars;

typedef struct {
    char pad[0x60];
    int flags;
    u8 status;
} DobboInput;

typedef struct {
    char pad[0x1D];
    u8 unlocked;
    char pad1[0xF];
    u8 started;
    u8 completed;
} DobboProgress;

extern u8 g_npc_talk_flag MACRO_ADDR, g_unlocked_item_flags MACRO_ADDR;
extern DobboInput g_request_flag_table NOT_SDA;
extern DobboProgress g_game_flag_table NOT_SDA;
extern char g_moby_group_flags[] NOT_SDA;
extern char g_request_l09_queue[] NOT_SDA;
extern int g_game_l09_mode MACRO_ADDR, g_frame_l09_counter MACRO_ADDR;
extern int g_dobbo_setting_flags[] MACRO_ADDR;
extern int g_talking_npc_greeted __attribute__((sda)), g_current_map_index __attribute__((sda));

extern void moby_reset_matching_effects(char *);
extern void moby_set_state(char *, int, int);
extern int IsPointInCuboid(void *, int);
extern void moby_reset_vars_defaults(char *);
extern int req_push_queue(void *, int);
extern void level_apply_index_for_key(char *);
extern s32 req_launch_queued(void *);
extern int game_is_either_mode_two(void);
extern void data_set_small_value_and_refresh(int, int), game_set_slowdown_factor(void), level_capture_checkpoint_state(void *, void *);
extern void moby_mark_flag_and_append_to_list(int), snd_play_indexed(int), moby_mark_table_entry_flagged(int);
extern int MemcardSave(int, int);
extern void DeleteMoby(char *);
extern int FastDecTimer(void *), FloatToInt(float);
extern float math_random_float_range(float, float), vec_distance_xy(void *, void *), fast_arc_tan(float, float);
extern float FastDiffRots(float, float), FastVecLength(void *), FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float), vec_length_xy(void *);
extern void anim_start_blended(char *, int, int, int), vec_build_spherical_offset(void *, float, float, float);
extern void FastVecAdd(void *, void *, void *), FastVecSub(void *, void *, void *);
extern void moby_update_eased_node(char *, void *, int, float, float);


/* Returns the yaw angle from the moby's position to the hero's point at hero state +0xE0. */
static inline float yawToHero(Moby *moby) {
    Hero *hero = &g_hero;
    return fast_arc_tan(hero->motion.body_center[0] - moby->position[0], hero->motion.body_center[1] - moby->position[1]);
}

/* Eases one of the moby's joint nodes, passing the arguments straight to moby_update_eased_node. */
static inline void updateJoint(char *moby, TalkingNpcVars *joint, int index, float speed, float rate) {
    moby_update_eased_node(moby, joint, index, speed, rate);
}

/* Per-frame update of the talking character (moby class 3678): it offers dialogue and rewards, then watches the hero with its head and eyes. */
void talking_npc_update(Moby *obj) {
    float target[4], pos[4], delta[4];
    TalkingNpcVars *data = obj->pvars;
    char *player;
    float speed, yaw, pitch, randomYaw;
    int active;
    u64 status;

    moby_reset_matching_effects(obj);
    switch (obj->state) {
    case 0:
        if (g_npc_talk_flag) {
            obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            obj->collision = 0;
        }
        status = g_request_flag_table.status;
        if (status >> 7) {
            moby_set_state(obj, 6, -1);
        } else if (g_game_flag_table.unlocked || (g_request_flag_table.flags & 8)) {
            moby_set_state(obj, 3, -1);
        } else {
            moby_set_state(obj, 1, -1);
        }
        if (obj->state == 3) {
            if (!IsPointInCuboid(&g_hero.motion, data->cuboid_index) || !g_game_flag_table.unlocked) {
                g_talking_npc_greeted = 1;
            }
        }
        moby_reset_vars_defaults(obj);
        break;
    case 1:
        if (IsPointInCuboid(&g_hero.motion, data->cuboid_index)) {
            if (req_push_queue(g_request_l09_queue, 99)) {
                level_apply_index_for_key(obj);
                req_launch_queued(g_request_l09_queue);
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        g_dobbo_setting_flags[2] = 1;
        if (g_game_l09_mode == 2) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_dobbo_setting_flags[2] = 0;
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            moby_set_state(obj, 3, -1);
            g_game_flag_table.unlocked = 1;
            g_game_flag_table.started = 1;
            data_set_small_value_and_refresh(22, 1);
        }
        break;
    case 3:
        if (IsPointInCuboid(&g_hero.motion, data->cuboid_index)) {
            if (g_game_flag_table.completed) {
                if (req_push_queue(g_request_l09_queue, 103)) {
                    req_push_queue(g_request_l09_queue, 11);
                    level_apply_index_for_key(obj);
                    req_launch_queued(g_request_l09_queue);
                    game_set_slowdown_factor();
                    g_talking_npc_greeted = 1;
                    moby_set_state(obj, 5, -1);
                }
            } else if (g_frame_l09_counter < 10 && g_game_flag_table.unlocked && !g_talking_npc_greeted) {
                if (req_push_queue(g_request_l09_queue, 102)) {
                    req_launch_queued(g_request_l09_queue);
                    game_set_slowdown_factor();
                    g_talking_npc_greeted = 1;
                    moby_set_state(obj, 4, -1);
                }
            }
        }
        break;
    case 4:
        g_dobbo_setting_flags[2] = 1;
        if (g_game_l09_mode == 2) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            level_capture_checkpoint_state(&g_hero.motion, g_hero.motion.rot);
            g_dobbo_setting_flags[2] = 0;
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            MemcardSave(0, -1);
            moby_set_state(obj, 3, -1);
        }
        break;
    case 5:
        g_dobbo_setting_flags[2] = 1;
        if (g_game_l09_mode == 2) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_dobbo_setting_flags[2] = 0;
            moby_mark_flag_and_append_to_list(11);
            snd_play_indexed(11);
            if (obj->mission != MISSION_NONE && !(*(u8 *)(g_moby_group_flags + (obj->mission + (g_current_map_index << 4))) & 0x80)) {
                moby_mark_table_entry_flagged(obj->mission);
            }
            level_capture_checkpoint_state(&g_hero.motion, g_hero.motion.rot);
            MemcardSave(0, -1);
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            DeleteMoby(obj);
            return;
        }
        break;
    case 6:
        if (IsPointInCuboid(&g_hero.motion, data->cuboid_index) && g_frame_l09_counter < 10 && g_game_flag_table.unlocked
            && !g_talking_npc_greeted) {
            if (req_push_queue(g_request_l09_queue, 102)) {
                req_launch_queued(g_request_l09_queue);
                game_set_slowdown_factor();
                g_talking_npc_greeted = 1;
                moby_set_state(obj, 7, -1);
            }
        }
        break;
    case 7:
        g_dobbo_setting_flags[2] = 1;
        if (g_game_l09_mode == 2) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            g_dobbo_setting_flags[2] = 0;
            moby_set_state(obj, 8, -1);
            level_capture_checkpoint_state(&g_hero.motion, g_hero.motion.rot);
            MemcardSave(0, -1);
            DeleteMoby(obj);
            return;
        }
        break;
    }

    if (obj->state) {
        if (obj->next_seq == 1 && FastDecTimer(&data->timer_114)) {
            data->timer_114 = FloatToInt(math_random_float_range(1200.0f, 2400.0f));
            if (obj->next_seq != 2) {
                anim_start_blended(obj, 2, 0, 10);
            }
        } else if ((obj->anim_flags & MOBY_ANIM_ENDED) && obj->next_seq != 1) {
            anim_start_blended(obj, 1, 0, 10);
        }
    }

    speed = 0.02f;
    active = 0;
    if (obj->next_seq == 1) {
        player = &g_hero.motion;
        active = 1;
        if (vec_distance_xy(obj->position, player) < 8.0f
            && FastDiffRots(obj->rot[2], yawToHero(obj)) < 1.57079649f) {
            if (FastVecLength(player + 0x90) > 0.01f) {
                data->timer_110 = 120;
            } else {
                FastDecTimer(&data->timer_110);
            }
        } else if (data->timer_110) {
            data->timer_110 = 0;
            qcopy(data->unk_100, g_hero.motion.body_center);
        }
        if (FastDecTimer(&data->timer_112)) {
            data->timer_112 = FloatToInt(math_random_float_range(180.0f, 300.0f));
            randomYaw = FastAddRotations(obj->rot[2], math_random_float_range(-90.0f, 90.0f) * 0.017453294f);
            pitch = math_random_float_range(0.0f, 30.0f) * 0.017453294f;
            vec_build_spherical_offset(data->unk_100, 6.0f, randomYaw, pitch);
            FastVecAdd(data->unk_100, data->unk_100, obj->position);
        }
        if (data->timer_110) {
            qcopy(target, g_hero.motion.body_center);
            speed = 0.04f;
        } else {
            qcopy(target, data->unk_100);
        }
    }
    if (active) {
        qcopy(pos, obj->position);
        pos[2] += 2.0f;
        FastVecSub(delta, target, pos);
        yaw = fast_subtract_rotations(fast_arc_tan(delta[0], delta[1]), obj->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta), delta[2]);
        if (yaw > 1.57079649f) {
            yaw = 1.57079649f;
        } else if (yaw < -1.57079649f) {
            yaw = -1.57079649f;
        }
        if (pitch > 0.52359885f) {
            pitch = 0.52359885f;
        } else if (pitch < -0.52359885f) {
            pitch = -0.52359885f;
        }
        data->pitch = pitch;
        data->unk_68 = yaw * 0.6f;
        data->unk_E8 = yaw * 0.4f;
    }
    if (g_unlocked_item_flags) {
        data->unk_70 = 2.75f;
    }
    updateJoint(obj, data, 0, speed, 0.3f);
    updateJoint(obj, (char *)data + 0x80, 1, speed, 0.3f);
}
