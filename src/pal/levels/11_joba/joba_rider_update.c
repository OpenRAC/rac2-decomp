#include "names.h"
#include "moby_classes.h"
/* joba_rider_update_pal, the PAL copy of joba_rider_update: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename part_spawn_explosion_with_sparks becomes part_spawn_explosion_with_sparks_pal; rename moby_apply_damage_to_object becomes moby_apply_damage_to_object_pal; rename part_spawn_spinning_pairs_l04 becomes part_spawn_spinning_pairs_l04_pal; rename gfx_start_color_fade becomes gfx_start_color_fade_pal; rename SetDeathBits becomes SetDeathBits_pal. */
#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pvars/joba_tribesman.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "pal_frames.h"

extern int g_active_rider_count;
extern int g_enemy_spawn_enabled __attribute__((sda));
extern int g_level_frame_count_l11 __attribute__((sda));
extern Moby *g_moby_pool_start_l11;
extern int g_moby_group_count_l11;
extern unsigned short *g_moby_group_lists_l11[];
extern CameraSystem g_camera_l11;
extern char g_str_rider_debug_index[], g_str_debug_rider[];
extern void STUB_printf(const char *, ...);
extern void anim_start_blended_pal(void *, int, int, int);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void part_spawn_spinning_pairs_l04_pal(void *, int);
extern void gfx_start_color_fade_pal(Moby *, char *);
extern void tribesman_alert_group(void *);
extern void SetDeathBits_pal(void *, int, int);

/* A group's ID list entry names an object; bit 15 only marks the list's last entry. */
static inline int group_entry_id(unsigned short *entry)
{
    return *entry & 0x7fff;
}

static inline char *moby_at(int id)
{
    return &g_moby_pool_start_l11[id];
}

static inline signed char moby_state(Moby *moby)
{
    return (signed char)moby->state;
}

static inline short moby_class(Moby *moby)
{
    return moby->oclass;
}

static inline char *moby_vars(Moby *moby)
{
    return moby->pvars;
}

static inline int rider_kind(char *moby)
{
    return *(int *)((u8 *)(moby_vars(moby)) + 0x540);
}

