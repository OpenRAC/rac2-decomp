#include "common.h"
#include "enums/bot_command.h"
#include "pvars/bot.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "structs/usage_stat.h"
#include "game/hero.h"
#include "globals/target_counters.h"
extern UsageStat g_subtitle_history[];
typedef struct {
    u8 padding_0[0x20];
    float movement_scale;
    s16 movement_enabled;
    u8 padding_26[0x2];
    u8 movement_mode;
    u8 padding_29[0xE7];
    float collision_radius;
    float collision_height;
    float movement_limit;
    float movement_acceleration;
    float turn_scale;
    u8 padding_124[0x18];
    float turn_step;
    float turn_limit;
    float movement_speed;
    u8 padding_148[0x10];
    u8 * movement_data;
    u8 * path_data;
    u8 padding_160[0x40];
    float floor_height;
    u8 padding_1A4[0x44];
    int path_index;
    u8 padding_1EC[0x14];
    int groups[8];
    u32 area_id;
    u8 padding_224[0x130];
    Moby *child;
    Moby *target;
    u8 padding_35C[0x8];
    int command_cooldown;
    u8 padding_368[0x1C];
    int tilt_timer;
    float tilt_pitch;
    float tilt_yaw;
    u8 padding_390[0x14];
    float initial_height;
} TargetState;

extern u32 g_frame_counter;
extern int g_current_map_index;
extern TargetCounters g_hud_texture_pair_table_l03 __attribute__((sda));
extern float g_bot_move_speed __attribute__((sda));
extern float g_bot_chase_distance __attribute__((sda));
extern int g_bot_last_frame __attribute__((sda));
extern int g_bot_frame_threshold __attribute__((sda));
extern u16 g_bot_child_value __attribute__((sda));
extern CameraSystem g_camera_l03;
extern int g_moby_group_count_l03[] __attribute__((sda));
extern Moby *g_moby_pool_start_l03[] __attribute__((sda));
extern u16 *g_moby_group_lists_l03[];
extern int g_level_frame_count_l03;
extern u8 *SpawnExplosion(void *,int,int,int,int,int,int,int,float,float,int,int,int,void *);
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);

