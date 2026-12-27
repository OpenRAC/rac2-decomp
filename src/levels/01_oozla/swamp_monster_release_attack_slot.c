#include "common.h"
#include "enums/item_id.h"
#include "enums/text_id.h"
#include "structs/usage_stat.h"
#include "structs/impact.h"
#include "structs/moby_blocks.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/swamp_monster_arm.h"
#include "pvars/swamp_monster_eye.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/animation.h"
#include "game/save.h"
#include "game/camera.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/particles.h"

/* Quadword copies and clears, the spelling that reaches lq/sq. */

extern CollisionHit g_collision_hit_l01;

extern u32 g_pHeroMoby[];

extern s32 coll_cast_object_line(void *a0, u32 a1, u32 a2, u32 a3, f32 f12, f32 f13, u32 a4, u32 a5, u32 a6);

extern u8 *D_L01_001B255C_sda[] __attribute__((sda));
extern LevelPath *g_paths_l01[];

extern u8 *g_moby_pool_start_l01 __attribute__((sda));

/* cutscene_trigger_update: scalar `sda` declarations under -G0 give retail's absolute accesses and
   its $gp loads in delay slots. */
extern u8 g_has_dynamo __attribute__((sda));
extern UsageStat g_subtitle_history[];
extern RequestQueue g_request_queue_l01;
extern Cuboid *g_cuboids_l01 __attribute__((sda));
extern int g_current_game_mode_l01 __attribute__((sda));
extern int g_cutscene_flag __attribute__((sda));
extern float g_black_fade_l01 __attribute__((sda));
extern u32 g_frame_counter __attribute__((sda));

/* Frees the object at 0xD8 of the object at 0x68 and clears its 0xDC flag. */
/* Gives back the shared attack slot this monster was holding, if any. */
void swamp_monster_release_attack_slot(Moby *moby)
{
    SwampMonsterArmVars *vars = moby->pvars;

    if (moby->group != 0xFF && vars->is_first_frame != 0)
        fast_dec_word_timer(vars->shared_delay);
    vars->is_first_frame = 0;
}

/* Releases the sub-objects at 0xC0, 0xBC, 0xC4 and 0x26, first bumping the counter at 0x96. */
/* Cleans up the swamp monster arm timers when it is removed. */
void swamp_monster_release_arm_timers(u8 *moby)
{
    Moby *moby_alias = moby;
    SwampMonsterArmVars *vars = moby_alias->pvars;

    if (vars->aim.found == 0)
        fast_dec_word_timer(&vars->rest_delay);
    if (moby_alias->state_time < 0xFFFE)
        moby_alias->state_time = moby_alias->state_time + 1;
    fast_dec_word_timer(&vars->attack_delay);
    fast_dec_word_timer(&vars->timer_C4);
    FastDecTimer(&vars->info.hit_timer);
}

/* Registers the object with the 0x04000009 descriptor and arms its 0x00 flag once. */
/* Tests a swing between two points against the hero and plays a hit sound the first time. */
void swamp_monster_test_attack_segment_hits_hero(u8 *moby, u32 segment_start, u32 segment_end, u8 width, u8 *sound_played)
{
    u8 *attacker = moby;
    u8 *sound_flag = sound_played;

    if (coll_cast_object_line(attacker, segment_start, segment_end, 0x04000009, (f32)width, 1.0f, 0, 1, 1) == 0)
        return;
    if ((u32)g_collision_hit_l01.moby != g_pHeroMoby[0])
        return;
    if (*sound_flag == 0)
        return;
    PlayMobySound(3, 0, attacker);
    *sound_flag = 1;
}

