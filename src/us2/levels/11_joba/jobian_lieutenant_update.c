#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"

/* jobian_lieutenant_update_us2, the USA v2.00 copy of jobian_lieutenant_update: the same C, where the first pass counts
   the object only while g_level_event_state is clear, attacker class 0xED8 also leaves g_enemy_spawn_enabled alone, and
   the loop pointer `ids` is declared in its own block; SetDeathBits becomes SetDeathBits_us2. */
#include "moby_classes.h"
#include "pvars/tribe_fighter.h"
#include "structs/moby.h"

extern void *g_moby_group_lists_l11[];

/* Reached with `lw $a2,0x462C($gp)`, so this unit is built -G8. */
extern Moby *g_moby_pool_start_l11;

extern s32 g_active_rider_count;
extern s32 g_level_event_state;
extern void STUB_printf(void *, ...);
extern char g_str_jobian_lieutenant_debug[];
/* Void: no direct call reads $v0, and a void definition matches every place. */

extern char g_str_debug_lieutenant[];
extern CameraSystem g_camera_l11;
extern s32 g_enemy_spawn_enabled, g_moby_group_count_l11, g_level_frame_count_l11;
extern void part_spawn_explosion_with_sparks(void *, void *, f32, f32, s32);
extern void part_spawn_paired_sparks_l11(void *, s32);
extern void MarkGroupClassCF5CF6Members(void *);
extern s32 hero_check_distance_zones(void *, void *, s32, s32, f32, f32, s32);
extern void SetDeathBits_us2(void *, s32, s32);