/* Updates a bot moby (Bridgebot, Gadgebot and similar) that follows the hero's commands: sets it up, counts it for challenges and switches its state. (PAL: frame counts scaled to 50 Hz) */
void update_commanded_moby_pal(Moby *object)
{
    Vec4 point, first, second;
    TargetState *vars = object->pvars;
    BotVars *state = vars;
    Moby *target;
    int type, i;
    float distance;
    int permitted;
    if (object->state == 0) {
        if (math_random_int_below(2)) object->flags |= MOBY_MIRRORED;
        else object->flags &= 0x7FFF;
        object->unk_7E |= 1;
        object->position[2] = coll_probe_ground_height_below(object->position, 0, 0.5f);
        vars->initial_height = object->position[2];
        type = object->oclass;
        if (type == MOBY_CLASS_GADGEBOT) {
            vars->child = CreateMoby(MOBY_CLASS_BREAKABLE);
            if (vars->child) {
                moby_init_child_from_parent(vars->child, object);
                vars->child->draw_dist = 0x30;
            }
        } else {
            vars->child = CreateMoby(MOBY_CLASS_TRIGGER_EFFECT);
            if (vars->child) {
                moby_init_child_from_parent(vars->child, object);
                vars->child->parts_left = g_bot_child_value;
                vars->child->draw_dist = 0x30;
                if (object->oclass == MOBY_CLASS_BOT) {
                    vars->child->scale = vars->child->pclass->scale * 1.2f;
                }
            }
        }
        vars->movement_mode = 3;
        vars->movement_scale = 1.0f;
        vars->movement_enabled = 1;
        vars->movement_speed = g_bot_move_speed;
        vars->collision_height = 0.3f;
        switch (object->oclass) {
        case MOBY_CLASS_BOT:
            vars->collision_radius = 0.42f;
            object->position[2] += 0.089f;
            break;
        case MOBY_CLASS_BRIDGEBOT:
            vars->collision_radius = 0.39f;
            object->position[2] += 0.089f;
            vec_scale_to_length(&point, object->rot_rows[0], -0.2f);
            FastVecAdd(object->position, &point, object->position);
            break;
        case MOBY_CLASS_BOT_2:
            vars->collision_radius = 0.42f;
            object->position[2] += 0.089f;
            break;
        default:
            vars->collision_radius = 0.15f;
            object->position[2] += 0.089f;
            break;
        }
        vars->movement_limit = 0.5f;
        vars->movement_acceleration = 0.5f;
        vars->turn_scale = 1.5882498f;
        vars->turn_limit = 0.52359885f;
        vars->movement_data = &state->head_turn;
        vars->path_data = &state->body_turn;
        vars->turn_step = 0.008f;
        moby_set_state(object, BOT_WAITS_TO_BE_FOUND, BOT_STAYS);
        if (object->next_seq)
            anim_start_blended(object, 0, math_random_int_below(object->pclass->seqs[0]->nframes), 0);
        if (object->oclass == MOBY_CLASS_BRIDGEBOT) {
            for (i = 0; i < 8; i++) {
                u16 *ids;
                if (vars->groups[i] == -1) continue;
                for (ids = g_moby_group_lists_l03[vars->groups[i]];
                     (vars->groups[i] & 255) != 255 && vars->groups[i] <= g_moby_group_count_l03[0] && ids != 0 &&
                     ((s16)ids[-1] >= 0 || ids == g_moby_group_lists_l03[vars->groups[i]]);
                     ids++) {
                    Moby *member = &g_moby_pool_start_l03[0][*ids & 0x7FFF];
                    if (member == 0) break;
                    if (member->oclass == MOBY_CLASS_TOGGLING)
                        route_set_node_enabled_flag(vars->area_id, member->position, 0);
                }
            }
        } else if (object->oclass == MOBY_CLASS_BOT_2 && object->next_seq != 6) {
            anim_start_blended(object, 6, 0, 0);
        }
    }
    if (object->in_view && fast_vec_dist(object->position, g_camera_l03.pos) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (object->state > BOT_WAITS_TO_BE_FOUND && object->behavior != BOT_MAKES_BRIDGE) moby_add_id_to_frame_list(object);
    if (moby_get_hit(object, 1, 0) ||
        (object->position[2] < vars->initial_height - 10.0f &&
         object->position[2] - 10.0f < vars->floor_height)) {
        if (subtract_integer_with_clamp(g_bot_last_frame - g_level_frame_count_l03) > PAL_FRAMES(g_bot_frame_threshold)) {
            point.q = 0;
            point.f[2] = 0.5f;
            g_bot_last_frame = g_level_frame_count_l03;
            FastVecAdd(&point, &point, object->position);
            SpawnExplosion(object->position,0,5,5,5,10,20,0,0.25f,20.0f,1,0,0,0);
            if (object->oclass == MOBY_CLASS_GADGEBOT)
                part_spawn_masked_debris((char *)object, 15, (float *)(state->move.velocity), 3.0f, 6.0f, 3.0f, 6.0f, 255);
            moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
            qzero(state->move.velocity);
            vars->path_index = -1;
            ChooseVisibleGroupTarget(object, first.f, second.f);
            moby_fuse_linked_objects(object, &first, &second, 0, 0);
        }
        object->hit_slot = 255;
    }
    if (object->behavior == BOT_MAKES_BRIDGE) g_hud_texture_pair_table_l03.active++;
    if (g_subtitle_history[39].count < 65535 && object->oclass == MOBY_CLASS_BRIDGEBOT && object->state != BOT_WAITS_TO_BE_FOUND && moby_find_entity_nearby(object)) {
        if (g_subtitle_history[39].count != 0) {
            if (PAL_FRAMES(g_frame_counter) - g_subtitle_history[39].last_time > 900 || g_subtitle_history[39].last_time == 0)
                subtitle_request_voice_line(0x9D0, 0x27);
            else if (g_subtitle_history[39].last_time < PAL_FRAMES(g_frame_counter)) g_subtitle_history[39].last_time = PAL_FRAMES(g_frame_counter);
        } else {
            g_subtitle_history[39].count++;
            if (g_subtitle_history[39].last_time < PAL_FRAMES(g_frame_counter)) g_subtitle_history[39].last_time = PAL_FRAMES(g_frame_counter);
            g_subtitle_history[39].level_mask = (g_subtitle_history[39].level_mask | (1 << g_current_map_index)) | 0x80000000;
        }
    }
    if (g_subtitle_history[128].count < 65535 && object->oclass == MOBY_CLASS_BOT && object->state != BOT_WAITS_TO_BE_FOUND && moby_find_nearest_entity_b(object)) {
        if (g_subtitle_history[128].count != 0) {
            if (PAL_FRAMES(g_frame_counter) - g_subtitle_history[128].last_time > 900 || g_subtitle_history[128].last_time == 0)
                subtitle_request_voice_line(0xA29, 0x80);
            else if (g_subtitle_history[128].last_time < PAL_FRAMES(g_frame_counter)) g_subtitle_history[128].last_time = PAL_FRAMES(g_frame_counter);
        } else {
            g_subtitle_history[128].count++;
            if (g_subtitle_history[128].last_time < PAL_FRAMES(g_frame_counter)) g_subtitle_history[128].last_time = PAL_FRAMES(g_frame_counter);
            g_subtitle_history[128].level_mask = (g_subtitle_history[128].level_mask | (1 << g_current_map_index)) | 0x80000000;
        }
    }
    if (g_subtitle_history[97].count < 65535 && object->oclass == MOBY_CLASS_BOT_2 && object->state != BOT_WAITS_TO_BE_FOUND && moby_find_nearest_pickup_target(object)) {
        if (g_subtitle_history[97].count != 0) {
            if (PAL_FRAMES(g_frame_counter) - g_subtitle_history[97].last_time > 900 || g_subtitle_history[97].last_time == 0)
                subtitle_request_voice_line(0xA0A, 0x61);
            else if (g_subtitle_history[97].last_time < PAL_FRAMES(g_frame_counter)) g_subtitle_history[97].last_time = PAL_FRAMES(g_frame_counter);
        } else {
            g_subtitle_history[97].count++;
            if (g_subtitle_history[97].last_time < PAL_FRAMES(g_frame_counter)) g_subtitle_history[97].last_time = PAL_FRAMES(g_frame_counter);
            g_subtitle_history[97].level_mask = (g_subtitle_history[97].level_mask | (1 << g_current_map_index)) | 0x80000000;
        }
    }
    if (object->state != BOT_WAITS_TO_BE_FOUND && vec_distance_xy(object->position, g_hero.motion.pos) < 16.0f) {
        g_hud_texture_pair_table_l03.near_player++;
        switch (object->oclass) {
        case MOBY_CLASS_BRIDGEBOT: g_hud_texture_pair_table_l03.near_bridgebots++; break;
        case MOBY_CLASS_BOT: g_hud_texture_pair_table_l03.near_hammerbots++; break;
        case MOBY_CLASS_BOT_2: g_hud_texture_pair_table_l03.near_liftbots++; break;
        }
    }
    permitted = 1;
    if (g_hero.bot_command == BOT_COMMAND_NONE || object->state == BOT_WAITS_TO_BE_FOUND || object->state == BOT_STARTS_WORK || object->behavior == BOT_FLIES)
        permitted = 0;
    else if (vars->command_cooldown) permitted = 0;
    else if (object->behavior == BOT_MAKES_BRIDGE && g_hero.bot_command != BOT_COMMAND_BRIDGE) permitted = 0;
    else if (object->behavior == BOT_USES_HAMMER && g_hero.bot_command != BOT_COMMAND_HAMMER) permitted = 0;
    if (!permitted) return;
    switch (g_hero.bot_command) {
    case BOT_COMMAND_FOLLOW:
        if (object->behavior == BOT_FOLLOWS_HERO) return;
        distance = vec_distance_xy(object->position, g_hero.motion.pos);
        if (distance > g_bot_chase_distance) {
            moby_set_state(object, BOT_FOLLOWS, BOT_FOLLOWS_HERO);
            if (object->next_seq == 2) return;
            anim_start_blended(object, 2, math_random_int_below((*(u8 *)(*(u8 **)((u8 *)object->pclass + 0x50) + 0x10))), 8);
        } else {
            moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
            if (object->next_seq == 0) return;
            anim_start_blended(object, 0, math_random_int_below(object->pclass->seqs[0]->nframes), 8);
        }
        break;
    case BOT_COMMAND_ATTACK:
        if (object->behavior == BOT_ATTACKS || object->oclass != MOBY_CLASS_GADGEBOT) return;
        vars->target = moby_find_nearest_tilt_target(object);
        if (vars->target) {
            moby_set_state(object, BOT_CHASES_ENEMY, BOT_ATTACKS);
            if (object->next_seq != 3)
                anim_start_blended(object, 3, math_random_int_below((*(u8 *)(*(u8 **)((u8 *)object->pclass + 0x54) + 0x10))), 8);
        } else {
            moby_set_state(object, BOT_LOOKS_FOR_ENEMY, BOT_ATTACKS);
            if (object->next_seq != 0)
                anim_start_blended(object, 0, math_random_int_below(object->pclass->seqs[0]->nframes), 8);
        }
        break;
    case BOT_COMMAND_STAY:
        if (object->behavior != BOT_STAYS) {
            moby_set_state(object, BOT_STANDS, BOT_STAYS);
            if (object->next_seq) anim_start_blended(object, 0, math_random_int_below(object->pclass->seqs[0]->nframes), 8);
            vars->tilt_timer = PAL_FRAMES(math_random_int_range(60, 120));
            vars->tilt_pitch = 0;
            vars->tilt_yaw = 0;
        }
        break;
    case BOT_COMMAND_WORK:
        if (object->oclass != MOBY_CLASS_GADGEBOT) return;
        vars->command_cooldown = 25;
        if (object->behavior != BOT_WORKS) {
            vars->target = moby_find_nearest_entity_a(object);
            if (!vars->target) return;
            moby_compute_point_ahead_unit(vars->target, &point);
            if (route_check_points(vars->area_id, object->position, &point)) {
                qcopy(state->goal, &point);
                moby_set_state(object, BOT_WALKS_TO_WORK, BOT_WORKS);
                if (object->next_seq != 2) anim_start_blended(object, 2, 0, 8);
            } else vars->target = 0;
        } else if (object->state != BOT_STARTS_WORK) {
            moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
            if (object->next_seq != 0) anim_start_blended(object, 0, 0, 8);
        }
        break;
    case BOT_COMMAND_BRIDGE:
        if (object->oclass != MOBY_CLASS_BRIDGEBOT) return;
        vars->command_cooldown = 25;
        if (object->behavior != BOT_MAKES_BRIDGE) {
            vars->target = moby_find_entity_nearby(object);
            if (!vars->target) return;
            moby_set_state(object, BOT_WALKS_TO_BRIDGE_PLACE, BOT_MAKES_BRIDGE);
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 8);
            moby_compute_opposite_points(vars->target, &point, &first);
            if (route_check_points(vars->area_id, object->position, &point))
                qcopy(state->goal, &point);
            else qcopy(state->goal, &first);
        } else if (object->state == BOT_WALKS_TO_BRIDGE_PLACE) {
            moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
            if (object->next_seq) anim_start_blended(object, 0, 0, 17);
        } else if (object->state == BOT_IS_BRIDGE && !group_is_state_word_matching(object)) moby_place_held_object(object);
        break;
    case BOT_COMMAND_HAMMER:
        if (object->oclass != MOBY_CLASS_BOT) return;
        if (object->behavior != BOT_USES_HAMMER) {
            vars->target = moby_find_nearest_entity_b(object);
            if (!vars->target) return;
            moby_set_state(object, BOT_WALKS_TO_HAMMER_PLACE, BOT_USES_HAMMER);
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 8);
            vars->command_cooldown = 25;
            mat_compute_side_step_offset(vars->target, object->position, state->goal);
            return;
        }
        if (object->state != BOT_HAMMERS) {
            moby_switch(vars->target, 0);
            vars->target = 0; vars->command_cooldown = 25;
            moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
            if (object->next_seq) anim_start_blended(object, 0, 0, 17);
        }
        break;
    case BOT_COMMAND_LIFT:
        if (object->oclass != MOBY_CLASS_BOT_2) return;
        if (object->behavior != BOT_USES_LIFT) {
            vars->target = moby_find_nearest_pickup_target(object);
            if (!vars->target) return;
            moby_set_state(object, BOT_WALKS_TO_LIFT_PLACE, BOT_USES_LIFT);
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 8);
            target = vars->target; vars->command_cooldown = 25;
            switch (target->oclass) {
            case MOBY_CLASS_TIMED_STATE_EFFECT: moby_compute_point_ahead(target, state->goal); break;
            case MOBY_CLASS_SWING: moby_compute_point_ahead_scaled(target, state->goal); break;
            }
        } else if (object->state != BOT_LIFTS) {
            moby_switch(vars->target, 0);
            vars->target = 0; vars->command_cooldown = 25;
            moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
            if (object->next_seq) anim_start_blended(object, 0, 0, 17);
        }
        break;
    case BOT_COMMAND_REFUSE:
        if (object->oclass == MOBY_CLASS_GADGEBOT) {
            if (object->behavior != BOT_FOLLOWS_HERO) moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
        } else moby_set_state(object, BOT_FACES_HERO, BOT_FOLLOWS_HERO);
        break;
    }
}