/* While the owner's kind (+0x95) is 6, serves the two entities whose ids lie at +0xA0 and +0xA4. */
/* Shares health between this body and its two linked parts. When it runs out, both play their death moves. */
s32 swamp_monster_sync_linked_parts_health(Moby *moby)
{
    SwampMonsterEyeVars *vars;
    Moby *part;
    SwampMonsterArmVars *part_vars;
    s32 *part_ids;
    s32 i;
    LevelPath *path_table;
    s32 shared_value;

    vars = moby->pvars;
    if (moby->behavior == SWAMP_ARM_HITS)
        return 0;
    part_ids = &vars->first_arm;
    for (i = 0; i < 2; i++) {
        if (part_ids[i] == -1)
            continue;
        part = D_L01_001B255C_sda[0] + (part_ids[i] << 8);
        part_vars = part->pvars;
        if (moby->behavior == SWAMP_ARM_IS_UNDER_WATER && part_vars->aim.found == 1)
            script_queue_keyed_request(vars->request_key_D0, vars->request_D8);
        if (part->behavior == 8)
            continue;
        shared_value = part_vars->rest_delay;
        if (shared_value < vars->has_goal)
            shared_value = vars->has_goal;
        vars->has_goal = shared_value;
        part_vars->rest_delay = shared_value;
        if (vars->info.health <= 0.0f) {
            if (moby->next_seq != 5)
                anim_start_blended(moby, 5, 0, 10);
            vars->info.health = 0.0f;
            part_vars->info.health = 0.0f;
            if (part->next_seq != 4 && part->seq != 4)
                anim_start_blended(part, 4, 0, 10);
            part->behavior = 8;
            moby_set_state(moby, 0, SWAMP_ARM_HITS);
        }
        qcopy(vars->target_position, &part_vars->aim);
        path_table = g_paths_l01[vars->area_path];
        math_closest_point_on_polygon_edge(vars->goal, &part_vars->aim, path_table->points, path_table->count);
    }
    return vars->has_goal;
}

/* Sends the timer string and steps the 0x2E/0x28/0x2A state fields of the owner. */

/* Seeds the state block (random timers, the saved position, its mode bytes), lets the table
   entry it names inherit the object's float at +0x18, then starts either the flagged (0xAC)
   or the plain animation. */
/* Sets up a body part when it appears, picks random timers and starts its first animation. */
void swamp_monster_init_linked_body_part(Moby *moby)
{
    SwampMonsterEyeVars *vars = moby->pvars;

    vars->info.look_range = FloatToInt(30.0f);
    vars->info.look_height = FloatToInt(24.0f);
    moby->scale = moby->pclass->scale;
    qcopy(vars->start_position, moby->position);
    vars->info.weight = 3;
    vars->info.morph = 3;
    vars->info.aim_height = 3.0f;
    vars->blink_delay = 0;
    vars->unk_C0 = -1;
    vars->info.radius = 8;
    if (vars->linked_index != -1) {
        Moby *linked_part = (u8 *)MOBY_AT(D_L01_001B255C_sda[0], vars->linked_index);

        if (linked_part->state != MOBY_FREE) {
            if (linked_part->state != MOBY_DELETED)
                linked_part->position[2] = moby->position[2];
        }
    }
    if (vars->area_path != -1)
        path_compute_segment_lengths_l01(g_paths_l01[vars->area_path]);
    if (vars->glow_effect != 0) {
        moby->flags &= ~MOBY_IS_TARGET;
        anim_start_immediate(moby, 0, 0);
        moby->anim_speed = 0;
        moby_set_state(moby, 0, SWAMP_EYE_IS_UNDER_WATER);
        return;
    }
    moby->flags |= MOBY_IS_TARGET;
    anim_start_immediate(moby, 1, 0);
    moby_set_state(moby, 0, SWAMP_EYE_WAITS);
}

/* Releases the three sub-objects at 0xBC, 0xB4 and 0x26, first bumping the counter at 0x96. */
/* Cleans up the part timers when it is removed. */
void swamp_monster_release_timers(Moby *moby)
{
    SwampMonsterEyeVars *vars = moby->pvars;

    if (moby->state_time < 0xFFFE)
        moby->state_time = moby->state_time + 1;
    fast_dec_word_timer(&vars->has_goal);
    fast_dec_word_timer(&vars->blink_delay);
    FastDecTimer(&vars->info.hit_timer);
}

/* The group count and the entity base, read as bare symbols (`sda` arrays of unknown size: the
   assembler makes the loads $gp ones in a branch delay slot); the base takes a second name
   because g_moby_pool_start_l01 is declared above with its pointer type. */