/* Initializes linked objects, updates damage, and releases children on removal. */
s32 jobian_lieutenant_update_us2(Moby *object) {
    f32 vectors[16];
    s32 damage;
    TribeFighterVars *data = object->pvars;
    if (object->state == 0) {
        object->update_dist = 0x80;
        if (g_level_event_state == 0) g_active_rider_count++;
        data->unk_5B0 = 0;
        data->blocks.move = &data->move.radius;
        object->position[2] = coll_probe_ground_height_below(object->position, 0, 0.5f);
        data->ride_height = 0;
        data->bump_count = 0;
        data->route_point = 0;
        data->info.look_range = FloatToInt(20.0f);
        data->info.look_height = FloatToInt(14.0f);
        if (data->has_route) {
            data->collision = path_build_route_nodes(object, data->route_goal, data->route_nodes, 16);
            STUB_printf(g_str_jobian_lieutenant_debug, data->collision);
        }
        if (data->margin == 0.0f)
            data->margin = math_random_signed_float_range(15.0f, 25.0f) * DEG(1);
        else
            data->margin *= DEG(1);
        if (math_random_int_below(2) == 1) {
            object->flags |= MOBY_MIRRORED;
            moby_switch(object, 1);
        }
        data->reaction.state = 31;
        data->reaction.behavior = 4;
        data->reaction.big_anim = 7;
        data->reaction.small_anim = 6;
        data->reaction.death_anim = 8;
        data->reaction.speed = PER_SEC(12);
        data->reaction.rise_speed = 0.125f;
        data->reaction.gravity = PER_SEC_SQ(20);
        data->reaction.fall_gravity = PER_SEC_SQ(35);
        data->reaction.drag = PER_SEC_SQ(15);
        data->reaction.radius = 0.75f;
        data->reaction.height = 0.75f;
        data->reaction.bounce = 0;
        data->reaction.small_top_time = 5;
        data->reaction.small_land_time = 10;
        data->reaction.big_top_time = 8;
        data->reaction.big_land_time = 15;
        data->reaction.death_top_time = 6;
        data->reaction.death_land_time = 11;
        data->reaction.special_damage = 0.5f;
        data->reaction.small_hit = 0.18f;
        if (data->reaction_path != -1)
            data->reaction.area_path = data->reaction_path;
        data->move.body_turns[0] = &data->joint4_turn;
        data->move.arrive_distance = 0.25f;
        data->move.radius = 0.75f;
        data->move.clearance = 0.75f;
        data->move.max_step_up = 0.6f;
        data->move.max_step_down = 0.6f;
        if (data->start_path != -1)
            data->move.area_path = data->start_path;
        data->move.max_slope = DEG(85);
        data->move.gravity = PER_SEC_SQ(5);
        data->move.walk_angle = DEG(85);
        data->move.arrive_distance = 1.5f;
        moby_set_controller_speed_limits(object, PER_SEC_SQ(5.5f), PER_SEC(2.75f), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        data->info.weight = 3;
        data->info.is_living = 1;
        data->info.aim_height = 0.75f;
        data->shot_damage = data->info.damage;
        data->info.morph = 1;
        if (data->is_startled) {
            moby_set_state(object, TRIBE_FIGHTER_SITS, TRIBE_FIGHTER_RIDES);
            if (data->linked_moby != -1) {
                data->mount = &g_moby_pool_start_l11[data->linked_moby];
                qcopy_nc(object->position, data->mount->position);
                qcopy_nc(object->rot, data->mount->rot);
                object->collision = 0;
                object->flags &= ~(MOBY_IS_TARGET | MOBY_TAKES_HITS);
                *(u8 **)(data->mount->pvars + 0x27C) = object;
                data->child_280 = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_OBJECT);
                if (!data->child_280) return 1;
                (((u8 *)data->child_280))[0x30] = object->update_dist;
                (((u8 *)data->child_280))[0x31] = 0;
                refresh_moby_spatial_bounds(data->child_280);
                qcopy_nc(data->child_280->position, object->position);
                data->child_280->position[2] += 0.75f;
                data->child_278 = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_PART);
                if (!data->child_278) return 1;
                (((u8 *)data->child_278))[0x30] = object->update_dist;
                data->child_278->draw_dist = (u16)object->draw_dist;
                (((u8 *)data->child_278))[0x31] = 1;
                data->child_278->light = object->light;
                refresh_moby_spatial_bounds(data->child_278);
                moby_copy_joint_transform_to_object(object, data->child_278, 1, 0);
                data->has_shot = 0;
            } else {
                STUB_printf(g_str_debug_lieutenant);
                data->is_startled = 0;
                moby_set_state(object, 4, TRIBE_FIGHTER_IS_CALM);
                return 1;
            }
        } else {
            moby_set_state(object, 4, TRIBE_FIGHTER_IS_CALM);
            if (object->next_seq) anim_start_blended(object, 0, 0, 0);
            if (data->partner_kind == 1) {
                data->partner = &g_moby_pool_start_l11[data->linked_moby_2];
                moby_set_state(object, TRIBE_FIGHTER_TALKS, TRIBE_FIGHTER_IS_CALM);
                if (object->next_seq != 13) anim_start_blended(object, 13, 0, 0);
            } else if (data->partner_kind == 2) {
                data->partner = &g_moby_pool_start_l11[data->linked_moby_2];
                moby_set_state(object, TRIBE_FIGHTER_TALKS, TRIBE_FIGHTER_IS_CALM);
                if (object->next_seq != 15) anim_start_blended(object, 15, 5, 0);
            } else if (data->partner_kind == 3) {
                data->partner = &g_moby_pool_start_l11[data->linked_moby_2];
                moby_set_state(object, TRIBE_FIGHTER_TALKS, TRIBE_FIGHTER_IS_CALM);
                if (object->next_seq != 15) anim_start_blended(object, 15, 0, 0);
            } else if (data->enter_path != -1) {
                moby_set_state(object, TRIBE_FIGHTER_FOLLOWS_ENTER_PATH, TRIBE_FIGHTER_IS_CALM);
                if (object->next_seq != 4) anim_start_blended(object, 4, 0, 0);
            }
            data->child_29C = CreateMoby(MOBY_CLASS_TRIBESMAN_HELD_OBJECT);
            if (!data->child_29C) return 1;
            (((u8 *)data->child_29C))[0x30] = object->update_dist;
            data->child_29C->draw_dist = (u16)object->draw_dist;
            (((u8 *)data->child_29C))[0x31] = 1;
            data->child_29C->light = object->light;
            refresh_moby_spatial_bounds(data->child_29C);
            data->child_29C->collision = 0;
            moby_copy_joint_transform_to_object(object, data->child_29C, 3, 0);
            data->child_278 = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_PART);
            if (!data->child_278) return 1;
            (((u8 *)data->child_278))[0x30] = object->update_dist;
            data->child_278->draw_dist = (u16)object->draw_dist;
            (((u8 *)data->child_278))[0x31] = 1;
            data->child_278->light = object->light;
            refresh_moby_spatial_bounds(data->child_278);
            moby_copy_joint_transform_to_object(object, data->child_278, 2, 0);
        }
        qcopy_nc(data->target, object->position);
        data->unk_120 = 1.0f;
        data->unk_12C = 8.0f;
        data->unk_130 = 10.0f;
    }
    if (object->in_view && fast_vec_dist(object->position, g_camera_l11.pos) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 22;
    }
    if (data->info.morph == 2) {
        if (data->child_29C) {
            DeleteMoby(data->child_29C);
            data->child_29C = 0;
        }
        if (data->child_278) {
            DeleteMoby(data->child_278);
            data->child_278 = 0;
        }
        if (data->child_280) {
            DeleteMoby(data->child_280);
            data->child_280 = 0;
        }
        return 1;
    }
    if (data->child_29C) moby_copy_joint_transform_to_object(object, data->child_29C, 3, 0);
    if (data->child_278) {
        moby_transform_joint_point(object, 2, vectors);
        qcopy_nc(data->child_278->position, vectors + 12);
        MobyAnimAdvance(data->child_278);
        refresh_moby_spatial_bounds(data->child_278);
        copy_matrix3x4(data->child_278->rot_rows, vectors);
        math_apply_axis_rotation_to_quat(data->child_278->rot_rows[1], data->child_278->rot_rows[1], data->child_278->rot_rows[2], DEG(180));
        mat_normalize_columns(data->child_278->rot_rows);
        refresh_moby_spatial_bounds_from_basis(data->child_278);
        data->child_278->flags |= 6;
    }
    if (data->info.health <= 1.0f) {
        if (data->child_29C) {
            part_spawn_explosion_with_sparks(object, data->child_29C->position, 0.5f, 3.0f, -1);
            DeleteMoby(data->child_29C);
            data->child_29C = 0;
        }
        data->has_shot = 0;
    }
    data->has_shot = 0;
    damage = moby_apply_damage_to_object(object, &data->reaction.fade.timer, 0);
    if (damage) {
        Moby *attacker = data->info.attacker;
        if (attacker) {
            s32 cls = attacker->oclass;
            if (cls != MOBY_CLASS_CLANK_ZAPPER && cls != MOBY_CLASS_WRENCH && cls != MOBY_CLASS_SHOT_2 && cls != MOBY_CLASS_THROWN_PROJECTILE && cls != MOBY_CLASS_HERO_LIGHTNING_BURST && cls != MOBY_CLASS_JOBIAN_SAUR_BEAST && cls != MOBY_CLASS_RATCHET)
                g_enemy_spawn_enabled = 0;
        }
        if (object->command == 1)
            ((u8 *)g_moby_pool_start_l11 + (data->linked_moby_3 << 8))[0x20] = 4;
        if (object->anim_speed != 1.0f) object->anim_speed = 1.0f;
        if (data->has_shot) {
            moby_transform_joint_to_world(object, 3, vectors);
            part_spawn_paired_sparks_l11(vectors, 8);
        }
        if (damage == 5) {
            data->reaction.spin[1] = PER_SEC(DEG(2880));
            *(s32 *)data->reaction.spin = 0;
            if (data->child_29C) {
                part_spawn_explosion_with_sparks(object, data->child_29C->position, 0.5f, 3.0f, -1);
                DeleteMoby(data->child_29C);
                data->child_29C = 0;
            }
        }
        data->has_shot = 0;
        data->fade.color[0] = 0xD2;
        gfx_start_color_fade(object, &data->fade);
        if (object->behavior != TRIBE_FIGHTER_FIGHTS) MarkGroupClassCF5CF6Members(object);
        if ((u32)(damage - 4) < 2 && g_moby_group_count_l11 >= object->group && moby_count_group_not_in_state(object->group, -1) >= 2) {
            u16 *ids = g_moby_group_lists_l11[object->group];
            do {
                Moby *entry = &g_moby_pool_start_l11[*ids & 0x7FFF];
                if (entry->oclass == MOBY_CLASS_TRIBE_FIGHTER && !((TribeFighterVars *)entry->pvars)->mood) {
                    ((TribeFighterVars *)entry->pvars)->mood = 1;
                    break;
                }
            } while (*(s16 *)ids++ >= 0);
        }
    }
    data->zone = hero_check_distance_zones(object, &data->zone_target, data->far_zone, data->near_zone, data->pos_override, data->near_distance, 0);
    if (object->behavior != TRIBE_FIGHTER_WAS_HIT) {
        f32 floor = coll_probe_ground_height_below(object->position, 0, 0.5f);
        object->position[2] -= 0.31333333f;
        if (object->position[2] < floor) object->position[2] = floor;
    }
    if (object->position[2] < 61.0f && g_level_frame_count_l11 >= 6) {
        DeleteMoby(data->child_278);
        SetDeathBits_us2(object, 0, 3);
        if (g_moby_group_count_l11 >= object->group && moby_count_group_not_in_state(object->group, -1) >= 2) {
            u16 *deathIds = g_moby_group_lists_l11[object->group];
            do {
                Moby *entry = &g_moby_pool_start_l11[*deathIds & 0x7FFF];
                if (!((TribeFighterVars *)entry->pvars)->mood) {
                    ((TribeFighterVars *)entry->pvars)->mood = 1;
                    break;
                }
            } while (*(s16 *)deathIds++ >= 0);
        }
        if (data->child_29C) {
            part_spawn_explosion_with_sparks(object, data->child_29C->position, 0.5f, 3.0f, -1);
            DeleteMoby(data->child_29C);
            data->child_29C = 0;
        }
        g_active_rider_count--;
        return 1;
    }
    return 0;
}
