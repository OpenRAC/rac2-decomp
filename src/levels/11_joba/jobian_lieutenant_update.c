#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/tribe_fighter.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/world_quad.h"
#include "game/particles.h"
#include "game/hero.h"

extern void *g_moby_group_lists_l11[];

/* Reached with `lw $a2,0x45AC($gp)`, so this unit is built -G8. */
extern Moby *g_moby_pool_start_l11;

extern s32 g_active_rider_count;
extern void STUB_printf(void *, ...);
extern char g_str_jobian_lieutenant_debug[];
/* Void: no direct call reads $v0, and a void definition matches every place. */

extern char g_str_debug_lieutenant[];
extern CameraSystem g_camera_l11;
extern s32 g_enemy_spawn_enabled, g_moby_group_count_l11, g_level_frame_count_l11;
extern void part_spawn_paired_sparks_l11(void *, s32);
extern void MarkGroupClassCF5CF6Members(void *);

/* Initializes linked objects, updates damage, and releases children on removal. */
s32 jobian_lieutenant_update(Moby *object) {
    f32 vectors[16];
    s32 damage;
    u16 *ids;
    TribeFighterVars *data = object->pvars;
    if (object->state == 0) {
        object->update_dist = 0x80;
        g_active_rider_count++;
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
            moby_set_flag_bit(object, 1);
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
        data->info.unk_09 = 1;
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
                data->child_280 = CreateMoby(0x911 /* moby class 2321 */);
                if (!data->child_280) return 1;
                (((u8 *)data->child_280))[0x30] = object->update_dist;
                (((u8 *)data->child_280))[0x31] = 0;
                refresh_moby_spatial_bounds(data->child_280);
                qcopy_nc(data->child_280->position, object->position);
                data->child_280->position[2] += 0.75f;
                data->child_278 = CreateMoby(0xFF9 /* moby class 4089 */);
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
            data->child_29C = CreateMoby(0x9AC /* moby class 2476 */);
            if (!data->child_29C) return 1;
            (((u8 *)data->child_29C))[0x30] = object->update_dist;
            data->child_29C->draw_dist = (u16)object->draw_dist;
            (((u8 *)data->child_29C))[0x31] = 1;
            data->child_29C->light = object->light;
            refresh_moby_spatial_bounds(data->child_29C);
            data->child_29C->collision = 0;
            moby_copy_joint_transform_to_object(object, data->child_29C, 3, 0);
            data->child_278 = CreateMoby(0xFF9 /* moby class 4089 */);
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
            part_spawn_explosion_with_sparks(object, data->child_29C->position, -1, 0.5f, 3.0f);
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
            if (cls != MOBY_CLASS_WRENCH && cls != MOBY_CLASS_SHOT_2 && cls != MOBY_CLASS_THROWN_PROJECTILE && cls != MOBY_CLASS_HERO_LIGHTNING_BURST && cls != MOBY_CLASS_JOBIAN_SAUR_BEAST && cls != MOBY_CLASS_RATCHET)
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
                part_spawn_explosion_with_sparks(object, data->child_29C->position, -1, 0.5f, 3.0f);
                DeleteMoby(data->child_29C);
                data->child_29C = 0;
            }
        }
        data->has_shot = 0;
        data->fade.color[0] = 0xD2;
        gfx_start_color_fade(object, &data->fade);
        if (object->behavior != TRIBE_FIGHTER_FIGHTS) MarkGroupClassCF5CF6Members(object);
        if ((u32)(damage - 4) < 2 && g_moby_group_count_l11 >= object->group && moby_count_group_not_in_state(object->group, -1) >= 2) {
            ids = g_moby_group_lists_l11[object->group];
            do {
                Moby *entry = &g_moby_pool_start_l11[*ids & 0x7FFF];
                if (entry->oclass == MOBY_CLASS_TRIBE_FIGHTER && !*(s32 *)((entry->pvars) + 0x294)) {
                    *(s32 *)((entry->pvars) + 0x294) = 1;
                    break;
                }
            } while (*(s16 *)ids++ >= 0);
        }
    }
    data->zone = hero_check_distance_zones(object, &data->zone_target, data->far_zone, data->near_zone, 0, data->pos_override, data->near_distance);
    if (object->behavior != TRIBE_FIGHTER_WAS_HIT) {
        f32 floor = coll_probe_ground_height_below(object->position, 0, 0.5f);
        object->position[2] -= 0.31333333f;
        if (object->position[2] < floor) object->position[2] = floor;
    }
    if (object->position[2] < 61.0f && g_level_frame_count_l11 >= 6) {
        DeleteMoby(data->child_278);
        SetDeathBits(object, 0, 3);
        if (g_moby_group_count_l11 >= object->group && moby_count_group_not_in_state(object->group, -1) >= 2) {
            u16 *deathIds = g_moby_group_lists_l11[object->group];
            do {
                Moby *entry = &g_moby_pool_start_l11[*deathIds & 0x7FFF];
                if (!*(s32 *)((entry->pvars) + 0x294)) {
                    *(s32 *)((entry->pvars) + 0x294) = 1;
                    break;
                }
            } while (*(s16 *)deathIds++ >= 0);
        }
        if (data->child_29C) {
            part_spawn_explosion_with_sparks(object, data->child_29C->position, -1, 0.5f, 3.0f);
            DeleteMoby(data->child_29C);
            data->child_29C = 0;
        }
        g_active_rider_count--;
        return 1;
    }
    return 0;
}

