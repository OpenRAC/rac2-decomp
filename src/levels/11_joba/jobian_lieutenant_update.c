#include "common.h"
#include "pvars/tribe_fighter.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void *g_group_id_lists[];

/* Reached with `lw $a2,0x45AC($gp)`, so this unit is built -G8. */
extern u8 *g_moby_l11_table;

extern s32 g_active_rider_count;
extern f32 coll_probe_ground_height_below(void *, s32, f32);
extern s32 FloatToInt(f32);
extern s32 path_build_route_nodes(void *, s32, void *, s32);
extern void STUB_printf(void *, ...);
extern char g_str_jobian_lieutenant_debug[];
extern f32 math_random_signed_float_range(f32, f32);
extern s32 math_random_int_below(s32);
extern void moby_set_flag_bit(void *, s32);
/* Void: no direct call reads $v0, and a void definition matches every place. */
extern void moby_set_controller_speed_limits(void *, f32, f32, f32, f32);

extern char g_str_debug_lieutenant[];
extern char g_camera_l11_position[];
extern s32 g_enemy_spawn_enabled, g_tribe_group_limit, g_arena_progress_level;
extern void DeleteMoby(void *);
extern void moby_set_state(void *, s32, s32);
extern void anim_start_blended(void *, s32, s32, s32);
extern void func_002A0F48(void *);
extern void moby_copy_joint_transform_to_object(void *, void *, s32, s32);
extern f32 fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern void moby_transform_joint_point(void *, s32, void *);
extern void func_002A05A8(void *);
extern void copy_matrix3x4(void *, void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, f32);
extern void mat_normalize_columns(void *);
extern void func_002A10E8(void *);
extern void part_spawn_explosion_with_sparks(void *, void *, f32, f32, s32);
extern s32 moby_apply_damage_to_object(void *, void *, s32);
extern void part_l11_spawn_paired_sparks(void *, s32);
extern void gfx_start_color_fade(void *, void *);
extern void MarkGroupClassCF5CF6Members(void *);
extern s32 moby_count_group_not_in_state(s32, s32);
extern s32 hero_check_distance_zones(void *, void *, s32, s32, f32, f32, s32);
extern void SetDeathBits(void *, s32, s32);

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
        *(s32 *)&data->unk_554 = 0;
        data->bump_count = 0;
        data->unk_568 = 0;
        data->info.look_range = FloatToInt(20.0f);
        data->info.look_height = FloatToInt(14.0f);
        if (data->unk_528) {
            data->collision = path_build_route_nodes(object, data->unk_524, (u8 *)data + 0x320, 16);
            STUB_printf(g_str_jobian_lieutenant_debug, data->collision);
        }
        if (data->margin == 0.0f)
            data->margin = math_random_signed_float_range(15.0f, 25.0f) * 0.01745329424738884f;
        else
            data->margin *= 0.01745329424738884f;
        if (math_random_int_below(2) == 1) {
            object->flags |= MOBY_MIRRORED;
            moby_set_flag_bit(object, 1);
        }
        data->reaction.state = 31;
        data->reaction.behavior = 4;
        data->reaction.big_anim = 7;
        data->reaction.small_anim = 6;
        data->reaction.death_anim = 8;
        data->reaction.speed = 0.20000002f;
        data->reaction.rise_speed = 0.125f;
        data->reaction.gravity = 0.00555555569f;
        data->reaction.fall_gravity = 0.00972222257f;
        data->reaction.drag = 0.00416666688f;
        data->reaction.radius = 0.75f;
        data->reaction.height = 0.75f;
        *(s32 *)&data->reaction.bounce = 0;
        data->reaction.small_top_time = 5;
        data->reaction.small_land_time = 10;
        data->reaction.big_top_time = 8;
        data->reaction.big_land_time = 15;
        data->reaction.death_top_time = 6;
        data->reaction.death_land_time = 11;
        data->reaction.special_damage = 0.5f;
        data->reaction.small_hit = 0.18f;
        if (data->unk_5B8 != -1)
            data->reaction.area_path = data->unk_5B8;
        data->move.body_turns[0] = (u8 *)data + 0x2A0;
        data->move.arrive_distance = 0.25f;
        data->move.radius = 0.75f;
        data->move.clearance = 0.75f;
        data->move.max_step_up = 0.6f;
        data->move.max_step_down = 0.6f;
        if (data->unk_288 != -1)
            data->move.area_path = data->unk_288;
        data->move.max_slope = 1.483530044555664f;
        data->move.gravity = 0.00138888892f;
        data->move.walk_angle = 1.483530044555664f;
        data->move.arrive_distance = 1.5f;
        moby_set_controller_speed_limits(object, 0.00152777787f, 0.0458333343f, 0.00116355298f, 0.104719773f);
        data->info.weight = 3;
        data->info.unk_09 = 1;
        data->info.aim_height = 0.75f;
        data->unk_28C = data->info.damage;
        data->info.morph = 1;
        if (data->unk_26C) {
            moby_set_state(object, 1, 5);
            if (data->unk_270 != -1) {
                data->mount = g_moby_l11_table + (data->unk_270 << 8);
                qcopy_nc(object->position, ((u8 *)data->mount) + 0x10);
                qcopy_nc(object->rot, ((u8 *)data->mount) + 0xF0);
                object->collision = 0;
                object->flags &= ~(MOBY_IS_TARGET | MOBY_TAKES_HITS);
                *(u8 **)(*(u8 **)(((u8 *)data->mount) + 0x68) + 0x27C) = object;
                data->child_280 = CreateMoby(0x911 /* moby class 2321 */);
                if (!(void *)data->child_280) return 1;
                (((u8 *)(void *)data->child_280))[0x30] = object->update_dist;
                (((u8 *)(void *)data->child_280))[0x31] = 0;
                func_002A0F48((void *)data->child_280);
                qcopy_nc(((u8 *)(void *)data->child_280) + 0x10, object->position);
                *(f32 *)(((u8 *)(void *)data->child_280) + 0x18) += 0.75f;
                data->child_278 = CreateMoby(0xFF9 /* moby class 4089 */);
                if (!(void *)data->child_278) return 1;
                (((u8 *)(void *)data->child_278))[0x30] = object->update_dist;
                *(u16 *)(((u8 *)(void *)data->child_278) + 0x32) = (u16)object->draw_dist;
                (((u8 *)(void *)data->child_278))[0x31] = 1;
                *(u64 *)(((u8 *)(void *)data->child_278) + 0x38) = object->light;
                func_002A0F48((void *)data->child_278);
                moby_copy_joint_transform_to_object(object, (void *)data->child_278, 1, 0);
                data->unk_290 = 0;
            } else {
                STUB_printf(g_str_debug_lieutenant);
                data->unk_26C = 0;
                moby_set_state(object, 4, 0);
                return 1;
            }
        } else {
            moby_set_state(object, 4, 0);
            if (object->next_seq) anim_start_blended(object, 0, 0, 0);
            if (data->partner_kind == 1) {
                data->partner = g_moby_l11_table + (data->unk_544 << 8);
                moby_set_state(object, 5, 0);
                if (object->next_seq != 13) anim_start_blended(object, 13, 0, 0);
            } else if (data->partner_kind == 2) {
                data->partner = g_moby_l11_table + (data->unk_544 << 8);
                moby_set_state(object, 5, 0);
                if (object->next_seq != 15) anim_start_blended(object, 15, 5, 0);
            } else if (data->partner_kind == 3) {
                data->partner = g_moby_l11_table + (data->unk_544 << 8);
                moby_set_state(object, 5, 0);
                if (object->next_seq != 15) anim_start_blended(object, 15, 0, 0);
            } else if (data->unk_54C != -1) {
                moby_set_state(object, 11, 0);
                if (object->next_seq != 4) anim_start_blended(object, 4, 0, 0);
            }
            data->child_29C = CreateMoby(0x9AC /* moby class 2476 */);
            if (!(void *)data->child_29C) return 1;
            (((u8 *)(void *)data->child_29C))[0x30] = object->update_dist;
            *(u16 *)(((u8 *)(void *)data->child_29C) + 0x32) = (u16)object->draw_dist;
            (((u8 *)(void *)data->child_29C))[0x31] = 1;
            *(u64 *)(((u8 *)(void *)data->child_29C) + 0x38) = object->light;
            func_002A0F48((void *)data->child_29C);
            *(s32 *)(((u8 *)(void *)data->child_29C) + 0x98) = 0;
            moby_copy_joint_transform_to_object(object, (void *)data->child_29C, 3, 0);
            data->child_278 = CreateMoby(0xFF9 /* moby class 4089 */);
            if (!(void *)data->child_278) return 1;
            (((u8 *)(void *)data->child_278))[0x30] = object->update_dist;
            *(u16 *)(((u8 *)(void *)data->child_278) + 0x32) = (u16)object->draw_dist;
            (((u8 *)(void *)data->child_278))[0x31] = 1;
            *(u64 *)(((u8 *)(void *)data->child_278) + 0x38) = object->light;
            func_002A0F48((void *)data->child_278);
            moby_copy_joint_transform_to_object(object, (void *)data->child_278, 2, 0);
        }
        qcopy_nc(data->target, object->position);
        data->unk_120 = 1.0f;
        data->unk_12C = 8.0f;
        data->unk_130 = 10.0f;
    }
    if (object->in_view && fast_vec_dist(object->position, g_camera_l11_position) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 22;
    }
    if (data->info.morph == 2) {
        if ((void *)data->child_29C) {
            DeleteMoby((void *)data->child_29C);
            data->child_29C = 0;
        }
        if ((void *)data->child_278) {
            DeleteMoby((void *)data->child_278);
            data->child_278 = 0;
        }
        if ((void *)data->child_280) {
            DeleteMoby((void *)data->child_280);
            data->child_280 = 0;
        }
        return 1;
    }
    if ((void *)data->child_29C) moby_copy_joint_transform_to_object(object, (void *)data->child_29C, 3, 0);
    if ((void *)data->child_278) {
        moby_transform_joint_point(object, 2, vectors);
        qcopy_nc(((u8 *)(void *)data->child_278) + 0x10, vectors + 12);
        func_002A05A8((void *)data->child_278);
        func_002A0F48((void *)data->child_278);
        copy_matrix3x4(((u8 *)(void *)data->child_278) + 0xC0, vectors);
        math_apply_axis_rotation_to_quat(((u8 *)(void *)data->child_278) + 0xD0, ((u8 *)(void *)data->child_278) + 0xD0, ((u8 *)(void *)data->child_278) + 0xE0, 3.14159298f);
        mat_normalize_columns(((u8 *)(void *)data->child_278) + 0xC0);
        func_002A10E8((void *)data->child_278);
        *(u16 *)(((u8 *)(void *)data->child_278) + 0x34) |= 6;
    }
    if (data->info.health <= 1.0f) {
        if ((void *)data->child_29C) {
            part_spawn_explosion_with_sparks(object, ((u8 *)(void *)data->child_29C) + 0x10, 0.5f, 3.0f, -1);
            DeleteMoby((void *)data->child_29C);
            data->child_29C = 0;
        }
        data->unk_290 = 0;
    }
    data->unk_290 = 0;
    damage = moby_apply_damage_to_object(object, &data->reaction.fade.timer, 0);
    if (damage) {
        Moby *attacker = (void *)data->info.attacker;
        if (attacker) {
            s32 cls = attacker->oclass;
            if (cls != 0x47 /* moby class 71 */ && cls != 0xDD9 /* moby class 3545 */ && cls != 0xD1B /* moby class 3355 */ && cls != 0xCE7 /* moby class 3303 */ && cls != MOBY_CLASS_JOBIAN_SAUR_BEAST && cls != 0)
                g_enemy_spawn_enabled = 0;
        }
        if (object->unk_BC == 1)
            (g_moby_l11_table + (data->unk_548 << 8))[0x20] = 4;
        if (object->anim_speed != 1.0f) object->anim_speed = 1.0f;
        if (data->unk_290) {
            moby_transform_joint_to_world(object, 3, vectors);
            part_l11_spawn_paired_sparks(vectors, 8);
        }
        if (damage == 5) {
            data->reaction.spin[1] = 0.837758183f;
            *(s32 *)data->reaction.spin = 0;
            if ((void *)data->child_29C) {
                part_spawn_explosion_with_sparks(object, ((u8 *)(void *)data->child_29C) + 0x10, 0.5f, 3.0f, -1);
                DeleteMoby((void *)data->child_29C);
                data->child_29C = 0;
            }
        }
        data->unk_290 = 0;
        data->unk_057 = 0xD2;
        gfx_start_color_fade(object, (u8 *)data + 0x50);
        if (object->behavior != 2) MarkGroupClassCF5CF6Members(object);
        if ((u32)(damage - 4) < 2 && g_tribe_group_limit >= object->group && moby_count_group_not_in_state(object->group, -1) >= 2) {
            ids = g_group_id_lists[object->group];
            do {
                Moby *entry = g_moby_l11_table + ((*ids & 0x7FFF) << 8);
                if (entry->oclass == 0xCF6 /* moby class 3318 */ && !*(s32 *)(((u8 *)entry->pvars) + 0x294)) {
                    *(s32 *)(((u8 *)entry->pvars) + 0x294) = 1;
                    break;
                }
            } while (*(s16 *)ids++ >= 0);
        }
    }
    data->unk_264 = hero_check_distance_zones(object, (u8 *)data + 0x268, data->unk_250, data->unk_254, data->pos_override, data->near_distance, 0);
    if (object->behavior != 4) {
        f32 floor = coll_probe_ground_height_below(object->position, 0, 0.5f);
        object->position[2] -= 0.313333333f;
        if (object->position[2] < floor) object->position[2] = floor;
    }
    if (object->position[2] < 61.0f && g_arena_progress_level >= 6) {
        DeleteMoby((void *)data->child_278);
        SetDeathBits(object, 0, 3);
        if (g_tribe_group_limit >= object->group && moby_count_group_not_in_state(object->group, -1) >= 2) {
            u16 *deathIds = g_group_id_lists[object->group];
            do {
                Moby *entry = g_moby_l11_table + ((*deathIds & 0x7FFF) << 8);
                if (!*(s32 *)(((u8 *)entry->pvars) + 0x294)) {
                    *(s32 *)(((u8 *)entry->pvars) + 0x294) = 1;
                    break;
                }
            } while (*(s16 *)deathIds++ >= 0);
        }
        if ((void *)data->child_29C) {
            part_spawn_explosion_with_sparks(object, ((u8 *)(void *)data->child_29C) + 0x10, 0.5f, 3.0f, -1);
            DeleteMoby((void *)data->child_29C);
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
    u8 *moby_table;

    if (moby->group == MOBY_NO_GROUP)
        return;
    list = g_group_id_lists[moby->group];
    if (list == 0)
        return;
    id_ptr = list;
    moby_table = g_moby_l11_table;
    do {
        Moby *entry = moby_table + ((*id_ptr & 0x7FFF) << 8);

        if ((s8)entry->state >= 0 && entry->oclass == MOBY_CLASS_JOBIAN_SAUR_BEAST)
            *(s16 *)(entry->pvars + 0x276) = 1;
    } while (*(s16 *)id_ptr++ >= 0);
}

/* The flat quad the effect submits: four positions, four colours, four uv
   pairs and the four GS words (primitive, texture, mode, registers). */
typedef struct {
    VecQuad position[4];
    u32 color[4];
    float uv[4][2];
    unsigned long primitive, texture, mode, registers;
} EffectQuad;

typedef struct {
    VecQuad saved;
    EffectQuad quad;
    float a[4];
    float b[4];
    float c[4];
    VecQuad corner;
} EffectQuadFrame;

extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern unsigned long GetEffectTextureDescriptor(int);
extern void draw_world_quad(void *, void *, int);
extern char g_camera_l11_position[];
/* The two uv columns: macro-addressed tables, so each base is one la. */
extern float g_saur_beast_beam_uv_u[] __attribute__((sda));
extern float g_saur_beast_beam_uv_v[] __attribute__((sda));

/* The quad between the two end points at +0x230 and +0x240: each side
   is pulled a tenth of the way toward the level's anchor, then the four
   corners are crossed out from the span and submitted. */
void saur_beast_draw_beam_quad(Moby *obj, void *q)
{
    EffectQuadFrame quad_frame;
    char *vars;
    int i;

    quad_frame.saved = *(VecQuad *)q;
    vars = obj->pvars;
    FastVecSub(quad_frame.c, vars + 0x230, vars + 0x240);
    FastVecSub(quad_frame.a, vars + 0x230, g_camera_l11_position);
    FastVecSub(quad_frame.b, vars + 0x240, g_camera_l11_position);
    FastVecCross(quad_frame.a, quad_frame.a, quad_frame.c);
    vec_scale_to_length(quad_frame.a, quad_frame.a, 0.1f);
    FastVecCross(quad_frame.b, quad_frame.b, quad_frame.c);
    vec_scale_to_length(quad_frame.b, quad_frame.b, 0.1f);
    quad_frame.quad.texture = GetEffectTextureDescriptor(7);
    quad_frame.quad.mode = 0x0000ff9000000260UL;
    quad_frame.quad.registers = 0x7000000048UL;
    quad_frame.quad.primitive = 0;
    quad_frame.quad.color[0] = quad_frame.quad.color[1] = quad_frame.quad.color[2] = quad_frame.quad.color[3] = 0x2F0000FF;
    for (i = 0; i < 4; i++) {
        quad_frame.quad.uv[i][0] = g_saur_beast_beam_uv_u[i * 2];
        quad_frame.quad.uv[i][1] = g_saur_beast_beam_uv_v[i * 2];
    }
    FastVecSub(&quad_frame.corner, vars + 0x230, quad_frame.a);
    quad_frame.quad.position[0] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, vars + 0x230, quad_frame.a);
    quad_frame.quad.position[1] = quad_frame.corner;
    FastVecSub(&quad_frame.corner, vars + 0x240, quad_frame.b);
    quad_frame.quad.position[2] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, vars + 0x240, quad_frame.b);
    quad_frame.quad.position[3] = quad_frame.corner;
    draw_world_quad(&quad_frame.quad, 0, 0);
}

