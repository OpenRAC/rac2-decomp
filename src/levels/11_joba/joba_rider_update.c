#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RiderVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 pad_2A[0x4];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x3];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 pad_3C[0xC];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0xC];
    /* 0x57 */ u8 unk_57;
    /* 0x58 */ u8 pad_58[0x18];
    /* 0x70 */ u8 unk_70;
    /* 0x71 */ u8 unk_71;
    /* 0x72 */ u8 unk_72;
    /* 0x73 */ u8 pad_73[0x3];
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 pad_77[0x5];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0xC];
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ u8 pad_BC[0x10];
    /* 0xCC */ u8 unk_CC;
    /* 0xCD */ u8 unk_CD;
    /* 0xCE */ u8 unk_CE;
    /* 0xCF */ u8 unk_CF;
    /* 0xD0 */ u8 pad_D0[0x2];
    /* 0xD2 */ u8 unk_D2;
    /* 0xD3 */ u8 unk_D3;
    /* 0xD4 */ u8 pad_D4[0x8];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ u8 pad_E0[0x10];
    /* 0xF0 */ f32 unk_F0;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ u8 pad_F8[0x14];
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ u8 pad_110[0x10];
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
    /* 0x258 */ f32 near_distance;
    /* 0x25C */ f32 far_distance;
    /* 0x260 */ u8 pad_260[0x4];
    /* 0x264 */ s16 unk_264;
    /* 0x266 */ u8 pad_266[0x6];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ void *mount;
    /* 0x278 */ void *child_278;
    /* 0x27C */ u8 pad_27C[0x4];
    /* 0x280 */ void *child_280;
    /* 0x284 */ u8 pad_284[0x4];
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 pad_294[0x4];
    /* 0x298 */ f32 angle;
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
    /* 0x56C */ u8 pad_56C[0xC];
    /* 0x578 */ s32 unk_578;
    /* 0x57C */ s32 unk_57C;
} RiderVars;

typedef unsigned int QuadWord __attribute__((mode(TI)));
typedef union { QuadWord word; float v[4]; } Vector;