/* Flags every record of the id list whose class halfword is 0xD07. */
void saur_beast_flag_id_list(Moby *moby) {
    void *list;
    u16 *id_ptr;
    Moby *moby_table;

    if (moby->group == MOBY_NO_GROUP)
        return;
    list = g_moby_group_lists_l11[moby->group];
    if (list == 0)
        return;
    id_ptr = list;
    moby_table = g_moby_pool_start_l11;
    do {
        Moby *entry = (unsigned char *)&moby_table->bsphere[((*id_ptr & 0x7FFF)) * 64];

        if ((s8)entry->state >= 0 && entry->oclass == MOBY_CLASS_JOBIAN_SAUR_BEAST)
            *(s16 *)(entry->pvars + 0x276) = 1;
    } while (*(s16 *)id_ptr++ >= 0);
}

/* The flat quad the effect submits: four positions, four colours, four uv
   pairs and the four GS words (primitive, texture, mode, registers). */
typedef struct {
    VecQuad saved;
    WorldQuad quad;
    float a[4];
    float b[4];
    float c[4];
    VecQuad corner;
} EffectQuadFrame;

/* The two uv columns: macro-addressed tables, so each base is one la. */
extern float g_saur_beast_beam_uv_u[] __attribute__((sda));
extern float g_saur_beast_beam_uv_v[] __attribute__((sda));

/* The quad between the two end points at +0x230 and +0x240: each side
   is pulled a tenth of the way toward the level's anchor, then the four
   corners are crossed out from the span and submitted. */
void saur_beast_draw_beam_quad(Moby *obj, void *q)
{
    EffectQuadFrame quad_frame;
    TribeFighterVars *vars;
    int i;

    quad_frame.saved = *(VecQuad *)q;
    vars = obj->pvars;
    FastVecSub(quad_frame.c, &vars->parts, &vars->parts.last_health);
    FastVecSub(quad_frame.a, &vars->parts, g_camera_l11.pos);
    FastVecSub(quad_frame.b, &vars->parts.last_health, g_camera_l11.pos);
    FastVecCross(quad_frame.a, quad_frame.a, quad_frame.c);
    vec_scale_to_length(quad_frame.a, quad_frame.a, 0.1f);
    FastVecCross(quad_frame.b, quad_frame.b, quad_frame.c);
    vec_scale_to_length(quad_frame.b, quad_frame.b, 0.1f);
    quad_frame.quad.tex0 = GetEffectTextureDescriptor(7);
    quad_frame.quad.tex1 = GS_TEX1_SMOOTH;
    quad_frame.quad.alpha = 0x7000000048UL;
    quad_frame.quad.clamp = GS_CLAMP_REPEAT;
    quad_frame.quad.colors[0] = quad_frame.quad.colors[1] = quad_frame.quad.colors[2] = quad_frame.quad.colors[3] = 0x2F0000FF;
    for (i = 0; i < 4; i++) {
        quad_frame.quad.uv[i][0] = g_saur_beast_beam_uv_u[i * 2];
        quad_frame.quad.uv[i][1] = g_saur_beast_beam_uv_v[i * 2];
    }
    FastVecSub(&quad_frame.corner, &vars->parts, quad_frame.a);
    *(VecQuad *)quad_frame.quad.corners[0] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, &vars->parts, quad_frame.a);
    *(VecQuad *)quad_frame.quad.corners[1] = quad_frame.corner;
    FastVecSub(&quad_frame.corner, &vars->parts.last_health, quad_frame.b);
    *(VecQuad *)quad_frame.quad.corners[2] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, &vars->parts.last_health, quad_frame.b);
    *(VecQuad *)quad_frame.quad.corners[3] = quad_frame.corner;
    draw_world_quad(&quad_frame.quad, 0, 0);
}

