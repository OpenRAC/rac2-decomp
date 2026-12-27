#include "common.h"
#include "moby_classes.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/joba_tribesman.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/hero.h"

extern int g_active_rider_count;
extern int g_enemy_spawn_enabled __attribute__((sda));
extern int g_level_frame_count_l11 __attribute__((sda));
extern Moby *g_moby_pool_start_l11;
extern int g_moby_group_count_l11;
extern unsigned short *g_moby_group_lists_l11[];
extern CameraSystem g_camera_l11;
extern char g_str_rider_debug_index[], g_str_debug_rider[];
extern void STUB_printf(const char *, ...);
extern void tribesman_alert_group(void *);

/* A group's ID list entry names an object; bit 15 only marks the list's last entry. */
static inline int group_entry_id(unsigned short *entry)
{
    return *entry & 0x7fff;
}

/* Returns the moby at the given index in the level's moby table, whose entries are 0x100 bytes
   each. */
static inline char *moby_at(int id)
{
    return &g_moby_pool_start_l11[id];
}

/* Returns a moby's state byte, read as signed so that values from 0x80 up come out negative. */
static inline signed char moby_state(Moby *moby)
{
    return (signed char)moby->state;
}

/* Returns a moby's class number. */
static inline short moby_class(Moby *moby)
{
    return moby->oclass;
}

/* Returns a moby's pvars, its private data block. */
static inline char *moby_vars(Moby *moby)
{
    return moby->pvars;
}

/* Returns the role word in a tribesman's pvars: 1, 2 or 3 pick its part in the group's idle
   routine, where a 3 looks for a partner with role 1. */
static inline int rider_kind(char *moby)
{
    return *(int *)((u8 *)(moby_vars(moby)) + 0x540);
}

