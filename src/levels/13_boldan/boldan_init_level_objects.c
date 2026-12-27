#include "common.h"
#include "enums/progress_flag.h"
#include "structs/cuboid.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "structs/hero.h"
#include "pvars/boldan_linked_door.h"
#include "pvars/boldan_progress_flags_from_triggers.h"
#include "pvars/cam_value_from_trigger_boxes.h"
#include "pvars/lift_arm.h"
#include "pvars/lift_arm_tilt_up.h"
#include "pvars/rising_platform3826.h"
#include "pvars/rising_platform_sound.h"
#include "pvars/toggle_switch_trigger_boxes.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/animation.h"

extern f32 g_death_height_l13 __attribute__((sda));
extern u32 g_moby_pool_start_l13[] __attribute__((sda));
extern u8 g_str_rising_platform_sound[];
extern s32 g_current_map_index __attribute__((sda));

extern MobList g_scene_playback_state;
extern int g_current_map_index __attribute__((sda));

/* Walks the level's list of mobs like level_update_moby_list_effects; when the game state is 0xD and the
   list's word at +0x30 is 0 or 1 it sets the 0x7C halfword of two of the list's objects. */
/* Sets up the level's objects each load: shows some, runs setup on others, and prepares two special ones. */
void boldan_init_level_objects(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state.count; i++) {
        Moby *mob = g_scene_playback_state.mobs[i];

        if (mob != 0 && mob->oclass == MOBY_CLASS_SCENE_ACTOR)
            mob->flags |= 0x800;
        if (mob->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && (unsigned int)mob->pvars != 0)
            moby_pulse_glow(mob, (unsigned char *)(unsigned int)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index == LEVEL_BOLDAN) {
        switch (g_scene_playback_state.mode) {
        case 0:
            (*(Moby **)((char *)&g_scene_playback_state + 0x1A0))->parts_left = 7;
            (*(Moby **)((char *)&g_scene_playback_state + 0x1A4))->parts_left = 7;
            break;
        case 1:
            (*(Moby **)((char *)&g_scene_playback_state + 0x19C))->parts_left = 7;
            (*(Moby **)((char *)&g_scene_playback_state + 0x1A0))->parts_left = 7;
            break;
        }
    }
}

/* menu_build_level_rows_l13 is in ../shared/menu_build_level_rows_l13.c; v2.00/PAL also use it in Notak. */

/* Toggles between two states each time the player enters a trigger box, calling a switch action each time. */
void toggle_switch_trigger_boxes_update(Moby *moby) {
    ToggleSwitchTriggerBoxesVars *vars = moby->pvars;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (IsPointInCuboid((char *)g_hero.motion.pos, vars->first_cuboid) != 0) {
            script_queue_keyed_request(vars->first_group, vars->first_state);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (IsPointInCuboid((char *)g_hero.motion.pos, vars->second_cuboid) != 0) {
            script_queue_keyed_request(vars->second_group, vars->second_state);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], PER_SEC(DEG(60)));
}

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_alt(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], PER_SEC(DEG(60)));
}

/* Spins the object around its vertical axis each frame, a little faster. */
void moby_spin_yaw_fast(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], DEG_PER_SEC(100));
}

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_slow(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], PER_SEC(DEG(60)));
}

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_small(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], PER_SEC(DEG(60)));
}

/* The level's lift platform: it picks its next state from the neighbour it hangs on,
   then drives the platform through it. math_approach_target_with_direction_mode takes two pointers, four floats
   (radians) and an integer, in that order. */
extern f32 math_approach_target_with_direction_mode(void *, f32, void *, f32, f32, f32, s32);