extern s32 g_moby_group_count_l01[] __attribute__((sda));
extern u16 *g_moby_group_lists_l01[];

/* While the owner's kind (+0x95) is 5 or 6 and its timer (+0x20) is positive, finds the entity
   moby_get_hit names (only when the state's halfword at +0x26 is below 1) and its distance
   f20 from moby_update_aim_target_strength; when that is positive, walks the id list of the owner's group and
   sets the effect record each entity hands out (moby_get_target_info: class-dependent 60 or 0 at +6,
   the distance taken off its float at +0), otherwise takes the distance off the timer. Then
   it runs the timer out (releasing the entity at +0xCC and switching to state 5), or, below it,
   enters state 4 for a distance of 1.0 or more and scales the vector at +0x90. At the end the
   shared update runs and the timer ratio is handed to hud_start_overlay. The function keeps
   the second `p != 0` guard of the walk; swamp_monster_sync_linked_parts_health returns a word, and the retail
   copy of the 0.2 limit holds one ulp more than 0.2f. */
/* Handles damage to a body part, then switches it to a hit or death animation and pushes it away. */
void swamp_monster_apply_damage(Moby *moby)
{
    SwampMonsterEyeVars *state = moby->pvars;
    Impact *attacker;
    Impact *hit_source;
    Moby *group_member;
    TargetInfo *hit_record;
    u16 *member_list;
    f32 damage;
    f32 push_strength;
    s32 hit_duration;
    u16 class_id;

    if (moby->behavior >= SWAMP_EYE_WATCHES && moby->behavior <= SWAMP_EYE_IS_HIT && 0.0f < state->info.health) {
        attacker = moby_get_hit(moby, 0x10000, 0);
        hit_source = attacker;
        if (state->info.hit_timer >= 1)
            hit_source = 0;
        damage = moby_update_aim_target_strength(moby, hit_source);
        if (hit_source != 0 && 0.0f < damage) {
            if (moby->group != 0xFF && state->first_arm != -1) {
                class_id = hit_source->source->oclass;
                hit_duration = (class_id == MOBY_CLASS_GRAVITY_BOMB_PROJECTILE || class_id == MOBY_CLASS_BLAST) ? 60 : 0;
                for (member_list = g_moby_group_lists_l01[moby->group];
                     moby->group != 0xFF && moby->group <= g_moby_group_count_l01[0] && member_list != 0 &&
                     ((member_list != 0 && (short)member_list[-1] >= 0) || member_list == g_moby_group_lists_l01[moby->group]);
                     member_list++) {
                    group_member = D_L01_001B255C_sda[0] + ((*member_list & 0x7FFF) << 8);
                    if (group_member == 0)
                        break;
                    hit_record = moby_get_target_info(group_member);
                    if (hit_record != 0) {
                        hit_record->hit_timer = hit_duration;
                        hit_record->health = hit_record->health - damage;
                        hit_record->hit_kind = state->info.hit_kind;
                        hit_record->attacker = state->info.attacker;
                        hit_record->attack_time = state->info.attack_time;
                    }
                    group_member->hit_slot = 0xFF;
                }
            } else {
                state->info.health = state->info.health - damage;
            }
        }
        moby->hit_slot = 0xFF;
        if (state->info.health < 0.0f) {
            if (state->linked_index != -1)
                DeleteMoby(D_L01_001B255C_sda[0] + (state->linked_index << 8));
            state->linked_index = -1;
            if (moby->next_seq != 5)
                anim_start_blended(moby, 5, 0, 10);
            state->info.health = 0.0f;
            moby_set_state(moby, 0, SWAMP_EYE_IS_HIT);
            moby->flags = moby->flags & ~MOBY_IS_TARGET;
        } else {
            if (1.0f <= damage) {
                state->has_goal = 0xF0;
                if (moby->next_seq != 4)
                    anim_start_blended(moby, 4, 0, 3);
                moby->flags = moby->flags & ~MOBY_IS_TARGET;
                moby_set_state(moby, 0, SWAMP_EYE_IS_HIT);
            }
            if (0.1f < damage) {
                FastVecSub(state->push, moby->position, g_hero.motion.pos);
                push_strength = (damage + damage + 3.0f) * PER_SEC(1);
                if (PER_SEC(12) < push_strength)
                    push_strength = PER_SEC(12);
                vec_scale_to_length(state->push, state->push, push_strength);
                state->unk_98 = 0;
            }
        }
    } else {
        moby->hit_slot = 0xFF;
    }
    swamp_monster_sync_linked_parts_health(moby);
    if (moby->behavior >= SWAMP_EYE_WATCHES && moby->behavior <= SWAMP_EYE_IS_HIT)
        hud_start_overlay(1, 0, state->info.health / IntToFloat(state->info.max_health));
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 moby_index;
    /* 0x10 */ u8 pad_10[0x28];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 pad_40[0x80];
    /* 0xC0 */ u16 unk_C0;
    /* 0xC2 */ u16 elapsed;
    /* 0xC4 */ u32 start;
} CutsceneTriggerVars;

