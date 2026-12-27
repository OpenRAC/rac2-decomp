#include "common.h"
#include "structs/camera.h"
#include "units.h"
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
    u8 * child;
    u8 * target;
    u8 padding_35C[0x8];
    int command_cooldown;
    u8 padding_368[0x1C];
    int tilt_timer;
    float tilt_pitch;
    float tilt_yaw;
    u8 padding_390[0x14];
    float initial_height;
} TargetState;

extern u32 g_frame_counter __attribute__((sda));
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
extern void moby_compute_point_ahead(void *, void *);
extern void moby_add_id_to_frame_list(int);
extern u8 *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, void *, float);
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);
extern void ChooseVisibleGroupTarget(u8 *, float *, float *);
extern u8 *moby_find_entity_nearby(u8 *);
extern u8 *moby_find_nearest_entity_b(u8 *);
extern u8 *moby_find_nearest_pickup_target(u8 *);
extern u8 *moby_find_nearest_tilt_target(u8 *);
extern u8 *moby_find_nearest_entity_a(u8 *);
extern void moby_compute_point_ahead_unit(void *, void *);
extern void mat_compute_side_step_offset(void *, void *, void *);
extern void moby_compute_point_ahead_scaled(void *, void *);
extern int group_is_state_word_matching(void *);
extern void moby_place_held_object(void *);