/* Lift arm that tilts down when the player is near or presses the control, then slides back after a short wait. */
void lift_arm_tilt_down_update(Moby *moby) {
    LiftArmVars *vars = moby->pvars;
    f32 step[4];

    if (vars->unk_00 != 0) {
        if (vec_distance_xy(moby->position, (char *)g_hero.motion.pos) < 8.0f) {
            if (moby->state == 0) {
                moby->state = 1;
            }
        }
    } else if (vars->unk_08 != 0) {
        if (fast_vec_dist(moby->position, (char *)g_hero.motion.pos) < 8.0f) {
            if (moby->state == 0) {
                if (g_hero.magnet_mode == 1) {
                    moby->state = 2;
                }
            }
        }
    } else {
        if (moby->state == 0) {
            moby->collision = 0;
            moby->state = 3;
        }
    }

    if (moby->state == 1) {
        math_approach_target_with_direction_mode(&moby->rot[2], -DEG(45), &vars->turn_velocity, DEG_PER_SEC(6), DEG_PER_SEC(6), PER_SEC(DEG(120)), 0);
    }
    if (moby->state == 2) {
        math_approach_target_with_direction_mode(&moby->rot[2], -DEG(90), &vars->turn_velocity, DEG_PER_SEC(6), DEG_PER_SEC(6), PER_SEC(DEG(120)), 0);
    }
    if (moby->state == 4) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(step, moby->rot_rows[1], -PER_SEC(10));
        FastVecAdd(moby->position, moby->position, step);
        if (moby->state_time >= 11) {
            moby->state_time = 0;
            moby->state = 5;
        }
    }
    if (moby->state == 5) {
        u32 ticks = moby->state_time + 1;

        moby->state_time = ticks;
        if ((u16)ticks >= 31) {
            moby->state_time = 0;
            moby->state = 6;
        }
    }
    if (moby->state == 6) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(step, moby->rot_rows[1], PER_SEC(10));
        FastVecAdd(moby->position, moby->position, step);
        if (moby->state_time >= 11) {
            moby->state = 0;
        }
    }
}

/* Lift arm that tilts up when the player is near or presses the control, then slides back after a short wait. */
void lift_arm_tilt_up_update(Moby *moby) {
    LiftArmTiltUpVars *vars = moby->pvars;
    f32 step[4];

    if (vars->unk_00 != 0) {
        if (vec_distance_xy(moby->position, (char *)g_hero.motion.pos) < 8.0f) {
            if (moby->state == 0) {
                moby->state = 1;
            }
        }
    } else if (vars->unk_08 != 0) {
        if (fast_vec_dist(moby->position, (char *)g_hero.motion.pos) < 8.0f) {
            if (moby->state == 0) {
                if (g_hero.magnet_mode == 1) {
                    moby->state = 2;
                }
            }
        }
    } else {
        if (moby->state == 0) {
            moby->collision = 0;
            moby->state = 3;
        }
    }

    if (moby->state == 1) {
        math_approach_target_with_direction_mode(&moby->rot[2], DEG_PER_SEC(8100), &vars->turn_velocity, DEG_PER_SEC(6), DEG_PER_SEC(6), PER_SEC(DEG(120)), 0);
    }
    if (moby->state == 2) {
        math_approach_target_with_direction_mode(&moby->rot[2], DEG(90), &vars->turn_velocity, DEG_PER_SEC(6), DEG_PER_SEC(6), PER_SEC(DEG(120)), 0);
    }
    if (moby->state == 4) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(step, moby->rot_rows[1], PER_SEC(10));
        FastVecAdd(moby->position, moby->position, step);
        if (moby->state_time >= 11) {
            moby->state_time = 0;
            moby->state = 5;
        }
    }
    if (moby->state == 5) {
        u32 ticks = moby->state_time + 1;

        moby->state_time = ticks;
        if ((u16)ticks >= 31) {
            moby->state_time = 0;
            moby->state = 6;
        }
    }
    if (moby->state == 6) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(step, moby->rot_rows[1], -PER_SEC(10));
        FastVecAdd(moby->position, moby->position, step);
        if (moby->state_time >= 11) {
            moby->state = 0;
        }
    }
}

/* Sets a camera distance value depending on which of two trigger boxes the player is in. */
void cam_set_value_from_trigger_boxes(Moby *moby) {
    CamValueFromTriggerBoxesVars *vars = moby->pvars;
    u8 *base = (char *)g_hero.motion.pos;
    if (IsPointInCuboid(base, vars->low_cuboid) != 0) g_death_height_l13 = 30.0f;
    if (IsPointInCuboid(base, vars->high_cuboid) != 0) g_death_height_l13 = 95.0f;
}

/* The object's five states, state 0 to 4. */
extern u8 g_str_linked_door_msg_a[];
extern u8 g_str_linked_door_msg_b[];
extern u16 *g_moby_group_lists_l13[];
extern s32 g_moby_group_count_l13 __attribute__((sda));
extern void STUB_printf(void *);

