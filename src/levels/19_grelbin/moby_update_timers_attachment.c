#include "common.h"
#include "enums/text_id.h"
#include "kill_counts.h"
#include "missions.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "units.h"
#include "enums/game_mode.h"
#include "pvars/homing_collectible.h"
#include "pvars/warp_trigger.h"
#include "pvars/yeti.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/hero.h"
#include "game/text.h"
#include "globals/player_stats.h"
#include "enums/skill_point.h"

extern float g_attachment_timer_param __attribute__((sda));

/* Ticks two timers in the object's data, counts up its age, and refreshes its attached effect. */
void moby_update_timers_attachment(char *moby)
{
    Moby *moby_ptr = moby;
    YetiVars *vars_addr = moby_ptr->pvars;

    fast_dec_word_timer(&vars_addr->hit_delay);
    fast_dec_word_timer((int)vars_addr + 0x234);
    if (moby_ptr->state_time < 0xFFFF) {
        moby_ptr->state_time += 1;
    }
    joint_turn_set_cheat_scale(moby_ptr, (int)vars_addr + 0x2A0, 1, 1, g_attachment_timer_param);
}

extern int g_current_game_mode_l19 __attribute__((sda));
extern u8 g_visited_yeedil[] __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l19[4] __attribute__((sda));
extern Cuboid *g_cuboids_l19[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern u8 g_saved_mission_flags[];
extern RequestQueue g_request_queue_l19;

/* Per-frame update for a warp trigger (class 4711). When triggered it fades the screen and moves the hero to a linked spot. */
void warp_trigger_update(Moby *moby)
{
    WarpTriggerVars *vars = moby->pvars;
    u8 id;

    moby_reset_matching_effects(moby);
    switch (moby->state) {
    case 0:
        moby->collision = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        if (g_visited_yeedil[0] != 0) {
            DeleteMoby(moby);
        } else {
            moby_set_state(moby, 1, -1);
            moby_reset_vars_defaults(moby);
        }
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) != 0) {
            if (req_push_queue(&g_request_queue_l19, 0x96) != 0) {
                req_push_queue(&g_request_queue_l19, 0x14);
                req_push_queue(&g_request_queue_l19, 0x97);
                level_apply_index_for_key(moby);
                req_launch_queued(&g_request_queue_l19);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        g_weapon_wheel_slot_seven_l19[1] = 1;
        if (g_current_game_mode_l19 == GAME_MODE_CUTSCENE) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (game_is_either_mode_two() == 0) {
            g_weapon_wheel_slot_seven_l19[1] = 0;
            moby_mark_flag_and_append_to_list(0x14);
            snd_play_indexed(0x14);
            hero_reset_position_and_direction(g_cuboids_l19[0][vars->cuboid_index].position,
                        g_cuboids_l19[0][vars->cuboid_index].rotation, 0, 1);
            moby->flags &= ~MOBY_HIDDEN;
            moby->in_view = 1;
            if (moby->mission != MISSION_NONE) {
                id = moby->mission;
                if (MISSION_IS_DONE_ON(g_current_map_index[0], id) == 0)
                    mission_set_done(id);
                level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
                MemcardSave(0, -1);
            } else {
                MemcardSave(0, -1);
            }
            DeleteMoby(moby);
        }
        break;
    }
}

extern float g_warp_trigger_radius __attribute__((sda)), g_warp_trigger_speed_in __attribute__((sda));
extern float g_warp_trigger_speed_out __attribute__((sda)), g_warp_trigger_blend_rate __attribute__((sda));
extern float g_warp_trigger_height_range __attribute__((sda)), g_warp_trigger_reset_value __attribute__((sda));
extern float g_warp_trigger_lift_rate __attribute__((sda));
extern u8 g_moby_kill_counts[];
extern PlayerStats g_player_stats MACRO_ADDR;
extern u8 g_skill_points[] MACRO_ADDR;
extern int g_scene_trigger_flag_l19[] MACRO_ADDR;
extern void EmitGrelbinGlowSprites(void *);

/* A pickup that floats until the hero is close, then flies to the hero, shrinks, and adds a bolt when it arrives. */
void UpdateHomingCollectible(Moby *object)
{
    float direction[4] __attribute__((aligned(16)));
    HomingCollectibleVars *vars = object->pvars;
    float distance, movement, threshold;
    switch (object->state) {
    case 0:
        object->alpha = 0x80;
        object->glow_color = 0xFFAAAAAA;
        object->flags |= 0x800;
        object->state = 1;
        if (object->next_seq) anim_start_blended(object, 0, 0, 0);
        break;
    case 1:
        if (vec_distance_xy(object->position, g_hero.motion.pos) < g_warp_trigger_radius &&
            math_fabs(object->position[2] - g_hero.motion.pos[2]) < g_warp_trigger_height_range) {
            vars->anim_speed = g_warp_trigger_reset_value;
            if (object->next_seq != 1) anim_start_blended(object, 1, 0, 20);
            object->anim_speed = vars->anim_speed + vars->anim_speed;
            object->state = 2;
        }
        if (object->in_view) EmitGrelbinGlowSprites(object);
        break;
    case 2:
        if (object->next_seq != 1) anim_start_blended(object, 1, 0, 20);
        vars->anim_speed += (1.0f - vars->anim_speed) * g_warp_trigger_blend_rate;
        object->anim_speed = vars->anim_speed + vars->anim_speed;
        FastVecSub(direction, g_hero.motion.pos, object->position);
        direction[2] += 0.6f;
        distance = vec_length_xy(direction);
        threshold = 0.12f;
        if (g_hero.state.current != HERO_STATE_RIDE)
            movement = g_warp_trigger_speed_in * (vars->anim_speed * PER_SEC(1));
        else {
            movement = g_warp_trigger_speed_out * (vars->anim_speed * PER_SEC(1));
            threshold = 0.8f;
        }
        clamp_vector_length(direction, direction, movement);
        FastVecAdd(object->position, object->position, direction);
        if (object->scale > 0.1f || distance < threshold || distance < movement)
            object->scale -= g_warp_trigger_lift_rate * object->pclass->scale;
        if ((distance < movement &&
             object->scale < object->pclass->scale * 0.01f) ||
            g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_QUICKSAND ||
            g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL) {
            if (vars->linked) {
                Moby *linked = vars->linked;
                int flag_index = (unsigned short)linked->uid;
                if (flag_index & 1) {
                    unsigned char *flag_byte = &KILL_COUNT_BYTE_ON(g_current_map_index[0], flag_index);
                    if (((*flag_byte >> 4) & 7) != 7) {
                        *flag_byte += 0x10;
                    }
                } else {
                    unsigned char *flag_byte = &KILL_COUNT_BYTE_ON(g_current_map_index[0], flag_index);
                    if ((*flag_byte & 7) != 7) {
                        *flag_byte += 1;
                    }
                }
                DeleteMoby(vars->linked);
            }
            g_player_stats.moonstones++;
            snd_play_from_class_bank(3, 0, object, 0x11C7);
            DeleteMoby(object);
            if (!text_sum_subtitle_lengths() && !g_skill_points[SKILL_POINT_BE_A_MOON_CHILD]) {
                g_skill_points[SKILL_POINT_BE_A_MOON_CHILD] = 1;
                snd_play_from_global_bank(1, 0, 0);
                msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT, -1);
                g_scene_trigger_flag_l19[0] = 1;
            }
            DeleteMoby(object);
        } else EmitGrelbinGlowSprites(object);
        break;
    }
}
