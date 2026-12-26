#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobianLieutenantVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 pad_3C[0x40];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0xC];
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ u8 pad_BC[0x20];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ u8 pad_E0[0x10];
    /* 0xF0 */ s32 unk_F0;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ u8 pad_F8[0x14];
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x8];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ u8 pad_154[0x18];
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x4];
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ u8 pad_180[0x8];
    /* 0x188 */ void *unk_188;
    /* 0x18C */ u8 pad_18C[0xC4];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ f32 pos_override;
    /* 0x25C */ f32 near_distance;
    /* 0x260 */ u8 pad_260[0x4];
    /* 0x264 */ s16 unk_264;
    /* 0x266 */ u8 pad_266[0x6];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ void *unk_274;
    /* 0x278 */ void *child_278;
    /* 0x27C */ u8 pad_27C[0x4];
    /* 0x280 */ void *child_280;
    /* 0x284 */ u8 pad_284[0x4];
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 pad_294[0x4];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ void *child_29C;
    /* 0x2A0 */ u8 pad_2A0[0x280];
    /* 0x520 */ s32 unk_520;
    /* 0x524 */ s32 unk_524;
    /* 0x528 */ s32 unk_528;
    /* 0x52C */ u8 pad_52C[0x14];
    /* 0x540 */ s32 unk_540;
    /* 0x544 */ s32 unk_544;
    /* 0x548 */ s32 unk_548;
    /* 0x54C */ s32 unk_54C;
    /* 0x550 */ u8 pad_550[0x4];
    /* 0x554 */ s32 unk_554;
    /* 0x558 */ u8 pad_558[0x4];
    /* 0x55C */ void *unk_55C;
    /* 0x560 */ s32 unk_560;
    /* 0x564 */ u8 pad_564[0x4];
    /* 0x568 */ s32 unk_568;
    /* 0x56C */ u8 pad_56C[0x44];
    /* 0x5B0 */ s32 unk_5B0;
    /* 0x5B4 */ u8 pad_5B4[0x4];
    /* 0x5B8 */ s32 unk_5B8;
} JobianLieutenantVars;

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
    JobianLieutenantVars *data = object->pvars;
    if (object->state == 0) {
        object->update_dist = 0x80;
        g_active_rider_count++;
        data->unk_5B0 = 0;
        data->unk_18 = &data->unk_140;
        object->position[2] = coll_probe_ground_height_below(object->position, 0, 0.5f);
        data->unk_554 = 0;
        data->unk_560 = 0;
        data->unk_568 = 0;
        ((u8 *)data)[0x48] = FloatToInt(20.0f);
        ((u8 *)data)[0x4A] = FloatToInt(14.0f);
        if (data->unk_528) {
            data->unk_520 = path_build_route_nodes(object, data->unk_524, (u8 *)data + 0x320, 16);
            STUB_printf(g_str_jobian_lieutenant_debug, data->unk_520);
        }
        if (data->unk_298 == 0.0f)
            data->unk_298 = math_random_signed_float_range(15.0f, 25.0f) * 0.01745329424738884f;
        else
            data->unk_298 *= 0.01745329424738884f;
        if (math_random_int_below(2) == 1) {
            object->flags |= MOBY_MIRRORED;
            moby_set_flag_bit(object, 1);
        }
        ((u8 *)data)[0x70] = 31;
        data->unk_A8 = 4;
        ((u8 *)data)[0x72] = 7;
        ((u8 *)data)[0x71] = 6;
        ((u8 *)data)[0x76] = 8;
        data->unk_7C = 0.20000002f;
        data->unk_80 = 0.125f;
        data->unk_84 = 0.00555555569f;
        data->unk_88 = 0.00972222257f;
        data->unk_8C = 0.00416666688f;
        data->unk_90 = 0.75f;
        data->unk_94 = 0.75f;
        data->unk_9C = 0;
        ((u8 *)data)[0xCC] = 5;
        ((u8 *)data)[0xCD] = 10;
        ((u8 *)data)[0xCE] = 8;
        ((u8 *)data)[0xCF] = 15;
        ((u8 *)data)[0xD2] = 6;
        ((u8 *)data)[0xD3] = 11;
        data->unk_10C = 0.5f;
        data->unk_B8 = 0.18f;
        if (data->unk_5B8 != -1)
            data->unk_DC = data->unk_5B8;
        data->unk_188 = (u8 *)data + 0x2A0;
        data->unk_174 = 0.25f;
        data->unk_140 = 0.75f;
        data->unk_144 = 0.75f;
        data->unk_148 = 0.6f;
        data->unk_14C = 0.6f;
        if (data->unk_288 != -1)
            data->unk_17C = data->unk_288;
        data->unk_150 = 1.483530044555664f;
        data->unk_16C = 0.00138888892f;
        data->unk_170 = 1.483530044555664f;
        data->unk_174 = 1.5f;
        moby_set_controller_speed_limits(object, 0.00152777787f, 0.0458333343f, 0.00116355298f, 0.104719773f);
        ((u8 *)data)[0x28] = 3;
        ((u8 *)data)[0x29] = 1;
        data->unk_30 = 0.75f;
        data->unk_28C = ((u8 *)data)[0x34];
        ((u8 *)data)[0x2E] = 1;
        if (data->unk_26C) {
            moby_set_state(object, 1, 5);
            if (data->unk_270 != -1) {
                data->unk_274 = g_moby_l11_table + (data->unk_270 << 8);
                qcopy_nc(object->position, ((u8 *)data->unk_274) + 0x10);
                qcopy_nc(object->rot, ((u8 *)data->unk_274) + 0xF0);
                object->collision = 0;
                object->flags &= ~(MOBY_IS_TARGET | MOBY_TAKES_HITS);
                *(u8 **)(*(u8 **)(((u8 *)data->unk_274) + 0x68) + 0x27C) = object;
                data->child_280 = CreateMoby(0x911 /* moby class 2321 */);
                if (!data->child_280) return 1;
                (((u8 *)data->child_280))[0x30] = object->update_dist;
                (((u8 *)data->child_280))[0x31] = 0;
                func_002A0F48(data->child_280);
                qcopy_nc(((u8 *)data->child_280) + 0x10, object->position);
                *(f32 *)(((u8 *)data->child_280) + 0x18) += 0.75f;
                data->child_278 = CreateMoby(0xFF9 /* moby class 4089 */);
                if (!data->child_278) return 1;
                (((u8 *)data->child_278))[0x30] = object->update_dist;
                *(u16 *)(((u8 *)data->child_278) + 0x32) = (u16)object->draw_dist;
                (((u8 *)data->child_278))[0x31] = 1;
                *(u64 *)(((u8 *)data->child_278) + 0x38) = object->light;
                func_002A0F48(data->child_278);
                moby_copy_joint_transform_to_object(object, data->child_278, 1, 0);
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
            if (data->unk_540 == 1) {
                data->unk_55C = g_moby_l11_table + (data->unk_544 << 8);
                moby_set_state(object, 5, 0);
                if (object->next_seq != 13) anim_start_blended(object, 13, 0, 0);
            } else if (data->unk_540 == 2) {
                data->unk_55C = g_moby_l11_table + (data->unk_544 << 8);
                moby_set_state(object, 5, 0);
                if (object->next_seq != 15) anim_start_blended(object, 15, 5, 0);
            } else if (data->unk_540 == 3) {
                data->unk_55C = g_moby_l11_table + (data->unk_544 << 8);
                moby_set_state(object, 5, 0);
                if (object->next_seq != 15) anim_start_blended(object, 15, 0, 0);
            } else if (data->unk_54C != -1) {
                moby_set_state(object, 11, 0);
                if (object->next_seq != 4) anim_start_blended(object, 4, 0, 0);
            }
            data->child_29C = CreateMoby(0x9AC /* moby class 2476 */);
            if (!data->child_29C) return 1;
            (((u8 *)data->child_29C))[0x30] = object->update_dist;
            *(u16 *)(((u8 *)data->child_29C) + 0x32) = (u16)object->draw_dist;
            (((u8 *)data->child_29C))[0x31] = 1;
            *(u64 *)(((u8 *)data->child_29C) + 0x38) = object->light;
            func_002A0F48(data->child_29C);
            *(s32 *)(((u8 *)data->child_29C) + 0x98) = 0;
            moby_copy_joint_transform_to_object(object, data->child_29C, 3, 0);
            data->child_278 = CreateMoby(0xFF9 /* moby class 4089 */);
            if (!data->child_278) return 1;
            (((u8 *)data->child_278))[0x30] = object->update_dist;
            *(u16 *)(((u8 *)data->child_278) + 0x32) = (u16)object->draw_dist;
            (((u8 *)data->child_278))[0x31] = 1;
            *(u64 *)(((u8 *)data->child_278) + 0x38) = object->light;
            func_002A0F48(data->child_278);
            moby_copy_joint_transform_to_object(object, data->child_278, 2, 0);
        }
        qcopy_nc(data->unk_110, object->position);
        data->unk_120 = 1.0f;
        data->unk_12C = 8.0f;
        data->unk_130 = 10.0f;
    }
    if (object->in_view && fast_vec_dist(object->position, g_camera_l11_position) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 22;
    }
    if (((u8 *)data)[0x2E] == 2) {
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
        qcopy_nc(((u8 *)data->child_278) + 0x10, vectors + 12);
        func_002A05A8(data->child_278);
        func_002A0F48(data->child_278);
        copy_matrix3x4(((u8 *)data->child_278) + 0xC0, vectors);
        math_apply_axis_rotation_to_quat(((u8 *)data->child_278) + 0xD0, ((u8 *)data->child_278) + 0xD0, ((u8 *)data->child_278) + 0xE0, 3.14159298f);
        mat_normalize_columns(((u8 *)data->child_278) + 0xC0);
        func_002A10E8(data->child_278);
        *(u16 *)(((u8 *)data->child_278) + 0x34) |= 6;
    }
    if (data->unk_20 <= 1.0f) {
        if (data->child_29C) {
            part_spawn_explosion_with_sparks(object, ((u8 *)data->child_29C) + 0x10, 0.5f, 3.0f, -1);
            DeleteMoby(data->child_29C);
            data->child_29C = 0;
        }
        data->unk_290 = 0;
    }
    data->unk_290 = 0;
    damage = moby_apply_damage_to_object(object, (u8 *)data + 0x60, 0);
    if (damage) {
        u8 *attacker = data->unk_38;
        if (attacker) {
            s32 cls = *(s16 *)(attacker + 0xAA);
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
            data->unk_F4 = 0.837758183f;
            data->unk_F0 = 0;
            if (data->child_29C) {
                part_spawn_explosion_with_sparks(object, ((u8 *)data->child_29C) + 0x10, 0.5f, 3.0f, -1);
                DeleteMoby(data->child_29C);
                data->child_29C = 0;
            }
        }
        data->unk_290 = 0;
        ((u8 *)data)[0x57] = 0xD2;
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
        DeleteMoby(data->child_278);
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
        if (data->child_29C) {
            part_spawn_explosion_with_sparks(object, ((u8 *)data->child_29C) + 0x10, 0.5f, 3.0f, -1);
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

typedef int TI128 __attribute__((mode(TI)));

/* The flat quad the effect submits: four positions, four colours, four uv
   pairs and the four GS words (primitive, texture, mode, registers). */
typedef struct {
    TI128 position[4];
    u32 color[4];
    float uv[4][2];
    unsigned long primitive, texture, mode, registers;
} EffectQuad;

typedef struct {
    TI128 saved;
    EffectQuad quad;
    float a[4];
    float b[4];
    float c[4];
    TI128 corner;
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

    quad_frame.saved = *(TI128 *)q;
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

    quad_frame.saved = *(TI128 *)q;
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