/* Initializes the rider, maintains its linked objects and handles damage/removal. */
int joba_rider_update_pal(Moby *moby)
{
    Vec4 hit_position;
    JobaTribesmanVars *state = moby->pvars;
    JobaTribesmanVars *other_pvars;
    int route_node_count, kind, hit_result;
    float angle, ground_height;

    if (moby->state == 0) {
        moby->update_dist = 0x80;
        ++g_active_rider_count;
        state->blocks.move = &state->move.radius;
        moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        state->ride_height = 0;
        state->start_path_count = 0;
        state->route_point = 0;
        state->info.look_range = FloatToInt(20.0f);
        state->info.look_height = FloatToInt(14.0f);
        if (state->has_route != 0) {
            route_node_count = path_build_route_nodes(moby, state->route, state->route_nodes, 16);
            state->node_index = route_node_count;
            STUB_printf(g_str_rider_debug_index, route_node_count);
        }
        angle = state->angle_298;
        if (angle == 0.0f) {
            state->angle_298 = DEG(1) * math_random_signed_float_range(15.0f, 25.0f);
        } else {
            state->angle_298 = angle * DEG(1);
        }
        if (math_random_int_below(2) == 1) {
            moby->flags |= MOBY_MIRRORED;
            moby_switch(moby, 1);
        }
        state->reaction.state = 0x24;
        state->reaction.behavior = 4;
        state->reaction.small_anim = 0x16;
        state->reaction.big_anim = 0x13;
        state->reaction.death_anim = 0x14;
        state->reaction.speed = 0.24000001f;
        state->reaction.rise_speed = 0.15f;
        state->reaction.gravity = 0.008f;
        state->reaction.fall_gravity = 0.014f;
        state->reaction.drag = 0.006f;
        state->reaction.small_top_time = 5;
        state->reaction.small_land_time = 10;
        state->reaction.big_top_time = 8;
        state->reaction.big_land_time = 15;
        state->reaction.death_top_time = 6;
        state->reaction.death_land_time = 11;
        state->reaction.special_damage = 0.5f;
        state->reaction.small_hit = 0.18f;
        state->reaction.radius = 0.75f;
        state->reaction.height = 0.75f;
        state->reaction.bounce = 0.0f;
        if (state->reaction_area != -1) state->reaction.area_path = state->reaction_area;
        state->move.body_turns[0] = &state->joint4_turn;
        state->move.arrive_distance = 0.25f;
        state->move.radius = 0.75f;
        state->move.clearance = 0.75f;
        state->move.max_step_up = 0.6f;
        state->move.max_step_down = 0.6f;
        if (state->area != -1) state->move.area_path = state->area;
        state->move.max_slope = DEG(89);
        state->move.walk_angle = DEG(85);
        state->move.gravity = 0.002f;
        moby_set_controller_speed_limits(moby, 0.0022f, PAL_SPEED(PER_SEC(2.75f)),
                     PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        state->touch_damage = (float)state->info.damage;
        state->info.weight = 3;
        state->info.is_living = 1;
        state->info.aim_height = 0.75f;
        state->info.morph = 1;
        if (state->can_attack != 0) {
            Moby *mount;
            moby_set_state(moby, JOBA_TRIBESMAN_SITS, JOBA_TRIBESMAN_RIDES);
            if (state->linked_moby != -1) {
                mount = &g_moby_pool_start_l11[state->linked_moby];
                state->mount = mount;
                qcopy(moby->position, mount->position);
                qcopy(moby->rot, mount->rot);
                moby->collision = 0;
                moby->flags &= ~(MOBY_IS_TARGET | MOBY_TAKES_HITS);
                *(char **)((u8 *)state->mount->pvars + 0x27c) = (char *)moby;
                state->child_280 = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_OBJECT);
                if ((void *)state->child_280 == 0) return 1;
                state->child_280->update_dist = moby->update_dist;
                state->child_280->in_view = 0;
                refresh_moby_spatial_bounds(state->child_280);
                {
                    Moby *child = state->child_280;
                    qcopy(child->position, moby->position);
                    child->position[2] += 0.75f;
                }
                state->child_278 = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_PART);
                if ((void *)state->child_278 == 0) return 1;
                state->child_278->update_dist = moby->update_dist;
                state->child_278->draw_dist = (unsigned short)moby->draw_dist;
                state->child_278->in_view = 1;
                ((Moby *)state->child_278)->light = moby->light;
                refresh_moby_spatial_bounds(state->child_278);
                moby_copy_joint_transform_to_object(moby, state->child_278, 1, 0);
                state->damage_taken = 0;
            } else {
                STUB_printf(g_str_debug_rider);
                --g_active_rider_count;
                state->can_attack = 0;
                moby_set_state(moby, 4, JOBA_TRIBESMAN_IS_CALM);
                return 1;
            }
        } else {
            moby_set_state(moby, 4, JOBA_TRIBESMAN_IS_CALM);
            if (moby->next_seq != 0x24) anim_start_blended_pal(moby, 0x24, 0, 0);
            kind = state->seat;
            if (kind == 1) {
                state->target = &g_moby_pool_start_l11[state->linked_moby_2];
                moby_set_state(moby, JOBA_TRIBESMAN_TALKS, JOBA_TRIBESMAN_IS_CALM);
                if (moby->next_seq != 0x1c) anim_start_blended_pal(moby, 0x1c, 0, 0);
            } else if (kind == 2) {
                state->target = &g_moby_pool_start_l11[state->linked_moby_2];
                moby_set_state(moby, JOBA_TRIBESMAN_TALKS, JOBA_TRIBESMAN_IS_CALM);
                if (moby->next_seq != 0x1e) anim_start_blended_pal(moby, 0x1e, 5, 0);
            } else if (kind == 3) {
                unsigned short *ids;
                Moby *candidate;
                ids = g_moby_group_lists_l11[moby->group];
                for (;;) {
                    candidate = moby_at(group_entry_id(ids));
                    if (moby_state(candidate) >= 0 && moby_class(candidate) == MOBY_CLASS_JOBA_TRIBESMAN &&
                        rider_kind(candidate) == 1) {
                        state->target = candidate;
                        break;
                    }
                    if (*(short *)ids < 0) break;
                    ++ids;
                }
                moby_set_state(moby, JOBA_TRIBESMAN_TALKS, JOBA_TRIBESMAN_IS_CALM);
                if (moby->next_seq != 0x1e) anim_start_blended_pal(moby, 0x1e, 0, 0);
            } else if (state->enter_path != -1) {
                moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH, JOBA_TRIBESMAN_IS_CALM);
                if (moby->next_seq != 0x10) anim_start_blended_pal(moby, 0x10, 0, 0);
                if (state->is_jumping != 0) moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH_ALERT, JOBA_TRIBESMAN_IS_CALM);
            }
            state->child_29C = CreateMoby(MOBY_CLASS_TRIBESMAN_HELD_OBJECT);
            if ((void *)state->child_29C == 0) return 1;
            state->child_29C->update_dist = moby->update_dist;
            state->child_29C->draw_dist = (unsigned short)moby->draw_dist;
            state->child_29C->in_view = 1;
            ((Moby *)state->child_29C)->light = moby->light;
            refresh_moby_spatial_bounds(state->child_29C);
            state->child_29C->collision = 0;
            moby_copy_joint_transform_to_object(moby, state->child_29C, 3, 0);
        }
        if (state->linked_moby != -1 && (void *)state->child_278 == 0) {
            state->child_278 = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_PART);
            if ((void *)state->child_278 == 0) return 1;
            state->child_278->update_dist = moby->update_dist;
            state->child_278->draw_dist = (unsigned short)moby->draw_dist;
            state->child_278->in_view = 1;
            ((Moby *)state->child_278)->light = moby->light;
            refresh_moby_spatial_bounds(state->child_278);
            moby_copy_joint_transform_to_object(moby, state->child_278, 1, 0);
            state->damage_taken = 0;
        }
        qcopy(state->goal, moby->position);
        state->unk_120 = 1.0f;
        state->effect_size = 8.0f;
        state->unk_130 = 10.0f;
    }
    if (moby->in_view != 0 && fast_vec_dist(moby->position, g_camera_l11.pos) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 0x16;
    }
    if (state->info.morph == 2) {
        if ((void *)state->child_29C != 0) {
            DeleteMoby(state->child_29C);
            state->child_29C = 0;
        }
        if ((void *)state->child_278 != 0) {
            DeleteMoby(state->child_278);
            state->child_278 = 0;
        }
        if ((void *)state->child_280 != 0) {
            DeleteMoby(state->child_280);
            state->child_280 = 0;
        }
        if (moby->command == 1) {
            Moby *damaged = &g_moby_pool_start_l11[state->linked_moby_3];
            if (damaged->state != 5) {
                damaged->state = 4;
                anim_start_blended_pal(damaged, 0, 0, 4);
                damaged->anim_speed = 1.0f;
                moby->anim_speed = 1.0f;
                moby->command = 0;
            }
        }
        return 1;
    }
    if ((void *)state->child_29C != 0) moby_copy_joint_transform_to_object(moby, state->child_29C, 3, 0);
    if (state->info.health <= 1.0f) {
        if ((void *)state->child_29C != 0) {
            part_spawn_explosion_with_sparks_pal(moby, state->child_29C->position, -1, 0.5f, 3.0f);
            DeleteMoby(state->child_29C);
            state->child_29C = 0;
        }
        state->damage_taken = 0;
    }
    hit_result = moby_apply_damage_to_object_pal(moby, &state->reaction.fade.timer, state->damage_taken);
    if (hit_result != 0) {
        Moby *attacker = state->info.attacker;
        if (attacker != 0) {
            kind = attacker->oclass;
            if (kind != MOBY_CLASS_WRENCH && kind != MOBY_CLASS_SHOT_2 && kind != MOBY_CLASS_THROWN_PROJECTILE && kind != MOBY_CLASS_HERO_LIGHTNING_BURST && kind != MOBY_CLASS_JOBIAN_SAUR_BEAST && kind != 0)
                g_enemy_spawn_enabled = 0;
        }
        if (moby->command == 1 && hit_result != 1) {
            Moby *damaged = &g_moby_pool_start_l11[state->linked_moby_3];
            if (damaged->state != 5) {
                damaged->state = 4;
                anim_start_blended_pal(damaged, 0, 0, 4);
                damaged->anim_speed = 1.0f;
                moby->anim_speed = 1.0f;
                moby->command = 0;
            }
        }
        if (moby->anim_speed != 1.0f) moby->anim_speed = 1.0f;
        if (state->damage_taken != 0) {
            moby_transform_joint_to_world(moby, 3, &hit_position);
            part_spawn_spinning_pairs_l04_pal(&hit_position, 8);
        }
        if (hit_result == 5) {
            state->reaction.spin[1] = PAL_SPEED(PER_SEC(DEG(2880)));
            state->reaction.spin[0] = 0.0f;
            if ((void *)state->child_29C != 0) {
                part_spawn_explosion_with_sparks_pal(moby, state->child_29C->position, -1, 0.5f, 3.0f);
                DeleteMoby(state->child_29C);
                state->child_29C = 0;
            }
        }
        state->damage_taken = 0;
        state->fade.color[0] = 0xd2;
        gfx_start_color_fade_pal(moby, &state->fade);
        if (moby->behavior != JOBA_TRIBESMAN_FIGHTS) tribesman_alert_group(moby);
        if ((unsigned int)(hit_result - 4) < 2 && g_moby_group_count_l11 >= moby->group &&
            moby_count_group_not_in_state(moby->group, -1) >= 2) {
            unsigned short *ids;
            unsigned short id;
            ids = g_moby_group_lists_l11[moby->group];
            do {
                Moby *candidate;
                id = *ids;
                candidate = &g_moby_pool_start_l11[id & 0x7fff];
                if (candidate->oclass == MOBY_CLASS_JOBA_TRIBESMAN && ((JobaTribesmanVars *)candidate->pvars)->mood == 0) {
                    ((JobaTribesmanVars *)candidate->pvars)->mood = 1;
                    break;
                }
                ++ids;
            } while ((short)id >= 0);
        }
    }
    if ((void *)state->child_278 != 0 && state->linked_moby != -1)
        moby_copy_joint_transform_to_object(moby, state->child_278, 1, 0);
    state->zone = hero_check_distance_zones(moby, (int *)(&state->zone_target), state->zone_distance,
                                    state->zone_distance_2, 0, state->near_distance, state->far_distance);
    if (moby->behavior != JOBA_TRIBESMAN_WAS_HIT && moby->state != 0x25) {
        float ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        float drop = PAL_SPEED(0.31333333f);
        float height = moby->position[2] - drop;
        moby->position[2] = height;
        if (height < ground) moby->position[2] = ground;
    }
    ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
    if (moby->position[2] - ground_height > 20.0f && ground_height < moby->position[2] && moby->behavior != JOBA_TRIBESMAN_RIDES) {
        moby_set_state(moby, 0x25, 9);
        if (moby->next_seq != 0x23) anim_start_blended_pal(moby, 0x23, 0, PAL_FRAMES(10));
    }
    if (moby->position[2] < 75.0f && g_level_frame_count_l11 >= 6) {
        SetDeathBits_pal(moby, 0, 3);
        if (g_moby_group_count_l11 >= moby->group && moby_count_group_not_in_state(moby->group, -1) >= 2) {
            unsigned short *ids;
            unsigned short id;
            ids = g_moby_group_lists_l11[moby->group];
            do {
                Moby *member;
                id = *ids;
                member = &g_moby_pool_start_l11[id & 0x7fff];
                other_pvars = member->pvars;
                if (other_pvars->mood == 0) {
                    other_pvars->mood = 1;
                    break;
                }
                ++ids;
            } while ((short)id >= 0);
        }
        if ((void *)state->child_29C != 0) {
            part_spawn_explosion_with_sparks_pal(moby, state->child_29C->position, -1, 0.5f, 3.0f);
            DeleteMoby(state->child_29C);
            state->child_29C = 0;
        }
        --g_active_rider_count;
        return 1;
    }
    return 0;
}