extern int g_active_rider_count;
extern int g_enemy_spawn_enabled __attribute__((sda));
extern int g_arena_progress_level __attribute__((sda));
extern char *g_moby_l11_table;
extern int g_tribe_group_limit;
extern unsigned short *g_group_id_lists[];
extern Vector g_camera_l11_position;
extern char g_str_rider_debug_index[], g_str_debug_rider[];
extern float coll_probe_ground_height_below(void *, int, float);
extern int FloatToInt(float);
extern int path_build_route_nodes(void *, int, void *, int);
extern void STUB_printf(const char *, ...);
extern float math_random_signed_float_range(float, float);
extern int math_random_int_below(int);
extern void moby_set_flag_bit(unsigned char *, int);
extern void moby_set_controller_speed_limits(unsigned char *, float, float, float, float);
extern void moby_set_state(unsigned char *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern void func_002A0F48(void *);
extern void moby_copy_joint_transform_to_object(void *, void *, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern void DeleteMoby(void *);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern int moby_apply_damage_to_object(void *, void *, int);
extern void part_l04_spawn_spinning_pairs(void *, int);
extern void gfx_start_color_fade(int, char *);
extern void tribesman_alert_group(void *);
extern int moby_count_group_not_in_state(int, int);
extern int hero_check_distance_zones(void *, int *, int, int, void *, float, float);
extern void SetDeathBits(void *, int, int);

/* A group's ID list entry names an object; bit 15 only marks the list's last entry. */
static inline int group_entry_id(unsigned short *entry)
{
    return *entry & 0x7fff;
}

/* Returns the moby at the given index in the level's moby table, whose entries are 0x100 bytes
   each. */
static inline char *moby_at(int id)
{
    return g_moby_l11_table + id * 0x100;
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
    Vector hit_position;
    RiderVars *pvars = moby->pvars;
    char *other_pvars;
    int route_node_count, kind, hit_result;
    float angle, ground_height;

    if (moby->state == 0) {
        moby->update_dist = 0x80;
        ++g_active_rider_count;
        pvars->unk_18 = &pvars->unk_140;
        moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        pvars->unk_554 = 0;
        pvars->unk_560 = 0;
        pvars->unk_568 = 0;
        pvars->unk_48 = FloatToInt(20.0f);
        pvars->unk_4A = FloatToInt(14.0f);
        if (pvars->unk_528 != 0) {
            route_node_count = path_build_route_nodes(moby, pvars->unk_524, (char *)pvars + 0x320, 16);
            pvars->unk_520 = route_node_count;
            STUB_printf(g_str_rider_debug_index, route_node_count);
        }
        angle = pvars->angle;
        if (angle == 0.0f) {
            pvars->angle = 0.017453294f * math_random_signed_float_range(15.0f, 25.0f);
        } else {
            pvars->angle = angle * 0.017453294f;
        }
        if (math_random_int_below(2) == 1) {
            moby->flags |= 0x8000;
            moby_set_flag_bit(moby, 1);
        }
        pvars->unk_70 = 0x24;
        pvars->unk_A8 = 4;
        pvars->unk_71 = 0x16;
        pvars->unk_72 = 0x13;
        pvars->unk_76 = 0x14;
        pvars->unk_7C = 0.20000001788139343262f;
        pvars->unk_80 = 0.125f;
        pvars->unk_84 = 0.0055555556900799274445f;
        pvars->unk_88 = 0.0097222225740551948547f;
        pvars->unk_8C = 0.0041666668839752674103f;
        pvars->unk_CC = 5;
        pvars->unk_CD = 10;
        pvars->unk_CE = 8;
        pvars->unk_CF = 15;
        pvars->unk_D2 = 6;
        pvars->unk_D3 = 11;
        pvars->unk_10C = 0.5f;
        pvars->unk_B8 = 0.18000000715255737305f;
        pvars->unk_90 = 0.75f;
        pvars->unk_94 = 0.75f;
        pvars->unk_9C = 0.0f;
        if (pvars->unk_57C != -1) pvars->unk_DC = pvars->unk_57C;
        pvars->unk_188 = (char *)pvars + 0x2a0;
        pvars->unk_174 = 0.25f;
        pvars->unk_140 = 0.75f;
        pvars->unk_144 = 0.75f;
        pvars->unk_148 = 0.60000002384185791016f;
        pvars->unk_14C = 0.60000002384185791016f;
        if (pvars->unk_288 != -1) pvars->unk_17C = pvars->unk_288;
        pvars->unk_150 = 1.5533431768417358398f;
        pvars->unk_170 = 1.4835300445556640625f;
        pvars->unk_16C = 0.0013888889225199818611f;
        moby_set_controller_speed_limits(moby, 0.0015277778729796409607f, 0.04583333432674407959f,
                     0.0011635529808700084686f, 0.10471977293491363525f);
        pvars->unk_28C = (float)pvars->unk_34;
        pvars->unk_28 = 3;
        pvars->unk_29 = 1;
        pvars->unk_30 = 0.75f;
        pvars->unk_2E = 1;
        if (pvars->unk_26C != 0) {
            char *mount;
            moby_set_state(moby, 1, 5);
            if (pvars->unk_270 != -1) {
                mount = (char *)(g_moby_l11_table + pvars->unk_270 * 0x100);
                pvars->mount = mount;
                qcopy(moby->position, mount + 0x10);
                qcopy((char *)(moby)+0xf0, mount + 0xf0);
                moby->collision = 0;
                moby->flags &= 0xafff;
                *(char **)((u8 *)*(char **)((u8 *)((char *)pvars->mount) + 0x68) + 0x27c) = (char *)moby;
                pvars->child_280 = CreateMoby(0x911 /* moby class 2321 */);
                if (pvars->child_280 == 0) return 1;
                *(unsigned char *)((u8 *)((char *)pvars->child_280) + 0x30) = moby->update_dist;
                *(unsigned char *)((u8 *)((char *)pvars->child_280) + 0x31) = 0;
                func_002A0F48(pvars->child_280);
                {
                    char *child = pvars->child_280;
                    qcopy(child + 0x10, moby->position);
                    *(float *)((u8 *)child + 0x18) += 0.75f;
                }
                pvars->child_278 = CreateMoby(0xff9 /* moby class 4089 */);
                if (pvars->child_278 == 0) return 1;
                *(unsigned char *)((u8 *)((char *)pvars->child_278) + 0x30) = moby->update_dist;
                *(unsigned short *)((u8 *)((char *)pvars->child_278) + 0x32) = (unsigned short)moby->draw_dist;
                *(unsigned char *)((u8 *)((char *)pvars->child_278) + 0x31) = 1;
                *(long *)(((char *)pvars->child_278) + 0x38) = moby->light;
                func_002A0F48(pvars->child_278);
                moby_copy_joint_transform_to_object(moby, pvars->child_278, 1, 0);
                pvars->unk_290 = 0;
            } else {
                STUB_printf(g_str_debug_rider);
                --g_active_rider_count;
                pvars->unk_26C = 0;
                moby_set_state(moby, 4, 0);
                return 1;
            }
        } else {
            moby_set_state(moby, 4, 0);
            if (moby->next_seq != 0x24) anim_start_blended(moby, 0x24, 0, 0);
            kind = pvars->unk_540;
            if (kind == 1) {
                pvars->unk_55C = g_moby_l11_table + pvars->unk_544 * 0x100;
                moby_set_state(moby, 5, 0);
                if (moby->next_seq != 0x1c) anim_start_blended(moby, 0x1c, 0, 0);
            } else if (kind == 2) {
                pvars->unk_55C = g_moby_l11_table + pvars->unk_544 * 0x100;
                moby_set_state(moby, 5, 0);
                if (moby->next_seq != 0x1e) anim_start_blended(moby, 0x1e, 5, 0);
            } else if (kind == 3) {
                unsigned short *ids;
                Moby *candidate;
                ids = g_group_id_lists[moby->group];
                for (;;) {
                    candidate = moby_at(group_entry_id(ids));
                    if (moby_state(candidate) >= 0 && moby_class(candidate) == MOBY_CLASS_JOBA_TRIBESMAN &&
                        rider_kind(candidate) == 1) {
                        pvars->unk_55C = candidate;
                        break;
                    }
                    if (*(short *)ids < 0) break;
                    ++ids;
                }
                moby_set_state(moby, 5, 0);
                if (moby->next_seq != 0x1e) anim_start_blended(moby, 0x1e, 0, 0);
            } else if (pvars->unk_54C != -1) {
                moby_set_state(moby, 0xe, 0);
                if (moby->next_seq != 0x10) anim_start_blended(moby, 0x10, 0, 0);
                if (pvars->unk_578 != 0) moby_set_state(moby, 0xf, 0);
            }
            pvars->child_29C = CreateMoby(0x9ac /* moby class 2476 */);
            if (pvars->child_29C == 0) return 1;
            *(unsigned char *)((u8 *)((char *)pvars->child_29C) + 0x30) = moby->update_dist;
            *(unsigned short *)((u8 *)((char *)pvars->child_29C) + 0x32) = (unsigned short)moby->draw_dist;
            *(unsigned char *)((u8 *)((char *)pvars->child_29C) + 0x31) = 1;
            *(long *)(((char *)pvars->child_29C) + 0x38) = moby->light;
            func_002A0F48(pvars->child_29C);
            *(int *)((u8 *)((char *)pvars->child_29C) + 0x98) = 0;
            moby_copy_joint_transform_to_object(moby, pvars->child_29C, 3, 0);
        }
        if (pvars->unk_270 != -1 && pvars->child_278 == 0) {
            pvars->child_278 = CreateMoby(0xff9 /* moby class 4089 */);
            if (pvars->child_278 == 0) return 1;
            *(unsigned char *)((u8 *)((char *)pvars->child_278) + 0x30) = moby->update_dist;
            *(unsigned short *)((u8 *)((char *)pvars->child_278) + 0x32) = (unsigned short)moby->draw_dist;
            *(unsigned char *)((u8 *)((char *)pvars->child_278) + 0x31) = 1;
            *(long *)(((char *)pvars->child_278) + 0x38) = moby->light;
            func_002A0F48(pvars->child_278);
            moby_copy_joint_transform_to_object(moby, pvars->child_278, 1, 0);
            pvars->unk_290 = 0;
        }
        qcopy((char *)(pvars)+0x110, moby->position);
        pvars->unk_120 = 1.0f;
        pvars->unk_12C = 8.0f;
        pvars->unk_130 = 10.0f;
    }
    if (moby->in_view != 0 && fast_vec_dist(moby->position, &g_camera_l11_position) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 0x16;
    }
    if (pvars->unk_2E == 2) {
        if (pvars->child_29C != 0) {
            DeleteMoby(pvars->child_29C);
            pvars->child_29C = 0;
        }
        if (pvars->child_278 != 0) {
            DeleteMoby(pvars->child_278);
            pvars->child_278 = 0;
        }
        if (pvars->child_280 != 0) {
            DeleteMoby(pvars->child_280);
            pvars->child_280 = 0;
        }
        if (moby->unk_BC == 1) {
            char *damaged = (char *)(g_moby_l11_table + pvars->unk_548 * 0x100);
            if (*(unsigned char *)((u8 *)damaged + 0x20) != 5) {
                *(unsigned char *)((u8 *)damaged + 0x20) = 4;
                anim_start_blended(damaged, 0, 0, 5);
                *(float *)((u8 *)damaged + 0x48) = 1.0f;
                moby->anim_speed = 1.0f;
                moby->unk_BC = 0;
            }
        }
        return 1;
    }
    if (pvars->child_29C != 0) moby_copy_joint_transform_to_object(moby, pvars->child_29C, 3, 0);
    if (pvars->unk_20 <= 1.0f) {
        if (pvars->child_29C != 0) {
            part_spawn_explosion_with_sparks(moby, ((char *)pvars->child_29C) + 0x10, -1, 0.5f, 3.0f);
            DeleteMoby(pvars->child_29C);
            pvars->child_29C = 0;
        }
        pvars->unk_290 = 0;
    }
    hit_result = moby_apply_damage_to_object(moby, (char *)pvars + 0x60, pvars->unk_290);
    if (hit_result != 0) {
        char *attacker = pvars->unk_38;
        if (attacker != 0) {
            kind = *(short *)((u8 *)attacker + 0xaa);
            if (kind != 0x47 /* moby class 71 */ && kind != 0xdd9 /* moby class 3545 */ && kind != 0xd1b /* moby class 3355 */ && kind != 0xce7 /* moby class 3303 */ && kind != MOBY_CLASS_JOBIAN_SAUR_BEAST && kind != 0)
                g_enemy_spawn_enabled = 0;
        }
        if (moby->unk_BC == 1 && hit_result != 1) {
            char *damaged = (char *)(g_moby_l11_table + pvars->unk_548 * 0x100);
            if (*(unsigned char *)((u8 *)damaged + 0x20) != 5) {
                *(unsigned char *)((u8 *)damaged + 0x20) = 4;
                anim_start_blended(damaged, 0, 0, 5);
                *(float *)((u8 *)damaged + 0x48) = 1.0f;
                moby->anim_speed = 1.0f;
                moby->unk_BC = 0;
            }
        }
        if (moby->anim_speed != 1.0f) moby->anim_speed = 1.0f;
        if (pvars->unk_290 != 0) {
            moby_transform_joint_to_world((char *)moby, 3, (char *)&hit_position);
            part_l04_spawn_spinning_pairs(&hit_position, 8);
        }
        if (hit_result == 5) {
            pvars->unk_F4 = 0.83775818347930908203f;
            pvars->unk_F0 = 0.0f;
            if (pvars->child_29C != 0) {
                part_spawn_explosion_with_sparks(moby, ((char *)pvars->child_29C) + 0x10, -1, 0.5f, 3.0f);
                DeleteMoby(pvars->child_29C);
                pvars->child_29C = 0;
            }
        }
        pvars->unk_290 = 0;
        pvars->unk_57 = 0xd2;
        gfx_start_color_fade((int)moby, (char *)pvars + 0x50);
        if (moby->behavior != 2) tribesman_alert_group(moby);
        if ((unsigned int)(hit_result - 4) < 2 && g_tribe_group_limit >= moby->group &&
            moby_count_group_not_in_state(moby->group, -1) >= 2) {
            unsigned short *ids;
            unsigned short id;
            ids = g_group_id_lists[moby->group];
            do {
                Moby *candidate;
                id = *ids;
                candidate = (char *)(g_moby_l11_table + (id & 0x7fff) * 0x100);
                if (candidate->oclass == MOBY_CLASS_JOBA_TRIBESMAN && *(int *)((u8 *)((char *)candidate->pvars) + 0x294) == 0) {
                    *(int *)((u8 *)((char *)candidate->pvars) + 0x294) = 1;
                    break;
                }
                ++ids;
            } while ((short)id >= 0);
        }
    }
    if (pvars->child_278 != 0 && pvars->unk_270 != -1)
        moby_copy_joint_transform_to_object(moby, pvars->child_278, 1, 0);
    pvars->unk_264 = hero_check_distance_zones(moby, (int *)((char *)pvars + 0x268), pvars->unk_250,
                                    pvars->unk_254, 0, pvars->near_distance, pvars->far_distance);
    if (moby->behavior != 4 && moby->state != 0x25) {
        float ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        float drop = 0.31333333253860473633f;
        float height = moby->position[2] - drop;
        moby->position[2] = height;
        if (height < ground) moby->position[2] = ground;
    }
    ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
    if (moby->position[2] - ground_height > 20.0f && ground_height < moby->position[2] && moby->behavior != 5) {
        moby_set_state(moby, 0x25, 9);
        if (moby->next_seq != 0x23) anim_start_blended(moby, 0x23, 0, 10);
    }
    if (moby->position[2] < 75.0f && g_arena_progress_level >= 6) {
        SetDeathBits(moby, 0, 3);
        if (g_tribe_group_limit >= moby->group && moby_count_group_not_in_state(moby->group, -1) >= 2) {
            unsigned short *ids;
            unsigned short id;
            ids = g_group_id_lists[moby->group];
            do {
                char *member;
                id = *ids;
                member = g_moby_l11_table + (id & 0x7fff) * 0x100;
                other_pvars = *(char **)((u8 *)member + 0x68);
                if (*(int *)((u8 *)other_pvars + 0x294) == 0) {
                    *(int *)((u8 *)other_pvars + 0x294) = 1;
                    break;
                }
                ++ids;
            } while ((short)id >= 0);
        }
        if (pvars->child_29C != 0) {
            part_spawn_explosion_with_sparks(moby, ((char *)pvars->child_29C) + 0x10, -1, 0.5f, 3.0f);
            DeleteMoby(pvars->child_29C);
            pvars->child_29C = 0;
        }
        --g_active_rider_count;
        return 1;
    }
    return 0;
}