/* Three states on the byte at +0x20: 0 raises the moby by 0.75 and sets its scale to 1.5 times
   the class value (or frees it while g_has_dynamo is set); 1 turns it (+0xF8) and, once the point
   g_hero_position lies in the cuboid its vars name at +4, queues movie 0x26 (QueueMovie) and enters
   state 2; 2 bumps the counter at +0x96, waits for game_is_either_mode_two, then runs the level calls for
   the entry its vars name at +8, flags the object named at +0xC once, steps the subtitle history
   timer of entry 16 (TryQueueSubtitleSelection 0x9B9 after 180 frames) and frees the moby.
   The timer's three loads keep their retail order only when the frame counter is read last. */
/* Cutscene trigger. When the hero walks into its zone it plays a movie, runs the level event and removes itself. */
void cutscene_trigger_update(Moby *moby)
{
    CutsceneTriggerVars *vars = moby->pvars;
    Cuboid *anchor;
    int screen_mode;

    switch (moby->state) {
    case 0:
        if (g_has_dynamo) {
            DeleteMoby(moby);
            break;
        }
        moby->position[2] += 0.75f;
        moby->scale = moby->pclass->scale * 1.5f;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->rot[2] = FastAddRotations(moby->rot[2], DEG_PER_SEC(270));
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid)) {
            vars = &g_request_queue_l01;
            if (req_push_queue(vars, 0x26)) {
                req_launch_queued(vars);
                moby_set_state(moby, 2, -1);
            }
        }
        if (moby->in_view)
            part_spawn_sparkles_and_glow_rings(moby);
        break;
    case 2:
        screen_mode = g_current_game_mode_l01;
        moby->state_time++;
        if (screen_mode == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (game_is_either_mode_two())
            break;
        anchor = &g_cuboids_l01[vars->unk_08];
        g_cutscene_flag = 0;
        g_black_fade_l01 = 0;
        hero_reset_position_and_direction(anchor->position, anchor->rotation, 0x6F, 1);
        give_item(ITEM_DYNAMO);
        hero_equip_item(ITEM_DYNAMO);
        msg_box_show_short_text_id(TEXT_YOU_GOT_THE_DYNAMO, -1);
        MemcardSave(0, -1);
        if (vars->moby_index != -1) {
            vars = ((Moby *)(g_moby_pool_start_l01 + (vars->moby_index << 8)))->pvars;
            if (!vars->unk_3C) {
                cam_start_path(vars->unk_38);
                vars->unk_3C = 1;
            }
            vars = g_subtitle_history;
            if (!vars->unk_C0) {
                u16 elapsed = vars->elapsed;
                u32 start = vars->start;
                u32 now = g_frame_counter;

                if (start + elapsed >= now - 2) {
                    vars->elapsed = ++elapsed;
                    if (elapsed >= 180) {
                        subtitle_request_voice_line(0x9B9, 0x10);
                        vars->elapsed = 0;
                    }
                } else {
                    if (start < now)
                        vars->start = now;
                    vars->elapsed = 0;
                }
            }
        }
        DeleteMoby(moby);
        break;
    }
}