extern char g_camera_l11_position[];
/* The two uv columns: macro-addressed tables, so each base is one la. */
extern float g_saur_beast_beam_uv_u[] __attribute__((sda));
extern float g_saur_beast_beam_uv_v[] __attribute__((sda));

/* The quad between the two end points at +0x230 and +0x240: each side
   is pulled a twentieth of the way toward the level's anchor, then the four
   corners are crossed out from the span and submitted (then drawn again as the overlay). */
void saur_beast_draw_beam_quad_overlay(Moby *obj, void *q)
{
    EffectQuadFrame quad_frame;
    char *vars;
    int i;

    quad_frame.saved = *(VecQuad *)q;
    vars = obj->pvars;
    FastVecSub(quad_frame.c, vars + 0x230, vars + 0x240);
    FastVecSub(quad_frame.a, vars + 0x230, g_camera_l11_position);
    FastVecSub(quad_frame.b, vars + 0x240, g_camera_l11_position);
    FastVecCross(quad_frame.a, quad_frame.a, quad_frame.c);
    vec_scale_to_length(quad_frame.a, quad_frame.a, 0.05f);
    FastVecCross(quad_frame.b, quad_frame.b, quad_frame.c);
    vec_scale_to_length(quad_frame.b, quad_frame.b, 0.05f);
    quad_frame.quad.texture = GetEffectTextureDescriptor(0x13);
    quad_frame.quad.mode = 0x0000ff9000000260UL;
    quad_frame.quad.registers = 0x8000000048UL;
    quad_frame.quad.primitive = 0;
    quad_frame.quad.color[0] = quad_frame.quad.color[1] = quad_frame.quad.color[2] = quad_frame.quad.color[3] = 0x2FFFFFFF;
    for (i = 0; i < 4; i++) {
        quad_frame.quad.uv[i][0] = g_saur_beast_beam_uv_u[i * 2];
        quad_frame.quad.uv[i][1] = g_saur_beast_beam_uv_v[i * 2];
    }
    FastVecSub(&quad_frame.corner, vars + 0x230, quad_frame.a);
    quad_frame.quad.position[0] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, vars + 0x230, quad_frame.a);
    quad_frame.quad.position[1] = quad_frame.corner;
    FastVecSub(&quad_frame.corner, vars + 0x240, quad_frame.b);
    quad_frame.quad.position[2] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, vars + 0x240, quad_frame.b);
    quad_frame.quad.position[3] = quad_frame.corner;
    draw_world_quad(&quad_frame.quad, 0, 0);
    quad_frame.quad.texture = GetEffectTextureDescriptor(0x10);
    quad_frame.quad.mode = 0x0000ff9000000260UL;
    quad_frame.quad.registers = 0x8000000048UL;
    quad_frame.quad.primitive = 0;
    draw_world_quad(&quad_frame.quad, 0, 0);
}
