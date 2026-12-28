#include "common.h"
#include "enums/level.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "units.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/save.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/audio.h"
/* An eight-state object update (Dobbo). A -G8 unit of its own: it reads $gp data and has a jump table.
 *
 * What the bytes show about the source:
 * - g_weapon_wheel_slot_six_l09[2] is an element of a small-data array, not a scalar: (mem (const (plus sym 8)))
 *   is not a simple memory operand, so its stores are two-word macros that never enter a delay slot.
 *   Retail fixes only the element's address, 0x1B25A8; the array's base is a choice, not a measurement.
 * - updateJoint() takes the 0.3f as a parameter: inlined, the constant goes straight into $f13 at each
 *   call, where a literal argument would be one pseudo kept in $f20 across the first call.
 * - yawToHero() forms the hero's base only after the distance test, as a related value of its +0x80.
 * - status is a u64 local: a cast in the shift itself is narrowed back to a 32-bit srl.
 */
#include "pvars/talking_npc.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "globals/scene_played_bits.h"

extern void snd_play_indexed_kr(int index);

typedef struct {
    char pad[0x60];
    int flags;
    u8 status;
} DobboInput;

extern u8 g_visited_joba MACRO_ADDR, g_cheats MACRO_ADDR;
extern ScenePlayedBits g_scene_played_bits NOT_SDA;
extern u8 g_game_flag_table[] NOT_SDA;
extern char g_saved_mission_flags[] NOT_SDA;
extern RequestQueue g_request_queue_l09 NOT_SDA;
extern int g_current_game_mode_l09 MACRO_ADDR, g_level_frame_count_l09 MACRO_ADDR;
extern int g_weapon_wheel_slot_six_l09[] MACRO_ADDR;
extern int g_talking_npc_greeted __attribute__((sda)), g_current_map_index __attribute__((sda));

/* Returns the yaw angle from the moby's position to the hero's point at hero state +0xE0. */
static inline float yawToHero(Moby *moby) {
    return fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0], g_hero.motion.body_center[1] - moby->position[1]);
}

/* Eases one of the moby's joint nodes, passing the arguments straight to joint_turn_update. */
static inline void updateJoint(char *moby, TalkingNpcVars *joint, int index, float speed, float rate) {
    joint_turn_update(moby, joint, index, speed, rate);
}

