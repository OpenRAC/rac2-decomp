#include "common.h"
#include "structs/usage_stat.h"
#include "pvars/guard.h"
#include "pvars/mutant_squirrel.h"
#include "pvars/todano_subtitle_triggers.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/text.h"


extern u8 *g_moby_list_start __attribute__((sda));

extern u16 *g_moby_l12_group_lists[];

extern s32 g_tourist_wait_counter __attribute__((sda));


extern void vec_clamp_length(f32 *buf, f32 x);


extern s32 g_slot_timer_threshold __attribute__((sda));

extern s32 g_guard_cooldown_min __attribute__((sda));

extern s32 g_guard_cooldown_max __attribute__((sda));

extern u16 g_slot_timer_reset_value __attribute__((sda));

extern f32 g_slot_timer_effect_param __attribute__((sda));

extern s32 FastDecTimer(void *arg0);


extern void func_3296A8(void *arg0, void *arg1, s32 arg2, f32 x, s32 arg3);

/* Walks the measured table of the given index down to its terminator. */
s32 space_tourist_all_idle(s32 list_index) {
    u16 *list_cursor = g_moby_l12_group_lists[list_index];
    u16 packed_id;
    u8 *moby_base;

    if (list_cursor == 0)
        return 1;
    moby_base = g_moby_list_start;
    do {
        Moby *moby_record;
        packed_id = *list_cursor;
        moby_record = moby_base + (packed_id & 0x7FFF) * 0x100;
        if (moby_record->oclass == MOBY_CLASS_SPACE_TOURIST) {
            if (moby_record->state != 1)
                return 0;
        }
        list_cursor++;
    } while ((s16)packed_id >= 0);
    return 1;
}

/* Arms the measured sub-object on the first entry. */
void sub_object_start_move(Moby *object, u8 *source_obj, u8 *dims, s32 first_entry) {
    f32 move_vec[4];
    u16 old_flags;

    if (object->next_seq != 0xA)
        anim_start_blended(object, 0xA, 0, 5);
    if (object->command != 8)
        moby_set_state(object, 8, 1);
    FastVecSub(move_vec, source_obj, object->position);
    vec_clamp_length(move_vec, 0.16666667f);
    FastVecAdd(object->position, object->position, move_vec);
    StepAngleTowardTarget(&object->rot[2], 0, *(f32 *)(dims + 8), 0.20943954f);
    if (first_entry != 0) {
        old_flags = object->flags;
        g_tourist_wait_counter = g_tourist_wait_counter + 1;
        object->collision = 0;
        object->flags = (old_flags | 0x41) & 0xEFFF;
        part_spawn_explosion_with_sparks(object, object->position, -1, 1.0f, 0.0f);
        moby_set_state(object, 1, 0);
    }
}

/* Steps the measured slot timer and restarts the tracked sub-object. */
void slot_timers_update(Moby *object) {
    GuardVars *state = object->pvars;
    u16 age;

    if (*(u8 *)((u8 *)state + 0x2EA) != 0) {
        *(u8 *)((u8 *)state + 0x2EA) = 0;
        if (*(s16 *)&state->head_turn.manip.joint < g_slot_timer_threshold)
            *(s16 *)&state->head_turn.manip.joint = math_random_int_range(g_guard_cooldown_min, g_guard_cooldown_max);
    }
    if (FastDecTimer((s16 *)&state->head_turn.manip.joint) == 0)
        *(u16 *)&state->head_turn.manip.next = g_slot_timer_reset_value;
    FastDecTimer(&state->head_turn.manip.scale_on);
    FastDecTimer((u8 *)state + 0x2E6);
    FastDecTimer((u16 *)&state->head_turn.manip.next);
    age = object->state_time;
    if (age <= 0xFFFE)
        object->state_time = age + 1;
    func_3296A8(*(void **)&state->head_turn.manip.quat[2], (u8 *)state + 0x420, 3, g_slot_timer_effect_param, 1);
}

extern u8 *g_tracked_object_ptr __attribute__((sda));

extern u8 *g_second_tracked_object __attribute__((sda));

/* Whether the tracked object is in a state that still counts as open. */
s32 tracked_object_is_open(void) {
    Moby *object = g_tracked_object_ptr;
    s32 result = 1;

    if (object == 0) {
        result = 0;
    } else {
        if (object->state == 6 || *(s8 *)((char *)object + 0x20) < 0
            || object->state == 8)
            result = 0;
    }
    return result;
}

/* The same test, with one more state in the closed set. */
s32 second_tracked_object_is_open(void) {
    Moby *object = g_second_tracked_object;
    s32 result = 1;

    if (object == 0) {
        result = 0;
    } else {
        if (object->state == 6) {
            result = 0;
        } else if (object->state == 5 || object->state == 8
                 || *(s8 *)((char *)object + 0x20) < 0) {
            result = 0;
        }
    }
    return result;
}

extern void squirrel_alert_group(void *);
extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern int point_in_path_xy(void *,void *,int,float);
extern u8 g_hero_prev_position[];
extern u8 *g_path_zone_table[];
extern float g_guard_zone_range __attribute__((sda));

/* Sets up the object's AI parameters on its first update, then refreshes its target state and
   clears it when the target leaves the object's zone. */