/* Updates a bot moby (Bridgebot, Gadgebot and similar) that follows the hero's commands: sets it up, counts it for challenges and switches its state. */
void UpdateCommandedMoby(Moby *object)
{
    Vec4 point, first, second;
    TargetState *vars = object->pvars;
    u8 *state = (u8 *)vars;
    Moby *target;
    int type, i;
    float distance;
    int permitted;
    if (object->state == 0) {
        if (math_random_int_below(2)) object->flags |= 0x8000;
        else object->flags &= 0x7FFF;
        object->unk_7E |= 1;
        object->position[2] = coll_probe_ground_height_below(object->position, 0, 0.5f);
        vars->initial_height = object->position[2];
        type = object->oclass;
        if (type == MOBY_CLASS_GADGEBOT) {
            vars->child = CreateMoby(MOBY_CLASS_BREAKABLE);
            if (vars->child) {
                moby_init_child_from_parent(vars->child, object);
                ((Moby *)vars->child)->draw_dist = 0x30;
            }
        } else {
            vars->child = CreateMoby(MOBY_CLASS_TRIGGER_EFFECT);
            if (vars->child) {
                moby_init_child_from_parent(vars->child, object);
                ((Moby *)vars->child)->parts_left = g_bot_child_value;
                ((Moby *)vars->child)->draw_dist = 0x30;
                if (object->oclass == MOBY_CLASS_BOT) {
                    ((Moby *)vars->child)->scale = ((Moby *)vars->child)->pclass->scale * 1.2f;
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
        vars->turn_scale = DEG(91);
        vars->turn_limit = DEG(30);
        vars->movement_data = state + 0x240;
        vars->path_data = state + 0x2C0;
        vars->turn_step = PER_SEC_SQ(20);
        moby_set_state(object, 1, 0);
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
    if (object->state > 1 && object->behavior != 4) moby_add_id_to_frame_list((int)object);
    if (moby_get_hit(object, 1, 0) ||
        (object->position[2] < vars->initial_height - 10.0f &&
         object->position[2] - 10.0f < vars->floor_height)) {
        if (subtract_integer_with_clamp(g_bot_last_frame - g_level_frame_count_l03) > g_bot_frame_threshold) {
            point.q = 0;
            point.f[2] = 0.5f;
            g_bot_last_frame = g_level_frame_count_l03;
            FastVecAdd(&point, &point, object->position);
            SpawnExplosion(object->position, 0.25f, 0, 5, 5, 5, 10, 20, 0, 1, 0, 0, 0, 20.0f);
            if (object->oclass == MOBY_CLASS_GADGEBOT)
                part_spawn_masked_debris((char *)object, 15, (float *)(state + 0x1B0), 3.0f, 6.0f, 3.0f, 6.0f, 255);
            moby_set_state(object, 4, 1);
            qzero(state + 0x1B0);
            vars->path_index = -1;
            ChooseVisibleGroupTarget(object, first.f, second.f);
            moby_fuse_linked_objects(object, &first, &second, 0, 0);
        }
        object->hit_slot = 255;
    }
    if (object->behavior == 4) g_hud_texture_pair_table_l03.active++;
    if (g_subtitle_history[39].count < 65535 && object->oclass == MOBY_CLASS_BRIDGEBOT && object->state != 1 && moby_find_entity_nearby(object)) {
        if (g_subtitle_history[39].count != 0) {
            if (g_frame_counter - g_subtitle_history[39].last_time > 1080 || g_subtitle_history[39].last_time == 0)
                subtitle_request_voice_line(0x9D0, 0x27);
            else if (g_subtitle_history[39].last_time < g_frame_counter) g_subtitle_history[39].last_time = g_frame_counter;
        } else {
            g_subtitle_history[39].count++;
            if (g_subtitle_history[39].last_time < g_frame_counter) g_subtitle_history[39].last_time = g_frame_counter;
            g_subtitle_history[39].level_mask = (g_subtitle_history[39].level_mask | (1 << g_current_map_index)) | 0x80000000;
        }
    }
    if (g_subtitle_history[128].count < 65535 && object->oclass == MOBY_CLASS_BOT && object->state != 1 && moby_find_nearest_entity_b(object)) {
        if (g_subtitle_history[128].count != 0) {
            if (g_frame_counter - g_subtitle_history[128].last_time > 1080 || g_subtitle_history[128].last_time == 0)
                subtitle_request_voice_line(0xA29, 0x80);
            else if (g_subtitle_history[128].last_time < g_frame_counter) g_subtitle_history[128].last_time = g_frame_counter;
        } else {
            g_subtitle_history[128].count++;
            if (g_subtitle_history[128].last_time < g_frame_counter) g_subtitle_history[128].last_time = g_frame_counter;
            g_subtitle_history[128].level_mask = (g_subtitle_history[128].level_mask | (1 << g_current_map_index)) | 0x80000000;
        }
    }
    if (g_subtitle_history[97].count < 65535 && object->oclass == MOBY_CLASS_BOT_2 && object->state != 1 && moby_find_nearest_pickup_target(object)) {
        if (g_subtitle_history[97].count != 0) {
            if (g_frame_counter - g_subtitle_history[97].last_time > 1080 || g_subtitle_history[97].last_time == 0)
                subtitle_request_voice_line(0xA0A, 0x61);
            else if (g_subtitle_history[97].last_time < g_frame_counter) g_subtitle_history[97].last_time = g_frame_counter;
        } else {
            g_subtitle_history[97].count++;
            if (g_subtitle_history[97].last_time < g_frame_counter) g_subtitle_history[97].last_time = g_frame_counter;
            g_subtitle_history[97].level_mask = (g_subtitle_history[97].level_mask | (1 << g_current_map_index)) | 0x80000000;
        }
    }
    if (object->state != 1 && vec_distance_xy(object->position, g_hero.motion.pos) < 16.0f) {
        g_hud_texture_pair_table_l03.near_player++;
        switch (object->oclass) {
        case MOBY_CLASS_BRIDGEBOT: g_hud_texture_pair_table_l03.near_940++; break;
        case MOBY_CLASS_BOT: g_hud_texture_pair_table_l03.near_93_c++; break;
        case MOBY_CLASS_BOT_2: g_hud_texture_pair_table_l03.near_a59++; break;
        }
    }
    permitted = 1;
    if (g_hero.antenna_flash_request == 0 || object->state == 1 || object->state == 13 || object->behavior == 7)
        permitted = 0;
    else if (vars->command_cooldown) permitted = 0;
    else if (object->behavior == 4 && g_hero.antenna_flash_request != 6) permitted = 0;
    else if (object->behavior == 5 && g_hero.antenna_flash_request != 5) permitted = 0;
    if (!permitted) return;
    switch (g_hero.antenna_flash_request) {
    case 1:
        if (object->behavior == 1) return;
        distance = vec_distance_xy(object->position, g_hero.motion.pos);
        if (distance > g_bot_chase_distance) {
            moby_set_state(object, 3, 1);
            if (object->next_seq == 2) return;
            anim_start_blended(object, 2, math_random_int_below((*(u8 *)(*(u8 **)((u8 *)object->pclass + 0x50) + 0x10))), 10);
        } else {
            moby_set_state(object, 4, 1);
            if (object->next_seq == 0) return;
            anim_start_blended(object, 0, math_random_int_below(object->pclass->seqs[0]->nframes), 10);
        }
        break;
    case 3:
        if (object->behavior == 2 || object->oclass != MOBY_CLASS_GADGEBOT) return;
        vars->target = moby_find_nearest_tilt_target(object);
        if (vars->target) {
            moby_set_state(object, 9, 2);
            if (object->next_seq != 3)
                anim_start_blended(object, 3, math_random_int_below((*(u8 *)(*(u8 **)((u8 *)object->pclass + 0x54) + 0x10))), 10);
        } else {
            moby_set_state(object, 11, 2);
            if (object->next_seq != 0)
                anim_start_blended(object, 0, math_random_int_below(object->pclass->seqs[0]->nframes), 10);
        }
        break;
    case 2:
        if (object->behavior != 0) {
            moby_set_state(object, 2, 0);
            if (object->next_seq) anim_start_blended(object, 0, math_random_int_below(object->pclass->seqs[0]->nframes), 10);
            vars->tilt_timer = math_random_int_range(60, 120);
            vars->tilt_pitch = 0;
            vars->tilt_yaw = 0;
        }
        break;
    case 4:
        if (object->oclass != MOBY_CLASS_GADGEBOT) return;
        vars->command_cooldown = 30;
        if (object->behavior != 3) {
            vars->target = moby_find_nearest_entity_a(object);
            if (!vars->target) return;
            moby_compute_point_ahead_unit(vars->target, &point);
            if (route_check_points(vars->area_id, object->position, &point)) {
                qcopy(state + 0x340, &point);
                moby_set_state(object, 12, 3);
                if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
            } else vars->target = 0;
        } else if (object->state != 13) {
            moby_set_state(object, 4, 1);
            if (object->next_seq != 0) anim_start_blended(object, 0, 0, 10);
        }
        break;
    case 6:
        if (object->oclass != MOBY_CLASS_BRIDGEBOT) return;
        vars->command_cooldown = 30;
        if (object->behavior != 4) {
            vars->target = moby_find_entity_nearby(object);
            if (!vars->target) return;
            moby_set_state(object, 14, 4);
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
            moby_compute_opposite_points(vars->target, &point, &first);
            if (route_check_points(vars->area_id, object->position, &point))
                qcopy(state + 0x340, &point);
            else qcopy(state + 0x340, &first);
        } else if (object->state == 14) {
            moby_set_state(object, 4, 1);
            if (object->next_seq) anim_start_blended(object, 0, 0, 20);
        } else if (object->state == 16 && !group_is_state_word_matching(object)) moby_place_held_object(object);
        break;
    case 5:
        if (object->oclass != MOBY_CLASS_BOT) return;
        if (object->behavior != 5) {
            vars->target = moby_find_nearest_entity_b(object);
            if (!vars->target) return;
            moby_set_state(object, 18, 5);
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
            vars->command_cooldown = 30;
            mat_compute_side_step_offset(vars->target, object->position, state + 0x340);
            return;
        }
        if (object->state != 19) {
            moby_set_flag_bit(vars->target, 0);
            vars->target = 0; vars->command_cooldown = 30;
            moby_set_state(object, 4, 1);
            if (object->next_seq) anim_start_blended(object, 0, 0, 20);
        }
        break;
    case 7:
        if (object->oclass != MOBY_CLASS_BOT_2) return;
        if (object->behavior != 6) {
            vars->target = moby_find_nearest_pickup_target(object);
            if (!vars->target) return;
            moby_set_state(object, 20, 6);
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
            target = vars->target; vars->command_cooldown = 30;
            switch (target->oclass) {
            case MOBY_CLASS_TIMED_STATE_EFFECT: moby_compute_point_ahead(target, state + 0x340); break;
            case MOBY_CLASS_SWING: moby_compute_point_ahead_scaled(target, state + 0x340); break;
            }
        } else if (object->state != 21) {
            moby_set_flag_bit(vars->target, 0);
            vars->target = 0; vars->command_cooldown = 30;
            moby_set_state(object, 4, 1);
            if (object->next_seq) anim_start_blended(object, 0, 0, 20);
        }
        break;
    case 8:
        if (object->oclass == MOBY_CLASS_GADGEBOT) {
            if (object->behavior != 1) moby_set_state(object, 4, 1);
        } else moby_set_state(object, 6, 1);
        break;
    }
}