/* Per-frame update of the talking character (moby class 3678): it offers dialogue and rewards, then watches the hero with its head and eyes. */
void talking_npc_update_kr(Moby *obj) {
    float target[4], pos[4], delta[4];
    TalkingNpcVars *data = obj->pvars;
    HeroMotion *player;
    float speed, yaw, pitch, randomYaw;
    int active;
    u64 status;

    moby_reset_matching_effects(obj);
    switch (obj->state) {
    case 0:
        if (g_visited_joba) {
            obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            obj->collision = 0;
        }
        status = ((DobboInput *)&g_scene_played_bits)->status;
        if (status >> 7) {
            moby_set_state(obj, TALKING_NPC_WAITS_AGAIN, -1);
        } else if (g_game_flag_table[PROGRESS_THUG_LEADER_SEEN] || (g_scene_played_bits.flags_060 & 8)) {
            moby_set_state(obj, TALKING_NPC_WAITS, -1);
        } else {
            moby_set_state(obj, TALKING_NPC_WAITS_TO_MEET, -1);
        }
        if (obj->state == TALKING_NPC_WAITS) {
            if (!IsPointInCuboid(g_hero.motion.pos, data->cuboid_index) || !g_game_flag_table[PROGRESS_THUG_LEADER_SEEN]) {
                g_talking_npc_greeted = 1;
            }
        }
        moby_reset_vars_defaults(obj);
        break;
    case TALKING_NPC_WAITS_TO_MEET:
        if (IsPointInCuboid(g_hero.motion.pos, data->cuboid_index)) {
            if (req_push_queue(&g_request_queue_l09, 99)) {
                level_apply_index_for_key(obj);
                req_launch_queued(&g_request_queue_l09);
                moby_set_state(obj, TALKING_NPC_FIRST_SCENE, -1);
            }
        }
        break;
    case TALKING_NPC_FIRST_SCENE:
        g_weapon_wheel_slot_six_l09[2] = 1;
        if (g_current_game_mode_l09 == GAME_MODE_CUTSCENE) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_six_l09[2] = 0;
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            moby_set_state(obj, TALKING_NPC_WAITS, -1);
            g_game_flag_table[PROGRESS_THUG_LEADER_SEEN] = 1;
            g_game_flag_table[PROGRESS_BACK_FROM_DOBBO_ORBIT] = 1;
            level_leave_for(LEVEL_DOBBO_ORBIT, 1);
        }
        break;
    case TALKING_NPC_WAITS:
        if (IsPointInCuboid(g_hero.motion.pos, data->cuboid_index)) {
            if (g_game_flag_table[PROGRESS_THUG_LEADER_DEFEATED]) {
                if (req_push_queue(&g_request_queue_l09, 103)) {
                    req_push_queue(&g_request_queue_l09, 11);
                    level_apply_index_for_key(obj);
                    req_launch_queued(&g_request_queue_l09);
                    game_set_slowdown_factor();
                    g_talking_npc_greeted = 1;
                    moby_set_state(obj, TALKING_NPC_LAST_SCENE, -1);
                }
            } else if (g_level_frame_count_l09 < 10 && g_game_flag_table[PROGRESS_THUG_LEADER_SEEN] && !g_talking_npc_greeted) {
                if (req_push_queue(&g_request_queue_l09, 102)) {
                    req_launch_queued(&g_request_queue_l09);
                    game_set_slowdown_factor();
                    g_talking_npc_greeted = 1;
                    moby_set_state(obj, TALKING_NPC_TALKS_AFTER_LOSS, -1);
                }
            }
        }
        break;
    case TALKING_NPC_TALKS_AFTER_LOSS:
        g_weapon_wheel_slot_six_l09[2] = 1;
        if (g_current_game_mode_l09 == GAME_MODE_CUTSCENE) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
            g_weapon_wheel_slot_six_l09[2] = 0;
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            MemcardSave(0, -1);
            moby_set_state(obj, TALKING_NPC_WAITS, -1);
        }
        break;
    case TALKING_NPC_LAST_SCENE:
        g_weapon_wheel_slot_six_l09[2] = 1;
        if (g_current_game_mode_l09 == GAME_MODE_CUTSCENE) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_six_l09[2] = 0;
            level_set_visited(11);
            snd_play_indexed_kr(11);
            if (obj->mission != MISSION_NONE && !(*(u8 *)(g_saved_mission_flags + (obj->mission + (g_current_map_index << 4))) & 0x80)) {
                mission_set_done(obj->mission);
            }
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
            MemcardSave(0, -1);
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            DeleteMoby(obj);
            return;
        }
        break;
    case TALKING_NPC_WAITS_AGAIN:
        if (IsPointInCuboid(g_hero.motion.pos, data->cuboid_index) && g_level_frame_count_l09 < 10 && g_game_flag_table[PROGRESS_THUG_LEADER_SEEN]
            && !g_talking_npc_greeted) {
            if (req_push_queue(&g_request_queue_l09, 102)) {
                req_launch_queued(&g_request_queue_l09);
                game_set_slowdown_factor();
                g_talking_npc_greeted = 1;
                moby_set_state(obj, TALKING_NPC_TALKS_AGAIN, -1);
            }
        }
        break;
    case TALKING_NPC_TALKS_AGAIN:
        g_weapon_wheel_slot_six_l09[2] = 1;
        if (g_current_game_mode_l09 == GAME_MODE_CUTSCENE) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            g_weapon_wheel_slot_six_l09[2] = 0;
            moby_set_state(obj, TALKING_NPC_IS_GONE, -1);
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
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
            && FastDiffRots(obj->rot[2], yawToHero(obj)) < DEG(90)) {
            if (FastVecLength(player->displacement) > 0.01f) {
                data->timer_110 = 120;
            } else {
                FastDecTimer(&data->timer_110);
            }
        } else if (data->timer_110) {
            data->timer_110 = 0;
            qcopy(data->look_target, g_hero.motion.body_center);
        }
        if (FastDecTimer(&data->timer_112)) {
            data->timer_112 = FloatToInt(math_random_float_range(180.0f, 300.0f));
            randomYaw = FastAddRotations(obj->rot[2], math_random_float_range(-90.0f, 90.0f) * DEG(1));
            pitch = math_random_float_range(0.0f, 30.0f) * DEG(1);
            vec_build_spherical_offset(data->look_target, 6.0f, randomYaw, pitch);
            FastVecAdd(data->look_target, data->look_target, obj->position);
        }
        if (data->timer_110) {
            qcopy(target, g_hero.motion.body_center);
            speed = 0.04f;
        } else {
            qcopy(target, data->look_target);
        }
    }
    if (active) {
        qcopy(pos, obj->position);
        pos[2] += 2.0f;
        FastVecSub(delta, target, pos);
        yaw = fast_subtract_rotations(fast_arc_tan(delta[0], delta[1]), obj->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta), delta[2]);
        if (yaw > DEG(90)) {
            yaw = DEG(90);
        } else if (yaw < -DEG(90)) {
            yaw = -DEG(90);
        }
        if (pitch > DEG(30)) {
            pitch = DEG(30);
        } else if (pitch < -DEG(30)) {
            pitch = -DEG(30);
        }
        data->head_turn.goal[1] = pitch;
        data->head_turn.goal[2] = yaw * 0.6f;
        data->neck_turn.goal[2] = yaw * 0.4f;
    }
    if (g_cheats) {
        data->head_turn.scale = 2.75f;
    }
    updateJoint(obj, data, 0, speed, 0.3f);
    updateJoint(obj, &data->neck_turn, 1, speed, 0.3f);
}