void guard_creature_update(Moby *creature) {
    MutantSquirrelVars *vars=creature->pvars;
    if(!creature->state) {
        creature->pclass->type=5;
        creature->flags|=MOBY_IS_TARGET;
        vars->info.look_range=FloatToInt(15.0f);vars->info.look_height=FloatToInt(6.0f);
        vars->info.unk_09=1;
        vars->reaction.state=8; vars->reaction.behavior=3; vars->reaction.small_anim=11; vars->reaction.big_anim=11;
        vars->reaction.death_anim=13; vars->reaction.tumble_anim=14;
        vars->reaction.speed=1.0f/6.0f; vars->reaction.rise_speed=1.0f/12.0f;
        vars->reaction.gravity=0.0055555557f;
        vars->reaction.fall_gravity=1.0f/120.0f; vars->reaction.drag=1.0f/240.0f;
        vars->reaction.radius=0.5f; vars->reaction.height=0.5f; vars->reaction.bounce=0.4f;
        vars->reaction.small_top_time=7; vars->reaction.small_land_time=10; vars->reaction.big_top_time=7; vars->reaction.big_land_time=10; vars->reaction.death_top_time=8; vars->reaction.death_land_time=12;
        if(vars->range==0) vars->range=16;
        if(vars->fade_frames==0) vars->fade_frames=24;
        if(vars->unk_140) vars->info.health=1;
        vars->info.weight=3;
        qcopy_nc(vars->velocity_step,creature->position);
        vars->move.body_turns[0]=&vars->joint1_turn;vars->move.body_turns[1]=&vars->joint0_turn;
        vars->move.arrive_distance=1;vars->move.clearance=0.25f;vars->move.radius=0.5f;
        vars->move.max_step_up=0.4f;vars->move.max_step_down=0.4f;
        vars->move.max_slope=0.78539824f;vars->move.walk_angle=0.52359885f;
        vars->move.gravity=0.0055555557f;
        if(vars->jump_path!=-1) moby_set_state(creature,14,5);
        else if(vars->start_path==-1) {
            moby_set_state(creature,1,0);
            if(creature->next_seq) anim_start_blended(creature,0,0,0);
        } else {
            moby_set_state(creature,9,4);
            if(creature->next_seq!=14) anim_start_blended(creature,14,0,0);
            creature->position[2]+=4;creature->collision=0;
            creature->flags=(creature->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
        }
    }
    if(creature->in_view && fast_vec_dist(creature->position,g_hero_prev_position)<24) {moby_update_ground_check(creature);creature->shadow_range=22;}
    if(moby_apply_damage_to_object(creature,&vars->reaction.fade.timer,0)) squirrel_alert_group(creature);
    vars->sees_target=weapon_select_aim_target(creature, -1, vars->range, 3, 0, 0);
    if((void *)vars->aim.moby) vars->target_368=(void *)vars->aim.moby; else vars->target_368=g_hero.moby;
    if(vars->sees_target==1) {
        float zone_range=g_guard_zone_range;
        if(vars->zone!=-1) {
            u8 *zone_info=g_path_zone_table[vars->zone];
            if(!point_in_path_xy(vars->aim.moby->position,zone_info+0x10,*(int *)zone_info,zone_range)) vars->sees_target=0;
        }
    }
    joint_turn_set_cheat_scale(creature,&vars->aim_turn,1,1,g_guard_zone_range);
}


/* Plays subtitle lines, each gated on its record in the subtitle history (the record index is
   the second argument of subtitle_request_voice_line). */

extern UsageStat g_subtitle_history[];
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u32 g_frame_counter;
extern int g_current_map_index[] __attribute__((sda));
extern int IsPointInCuboid(void *,int);
extern int fast_dec_word_timer(void *);

/* Plays subtitle lines, each gated on its record in the subtitle history (the record index is
   the second argument of subtitle_request_voice_line). */
void UpdateTodanoSubtitleTriggers(Moby *creature) {
    TodanoSubtitleTriggersVars *vars = creature->pvars;

    switch (creature->state) {
    case 0:
        creature->update_dist = 255;
        vars->timer = -1;
        moby_set_state(creature, 1, -1);
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_00) && (int)g_hero.lock_moby
            && !g_subtitle_history[121].count)
            subtitle_request_voice_line(0xA22, 121);
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_04) && !g_item_owned_flags[ITEM_INFILTRATOR]) {
            if (g_subtitle_history[92].count) {
                u32 now_time = g_frame_counter;
                u32 last_time = g_subtitle_history[92].last_time;

                if (now_time - last_time > 0x438 || last_time == 0)
                    subtitle_request_voice_line(0xA05, 92);
                else if (last_time < now_time)
                    g_subtitle_history[92].last_time = now_time;
            } else {
                if (g_subtitle_history[92].count < 65535)
                    g_subtitle_history[92].count++;
                if (g_subtitle_history[92].last_time < g_frame_counter)
                    g_subtitle_history[92].last_time = g_frame_counter;
                g_subtitle_history[92].level_mask = (g_subtitle_history[92].level_mask | (1u << g_current_map_index[0])) | 0x80000000u;
            }
        }
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_08)) {
            u8 *watched = g_moby_list_start + (vars->linked_moby << 8);

            if (watched && *(s16 *)(watched + 0xAA) == 0xFB8 /* moby class 4024 */ && watched[0x20] != 254 && watched[0x20] != 253) {
                if (vars->timer < 0)
                    vars->timer = 0x2A30;
                else if (!vars->timer) {
                    u32 seen_before = g_subtitle_history[93].level_mask & (1 << g_current_map_index[0]);

                    if (!seen_before)
                        subtitle_request_voice_line(0xA06, 93);
                }
            }
        }
        if (g_item_owned_flags[ITEM_ARMOR_MAGNETIZER] && g_hero.state.current != HERO_STATE_STAND_STILL) {
            u32 seen_before = g_subtitle_history[127].level_mask & (1 << g_current_map_index[0]);

            if (!seen_before)
                subtitle_request_voice_line(0xA28, 127);
        }
        if (vars->timer >= 0)
            fast_dec_word_timer(&vars->timer);
        break;
    }
}