/* The two uv columns: macro-addressed tables, so each base is one la. */
extern float g_saur_beast_beam_uv_u[] __attribute__((sda));
extern float g_saur_beast_beam_uv_v[] __attribute__((sda));

/* The quad between the two end points at +0x230 and +0x240: each side
   is pulled a twentieth of the way toward the level's anchor, then the four
   corners are crossed out from the span and submitted (then drawn again as the overlay). */
void saur_beast_draw_beam_quad_overlay(Moby *obj, void *q)
{
    EffectQuadFrame quad_frame;
    TribeFighterVars *vars;
    int i;

    quad_frame.saved = *(VecQuad *)q;
    vars = obj->pvars;
    FastVecSub(quad_frame.c, &vars->parts, &vars->parts.last_health);
    FastVecSub(quad_frame.a, &vars->parts, g_camera_l11.pos);
    FastVecSub(quad_frame.b, &vars->parts.last_health, g_camera_l11.pos);
    FastVecCross(quad_frame.a, quad_frame.a, quad_frame.c);
    vec_scale_to_length(quad_frame.a, quad_frame.a, 0.05f);
    FastVecCross(quad_frame.b, quad_frame.b, quad_frame.c);
    vec_scale_to_length(quad_frame.b, quad_frame.b, 0.05f);
    quad_frame.quad.tex0 = GetEffectTextureDescriptor(0x13);
    quad_frame.quad.tex1 = GS_TEX1_SMOOTH;
    quad_frame.quad.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    quad_frame.quad.clamp = GS_CLAMP_REPEAT;
    quad_frame.quad.colors[0] = quad_frame.quad.colors[1] = quad_frame.quad.colors[2] = quad_frame.quad.colors[3] = 0x2FFFFFFF;
    for (i = 0; i < 4; i++) {
        quad_frame.quad.uv[i][0] = g_saur_beast_beam_uv_u[i * 2];
        quad_frame.quad.uv[i][1] = g_saur_beast_beam_uv_v[i * 2];
    }
    FastVecSub(&quad_frame.corner, &vars->parts, quad_frame.a);
    *(VecQuad *)quad_frame.quad.corners[0] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, &vars->parts, quad_frame.a);
    *(VecQuad *)quad_frame.quad.corners[1] = quad_frame.corner;
    FastVecSub(&quad_frame.corner, &vars->parts.last_health, quad_frame.b);
    *(VecQuad *)quad_frame.quad.corners[2] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, &vars->parts.last_health, quad_frame.b);
    *(VecQuad *)quad_frame.quad.corners[3] = quad_frame.corner;
    draw_world_quad(&quad_frame.quad, 0, 0);
    quad_frame.quad.tex0 = GetEffectTextureDescriptor(0x10);
    quad_frame.quad.tex1 = GS_TEX1_SMOOTH;
    quad_frame.quad.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    quad_frame.quad.clamp = GS_CLAMP_REPEAT;
    draw_world_quad(&quad_frame.quad, 0, 0);
}