/* Initializes the rider, maintains its linked objects and handles damage/removal. */
/* Updates one Joba rider. On its first frame it sets up its fighting stats, mount and helper objects; every frame after it takes hits, calls its tribe to the fight, falls when it leaves the ground, and removes itself when it dies. */
int joba_rider_update(Moby *moby)
{
    Vec4 hit_position;
    JobaTribesmanVars *pvars = moby->pvars;
    JobaTribesmanVars *other_pvars;
    int route_node_count, kind, hit_result;
    float angle, ground_height;

    if (moby->state == 0) {
        moby->update_dist = 0x80;
        ++g_active_rider_count;
        pvars->blocks.move = &pvars->move.radius;
        moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        pvars->ride_height = 0;
        pvars->start_path_count = 0;
        pvars->route_point = 0;
        pvars->info.look_range = FloatToInt(20.0f);
        pvars->info.look_height = FloatToInt(14.0f);
        if (pvars->has_route != 0) {
            route_node_count = path_build_route_nodes(moby, pvars->route, pvars->route_nodes, 16);
            pvars->node_index = route_node_count;
            STUB_printf(g_str_rider_debug_index, route_node_count);
        }
        angle = pvars->angle_298;
        if (angle == 0.0f) {
            pvars->angle_298 = DEG(1) * math_random_signed_float_range(15.0f, 25.0f);
        } else {
            pvars->angle_298 = angle * DEG(1);
        }
        if (math_random_int_below(2) == 1) {
            moby->flags |= MOBY_MIRRORED;
            moby_switch(moby, 1);
        }
        pvars->reaction.state = 0x24;
        pvars->reaction.behavior = 4;
        pvars->reaction.small_anim = 0x16;
        pvars->reaction.big_anim = 0x13;
        pvars->reaction.death_anim = 0x14;
        pvars->reaction.speed = PER_SEC(12);
        pvars->reaction.rise_speed = 0.125f;
        pvars->reaction.gravity = PER_SEC_SQ(20);
        pvars->reaction.fall_gravity = PER_SEC_SQ(35);
        pvars->reaction.drag = PER_SEC_SQ(15);
        pvars->reaction.small_top_time = 5;
        pvars->reaction.small_land_time = 10;
        pvars->reaction.big_top_time = 8;
        pvars->reaction.big_land_time = 15;
        pvars->reaction.death_top_time = 6;
        pvars->reaction.death_land_time = 11;
        pvars->reaction.special_damage = 0.5f;
        pvars->reaction.small_hit = 0.18f;
        pvars->reaction.radius = 0.75f;
        pvars->reaction.height = 0.75f;
        pvars->reaction.bounce = 0.0f;
        if (pvars->reaction_area != -1) pvars->reaction.area_path = pvars->reaction_area;
        pvars->move.body_turns[0] = &pvars->joint4_turn;
        pvars->move.arrive_distance = 0.25f;
        pvars->move.radius = 0.75f;
        pvars->move.clearance = 0.75f;
        pvars->move.max_step_up = 0.6f;
        pvars->move.max_step_down = 0.6f;
        if (pvars->area != -1) pvars->move.area_path = pvars->area;
        pvars->move.max_slope = DEG(89);
        pvars->move.walk_angle = DEG(85);
        pvars->move.gravity = PER_SEC_SQ(5);
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(5.5f), PER_SEC(2.75f),
                     DEG_PER_SEC(4), PER_SEC(DEG(360)));
        pvars->touch_damage = (float)pvars->info.damage;
        pvars->info.weight = 3;
        pvars->info.is_living = 1;
        pvars->info.aim_height = 0.75f;
        pvars->info.morph = 1;
        if (pvars->can_attack != 0) {
            Moby *mount;
            moby_set_state(moby, JOBA_TRIBESMAN_SITS, JOBA_TRIBESMAN_RIDES);
            if (pvars->linked_moby != -1) {
                mount = &g_moby_pool_start_l11[pvars->linked_moby];
                pvars->mount = mount;
                qcopy(moby->position, mount->position);
                qcopy(moby->rot, mount->rot);
                moby->collision = 0;
                moby->flags &= ~(MOBY_IS_TARGET | MOBY_TAKES_HITS);
                *(char **)((u8 *)pvars->mount->pvars + 0x27c) = (char *)moby;
                pvars->child_280 = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_OBJECT);
                if ((void *)pvars->child_280 == 0) return 1;
                pvars->child_280->update_dist = moby->update_dist;
                pvars->child_280->in_view = 0;
                refresh_moby_spatial_bounds(pvars->child_280);
                {
                    Moby *child = pvars->child_280;
                    qcopy(child->position, moby->position);
                    child->position[2] += 0.75f;
                }
                pvars->child_278 = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_PART);
                if ((void *)pvars->child_278 == 0) return 1;
                pvars->child_278->update_dist = moby->update_dist;
                pvars->child_278->draw_dist = (unsigned short)moby->draw_dist;
                pvars->child_278->in_view = 1;
                ((Moby *)pvars->child_278)->light = moby->light;
                refresh_moby_spatial_bounds(pvars->child_278);
                moby_copy_joint_transform_to_object(moby, pvars->child_278, 1, 0);
                pvars->damage_taken = 0;
            } else {
                STUB_printf(g_str_debug_rider);
                --g_active_rider_count;
                pvars->can_attack = 0;
                moby_set_state(moby, 4, JOBA_TRIBESMAN_IS_CALM);
                return 1;
            }
        } else {
            moby_set_state(moby, 4, JOBA_TRIBESMAN_IS_CALM);
            if (moby->next_seq != 0x24) anim_start_blended(moby, 0x24, 0, 0);
            kind = pvars->seat;
            if (kind == 1) {
                pvars->target = &g_moby_pool_start_l11[pvars->linked_moby_2];
                moby_set_state(moby, JOBA_TRIBESMAN_TALKS, JOBA_TRIBESMAN_IS_CALM);
                if (moby->next_seq != 0x1c) anim_start_blended(moby, 0x1c, 0, 0);
            } else if (kind == 2) {
                pvars->target = &g_moby_pool_start_l11[pvars->linked_moby_2];
                moby_set_state(moby, JOBA_TRIBESMAN_TALKS, JOBA_TRIBESMAN_IS_CALM);
                if (moby->next_seq != 0x1e) anim_start_blended(moby, 0x1e, 5, 0);
            } else if (kind == 3) {
                unsigned short *ids;
                Moby *candidate;
                ids = g_moby_group_lists_l11[moby->group];
                for (;;) {
                    candidate = moby_at(group_entry_id(ids));
                    if (moby_state(candidate) >= 0 && moby_class(candidate) == MOBY_CLASS_JOBA_TRIBESMAN &&
                        rider_kind(candidate) == 1) {
                        pvars->target = candidate;
                        break;
                    }
                    if (*(short *)ids < 0) break;
                    ++ids;
                }
                moby_set_state(moby, JOBA_TRIBESMAN_TALKS, JOBA_TRIBESMAN_IS_CALM);
                if (moby->next_seq != 0x1e) anim_start_blended(moby, 0x1e, 0, 0);
            } else if (pvars->enter_path != -1) {
                moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH, JOBA_TRIBESMAN_IS_CALM);
                if (moby->next_seq != 0x10) anim_start_blended(moby, 0x10, 0, 0);
                if (pvars->is_jumping != 0) moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH_ALERT, JOBA_TRIBESMAN_IS_CALM);
            }
            pvars->child_29C = CreateMoby(MOBY_CLASS_TRIBESMAN_HELD_OBJECT);
            if ((void *)pvars->child_29C == 0) return 1;
            pvars->child_29C->update_dist = moby->update_dist;
            pvars->child_29C->draw_dist = (unsigned short)moby->draw_dist;
            pvars->child_29C->in_view = 1;
            ((Moby *)pvars->child_29C)->light = moby->light;
            refresh_moby_spatial_bounds(pvars->child_29C);
            pvars->child_29C->collision = 0;
            moby_copy_joint_transform_to_object(moby, pvars->child_29C, 3, 0);
        }
        if (pvars->linked_moby != -1 && (void *)pvars->child_278 == 0) {
            pvars->child_278 = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_PART);
            if ((void *)pvars->child_278 == 0) return 1;
            pvars->child_278->update_dist = moby->update_dist;
            pvars->child_278->draw_dist = (unsigned short)moby->draw_dist;
            pvars->child_278->in_view = 1;
            ((Moby *)pvars->child_278)->light = moby->light;
            refresh_moby_spatial_bounds(pvars->child_278);
            moby_copy_joint_transform_to_object(moby, pvars->child_278, 1, 0);
            pvars->damage_taken = 0;
        }
        qcopy(pvars->goal, moby->position);
        pvars->unk_120 = 1.0f;
        pvars->effect_size = 8.0f;
        pvars->unk_130 = 10.0f;
    }
    if (moby->in_view != 0 && fast_vec_dist(moby->position, g_camera_l11.pos) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 0x16;
    }
    if (pvars->info.morph == 2) {
        if ((void *)pvars->child_29C != 0) {
            DeleteMoby(pvars->child_29C);
            pvars->child_29C = 0;
        }
        if ((void *)pvars->child_278 != 0) {
            DeleteMoby(pvars->child_278);
            pvars->child_278 = 0;
        }
        if ((void *)pvars->child_280 != 0) {
            DeleteMoby(pvars->child_280);
            pvars->child_280 = 0;
        }
        if (moby->command == 1) {
            Moby *damaged = &g_moby_pool_start_l11[pvars->linked_moby_3];
            if (damaged->state != 5) {
                damaged->state = 4;
                anim_start_blended(damaged, 0, 0, 5);
                damaged->anim_speed = 1.0f;
                moby->anim_speed = 1.0f;
                moby->command = 0;
            }
        }
        return 1;
    }
    if ((void *)pvars->child_29C != 0) moby_copy_joint_transform_to_object(moby, pvars->child_29C, 3, 0);
    if (pvars->info.health <= 1.0f) {
        if ((void *)pvars->child_29C != 0) {
            part_spawn_explosion_with_sparks(moby, pvars->child_29C->position, -1, 0.5f, 3.0f);
            DeleteMoby(pvars->child_29C);
            pvars->child_29C = 0;
        }
        pvars->damage_taken = 0;
    }
    hit_result = moby_apply_damage_to_object(moby, &pvars->reaction.fade.timer, pvars->damage_taken);
    if (hit_result != 0) {
        Moby *attacker = pvars->info.attacker;
        if (attacker != 0) {
            kind = attacker->oclass;
            if (kind != MOBY_CLASS_WRENCH && kind != MOBY_CLASS_SHOT_2 && kind != MOBY_CLASS_THROWN_PROJECTILE && kind != MOBY_CLASS_HERO_LIGHTNING_BURST && kind != MOBY_CLASS_JOBIAN_SAUR_BEAST && kind != 0)
                g_enemy_spawn_enabled = 0;
        }
        if (moby->command == 1 && hit_result != 1) {
            Moby *damaged = &g_moby_pool_start_l11[pvars->linked_moby_3];
            if (damaged->state != 5) {
                damaged->state = 4;
                anim_start_blended(damaged, 0, 0, 5);
                damaged->anim_speed = 1.0f;
                moby->anim_speed = 1.0f;
                moby->command = 0;
            }
        }
        if (moby->anim_speed != 1.0f) moby->anim_speed = 1.0f;
        if (pvars->damage_taken != 0) {
            moby_transform_joint_to_world(moby, 3, &hit_position);
            part_spawn_spinning_pairs_l04(&hit_position, 8);
        }
        if (hit_result == 5) {
            pvars->reaction.spin[1] = PER_SEC(DEG(2880));
            pvars->reaction.spin[0] = 0.0f;
            if ((void *)pvars->child_29C != 0) {
                part_spawn_explosion_with_sparks(moby, pvars->child_29C->position, -1, 0.5f, 3.0f);
                DeleteMoby(pvars->child_29C);
                pvars->child_29C = 0;
            }
        }
        pvars->damage_taken = 0;
        pvars->fade.color[0] = 0xd2;
        gfx_start_color_fade(moby, &pvars->fade);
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
    if ((void *)pvars->child_278 != 0 && pvars->linked_moby != -1)
        moby_copy_joint_transform_to_object(moby, pvars->child_278, 1, 0);
    pvars->zone = hero_check_distance_zones(moby, (int *)(&pvars->zone_target), pvars->zone_distance,
                                    pvars->zone_distance_2, 0, pvars->near_distance, pvars->far_distance);
    if (moby->behavior != JOBA_TRIBESMAN_WAS_HIT && moby->state != 0x25) {
        float ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        float drop = 0.31333333f;
        float height = moby->position[2] - drop;
        moby->position[2] = height;
        if (height < ground) moby->position[2] = ground;
    }
    ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
    if (moby->position[2] - ground_height > 20.0f && ground_height < moby->position[2] && moby->behavior != JOBA_TRIBESMAN_RIDES) {
        moby_set_state(moby, 0x25, 9);
        if (moby->next_seq != 0x23) anim_start_blended(moby, 0x23, 0, 10);
    }
    if (moby->position[2] < 75.0f && g_level_frame_count_l11 >= 6) {
        SetDeathBits(moby, 0, 3);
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
        if ((void *)pvars->child_29C != 0) {
            part_spawn_explosion_with_sparks(moby, pvars->child_29C->position, -1, 0.5f, 3.0f);
            DeleteMoby(pvars->child_29C);
            pvars->child_29C = 0;
        }
        --g_active_rider_count;
        return 1;
    }
    return 0;
}