/* Controls a door-like object: moves between its open and closed states and switches other objects on or off as it goes. */
void linked_door_update_l13(Moby *moby) {
    BoldanLinkedDoorVars *vars = moby->pvars;
    u16 *listEntry;
    Moby *target;
    u8 *soundSlot;
    s32 soundIndex;
    s32 soundId;
    u32 stateIndex;

    stateIndex = moby->state;
    switch (stateIndex) {
    case 0:
        vars->sound_index = -1;
        if (g_moby_group_lists_l13[vars->door_list] == 0) {
            STUB_printf(g_str_linked_door_msg_a);
            DeleteMoby(moby);
            return;
        }
        if (vars->linked_moby == -1) {
            STUB_printf(g_str_linked_door_msg_b);
            DeleteMoby(moby);
            return;
        }
        vars->second_is_open = 0;
        vars->first_is_open = 0;
        vars->timer_24 = vars->first_delay;
        vars->timer_28 = vars->second_delay;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (IsPointInCuboid((char *)g_hero.motion.pos, vars->cuboid_index) != 0)
            moby_set_state(moby, 3, -1);
        soundIndex = vars->sound_index;
        if (soundIndex != -1) {
            soundSlot = VOICE_ROW(soundIndex);
            if ((u8 *)((VoicePoolRow *)soundSlot)->voice.moby == moby && ((VoicePoolRow *)soundSlot)->voice.state != VOICE_FREE)
                snd_stop_voice(soundIndex);
        }
        vars->sound_index = -1;
        break;
    case 3:
        moby_enters_state(moby);
        soundId = vars->sound_index;
        if (soundId == -1 || *(u8 **)((soundSlot = VOICE_ROW(soundId)) + 0x88) != moby || ((VoicePoolRow *)soundSlot)->voice.state == VOICE_FREE)
            vars->sound_index = snd_start_in_slot(0x13, 4, moby);
        if (fast_dec_word_timer(&vars->timer_24) != 0 && vars->first_is_open == 0) {
            for (listEntry = g_moby_group_lists_l13[vars->door_list];
                 (vars->door_list & 0xFF) != 0xFF && vars->door_list <= g_moby_group_count_l13 && listEntry != 0 &&
                 ((listEntry != 0 && (s16)listEntry[-1] >= 0) || listEntry == g_moby_group_lists_l13[vars->door_list]);
                 listEntry++) {
                target = (u8 *)g_moby_pool_start_l13[0] + ((*listEntry & 0x7FFF) << 8);
                if (target == 0)
                    break;
                if (target->oclass == MOBY_CLASS_LIGHTNING_BEAM_MACHINE)
                    *(s32 *)(target->pvars + 0x628) = 1;
            }
            vars->first_is_open = 1;
        }
        if (fast_dec_word_timer(&vars->timer_28) != 0 && vars->second_is_open == 0) {
            *(s32 *)(*(u8 **)((u8 *)g_moby_pool_start_l13[0] + (vars->linked_moby << 8) + 0x68) + 0x3C) = 1;
            vars->second_is_open = 1;
        }
        if (vars->second_is_open != 0 && vars->first_is_open != 0) {
            vars->timer_28 = vars->second_time;
            vars->timer_24 = vars->first_time;
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (fast_dec_word_timer(&vars->timer_24) != 0 && vars->first_is_open != 0) {
            for (listEntry = g_moby_group_lists_l13[vars->door_list];
                 (vars->door_list & 0xFF) != 0xFF && vars->door_list <= g_moby_group_count_l13 && listEntry != 0 &&
                 ((listEntry != 0 && (s16)listEntry[-1] >= 0) || listEntry == g_moby_group_lists_l13[vars->door_list]);
                 listEntry++) {
                target = (u8 *)g_moby_pool_start_l13[0] + ((*listEntry & 0x7FFF) << 8);
                if (target == 0)
                    break;
                if (target->oclass == MOBY_CLASS_LIGHTNING_BEAM_MACHINE)
                    *(s32 *)(target->pvars + 0x628) = 0;
            }
            vars->first_is_open = 0;
        }
        if (fast_dec_word_timer(&vars->timer_28) != 0 && vars->second_is_open != 0) {
            *(s32 *)(*(u8 **)((u8 *)g_moby_pool_start_l13[0] + (vars->linked_moby << 8) + 0x68) + 0x3C) = 0;
            vars->second_is_open = 0;
        }
        if (vars->second_is_open == 0 && vars->first_is_open == 0) {
            vars->timer_24 = vars->first_delay;
            vars->timer_28 = vars->second_delay;
            moby_set_state(moby, 1, -1);
        }
    case 2:
            break;
    }
    return;
}

extern u8 g_game_flag_table[];

/* Marks five progress flags when the player enters four trigger boxes or another object reaches a certain state. */
void boldan_set_progress_flags_from_triggers(Moby *moby) {
    BoldanProgressFlagsFromTriggersVars *vars = moby->pvars;
    if (IsPointInCuboid((char *)g_hero.motion.pos, vars->cuboid_index_08) != 0) {
        if (g_game_flag_table[PROGRESS_MAIN_ENTRANCE_SEEN] == 0) {
            g_game_flag_table[PROGRESS_MAIN_ENTRANCE_SEEN] = 1;
        }
    }
    if (IsPointInCuboid((char *)g_hero.motion.pos, vars->cuboid_index_0C) != 0) {
        if (g_game_flag_table[PROGRESS_BOLDAN_AREA_SEEN] == 0) {
            g_game_flag_table[PROGRESS_BOLDAN_AREA_SEEN] = 1;
        }
    }
    if (IsPointInCuboid((char *)g_hero.motion.pos, vars->cuboid_index_00) != 0) {
        if (g_game_flag_table[PROGRESS_SILVER_CITY_EXPLORED] == 0) {
            g_game_flag_table[PROGRESS_SILVER_CITY_EXPLORED] = 1;
        }
    }
    if (IsPointInCuboid((char *)g_hero.motion.pos, vars->cuboid_index_04) != 0) {
        if (g_game_flag_table[PROGRESS_POWER_LINES_RIDDEN] == 0) {
            g_game_flag_table[PROGRESS_POWER_LINES_RIDDEN] = 1;
        }
    }
    if (*((u8 *)g_moby_pool_start_l13[0] + (vars->trigger_moby << 8) + 0x20) == 2) {
        if (g_game_flag_table[PROGRESS_MAIN_ENTRANCE_OPENED] == 0) {
            g_game_flag_table[PROGRESS_MAIN_ENTRANCE_OPENED] = 1;
        }
    }
}

/* moby_init_flag_once: the catalogue entry starts 8 bytes before the body (a stray
   "addiu $sp,$sp,0x190 ; nop" tail). Not a function start — left as retail asm. */

/* Waits for another object to reach its active state, then lifts this object up to its top height. */
void rising_platform_update_l13(Moby *moby) {
    RisingPlatform3826Vars *vars = moby->pvars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        vars->base_z = moby->position[2];
        vars->goal_z = moby->position[2] - 6.0f;
        moby->state = 1;
    }
    if (moby->state == 1) {
        u8 v = *((u8 *)g_moby_pool_start_l13[0] + (vars->trigger_index << 8) + 0x20);
        if (v == 2) {
            PlayMobySound(0, 0, moby);
            moby->state = v;
        }
    }
    if (moby->state == 2) {
        math_step_value_toward_target(&moby->position[2], (f32 *)(&vars->rise_velocity), vars->goal_z,
                      PER_SEC_SQ(6), PER_SEC_SQ(6), PER_SEC(12));
    }
}

extern u8 g_str_rising_platform_sound[];

/* Waits for another object to reach its active state, then lifts this object up to its top height and starts a sound. */
void rising_platform_sound_update(Moby *moby) {
    RisingPlatformSoundVars *vars = moby->pvars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        vars->base_z = moby->position[2];
        vars->goal_z = moby->position[2] - 6.0f;
        moby->state = 1;
    }
    if (moby->state == 1) {
        u8 v = *((u8 *)g_moby_pool_start_l13[0] + (vars->trigger_index << 8) + 0x20);
        if (v == 2) {
            moby->state = v;
            STUB_printf(g_str_rising_platform_sound);
        }
    }
    if (moby->state == 2) {
        math_step_value_toward_target(&moby->position[2], (f32 *)(&vars->rise_velocity), vars->goal_z,
                    PER_SEC_SQ(6), PER_SEC_SQ(6), PER_SEC(12));
    }
}

/* Separate camera activate, update and exit entries in camvtbl. */
/* Camera hook that does nothing. */
void cam_hook_noop(void *camera)
{
}

/* Camera hook that does nothing. */
void cam_hook_noop_alt(void *camera)
{
}

/* Camera hook that does nothing. */
void cam_hook_noop_extra(void *camera)
{
}
