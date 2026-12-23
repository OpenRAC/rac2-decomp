#include "common.h"

typedef unsigned int QuadWord __attribute__((mode(TI)));
typedef union { QuadWord word; float v[4]; } Vector;
#define BYTE(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define SIGNED_BYTE(p, o) (*(signed char *)((char *)(p) + (o)))
#define HALF(p, o) (*(short *)((char *)(p) + (o)))
#define UHALF(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define WORD(p, o) (*(int *)((char *)(p) + (o)))
#define REAL(p, o) (*(float *)((char *)(p) + (o)))
#define POINTER(p, o) (*(char **)((char *)(p) + (o)))
#define QUAD(p, o) (*(QuadWord *)((char *)(p) + (o)))

extern int g_active_rider_count;
extern int g_enemy_spawn_enabled __attribute__((sda));
extern int g_arena_progress_level __attribute__((sda));
extern char *g_moby_l11_table;
extern int g_tribe_group_limit;
extern unsigned short *g_group_id_lists[];
extern Vector g_hero_l11_position;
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
extern char *CreateMoby(int);
extern void func_002A0F48(void *);
extern void moby_copy_joint_transform_to_object(void *, void *, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern void moby_mark_spawned(void *);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern int moby_apply_damage_to_object(void *, void *, int);
extern void moby_transform_joint_to_world(char *, int, char *);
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
static inline signed char moby_state(char *moby)
{
    return SIGNED_BYTE(moby, 0x20);
}

/* Returns a moby's class number. */
static inline short moby_class(char *moby)
{
    return HALF(moby, 0xaa);
}

/* Returns a moby's pvars, its private data block. */
static inline char *moby_vars(char *moby)
{
    return POINTER(moby, 0x68);
}

/* Returns the role word in a tribesman's pvars: 1, 2 or 3 pick its part in the group's idle
   routine, where a 3 looks for a partner with role 1. */
static inline int rider_kind(char *moby)
{
    return WORD(moby_vars(moby), 0x540);
}

/* Initializes the rider, maintains its linked objects and handles damage/removal. */
/* Updates one Joba rider. On its first frame it sets up its fighting stats, mount and helper objects; every frame after it takes hits, calls its tribe to the fight, falls when it leaves the ground, and removes itself when it dies. */
int joba_rider_update(unsigned char *moby)
{
    Vector hit_position;
    char *pvars = POINTER(moby, 0x68);
    char *other_pvars;
    int route_node_count, kind, hit_result;
    float angle, ground_height;

    if (BYTE(moby, 0x20) == 0) {
        BYTE(moby, 0x30) = 0x80;
        ++g_active_rider_count;
        POINTER(pvars, 0x18) = pvars + 0x140;
        REAL(moby, 0x18) = coll_probe_ground_height_below(((char *)moby + 0x10), 0, 0.5f);
        WORD(pvars, 0x554) = 0;
        WORD(pvars, 0x560) = 0;
        WORD(pvars, 0x568) = 0;
        BYTE(pvars, 0x48) = FloatToInt(20.0f);
        BYTE(pvars, 0x4a) = FloatToInt(14.0f);
        if (WORD(pvars, 0x528) != 0) {
            route_node_count = path_build_route_nodes(moby, WORD(pvars, 0x524), pvars + 0x320, 16);
            WORD(pvars, 0x520) = route_node_count;
            STUB_printf(g_str_rider_debug_index, route_node_count);
        }
        angle = REAL(pvars, 0x298);
        if (angle == 0.0f) {
            REAL(pvars, 0x298) = 0.017453294f * math_random_signed_float_range(15.0f, 25.0f);
        } else {
            REAL(pvars, 0x298) = angle * 0.017453294f;
        }
        if (math_random_int_below(2) == 1) {
            UHALF(moby, 0x34) |= 0x8000;
            moby_set_flag_bit(moby, 1);
        }
        BYTE(pvars, 0x70) = 0x24;
        WORD(pvars, 0xa8) = 4;
        BYTE(pvars, 0x71) = 0x16;
        BYTE(pvars, 0x72) = 0x13;
        BYTE(pvars, 0x76) = 0x14;
        REAL(pvars, 0x7c) = 0.20000001788139343262f;
        REAL(pvars, 0x80) = 0.125f;
        REAL(pvars, 0x84) = 0.0055555556900799274445f;
        REAL(pvars, 0x88) = 0.0097222225740551948547f;
        REAL(pvars, 0x8c) = 0.0041666668839752674103f;
        BYTE(pvars, 0xcc) = 5;
        BYTE(pvars, 0xcd) = 10;
        BYTE(pvars, 0xce) = 8;
        BYTE(pvars, 0xcf) = 15;
        BYTE(pvars, 0xd2) = 6;
        BYTE(pvars, 0xd3) = 11;
        REAL(pvars, 0x10c) = 0.5f;
        REAL(pvars, 0xb8) = 0.18000000715255737305f;
        REAL(pvars, 0x90) = 0.75f;
        REAL(pvars, 0x94) = 0.75f;
        REAL(pvars, 0x9c) = 0.0f;
        if (WORD(pvars, 0x57c) != -1) WORD(pvars, 0xdc) = WORD(pvars, 0x57c);
        POINTER(pvars, 0x188) = pvars + 0x2a0;
        REAL(pvars, 0x174) = 0.25f;
        REAL(pvars, 0x140) = 0.75f;
        REAL(pvars, 0x144) = 0.75f;
        REAL(pvars, 0x148) = 0.60000002384185791016f;
        REAL(pvars, 0x14c) = 0.60000002384185791016f;
        if (WORD(pvars, 0x288) != -1) WORD(pvars, 0x17c) = WORD(pvars, 0x288);
        REAL(pvars, 0x150) = 1.5533431768417358398f;
        REAL(pvars, 0x170) = 1.4835300445556640625f;
        REAL(pvars, 0x16c) = 0.0013888889225199818611f;
        moby_set_controller_speed_limits(moby, 0.0015277778729796409607f, 0.04583333432674407959f,
                     0.0011635529808700084686f, 0.10471977293491363525f);
        REAL(pvars, 0x28c) = (float)BYTE(pvars, 0x34);
        BYTE(pvars, 0x28) = 3;
        BYTE(pvars, 0x29) = 1;
        REAL(pvars, 0x30) = 0.75f;
        BYTE(pvars, 0x2e) = 1;
        if (WORD(pvars, 0x26c) != 0) {
            char *mount;
            moby_set_state(moby, 1, 5);
            if (WORD(pvars, 0x270) != -1) {
                mount = (char *)(g_moby_l11_table + WORD(pvars, 0x270) * 0x100);
                POINTER(pvars, 0x274) = mount;
                qcopy(((char *)moby + 0x10), mount + 0x10);
                qcopy((char *)(moby)+0xf0, mount + 0xf0);
                WORD(moby, 0x98) = 0;
                UHALF(moby, 0x34) &= 0xafff;
                POINTER(POINTER(POINTER(pvars, 0x274), 0x68), 0x27c) = (char *)moby;
                POINTER(pvars, 0x280) = CreateMoby(0x911 /* moby class 2321 */);
                if (POINTER(pvars, 0x280) == 0) return 1;
                BYTE(POINTER(pvars, 0x280), 0x30) = BYTE(moby, 0x30);
                BYTE(POINTER(pvars, 0x280), 0x31) = 0;
                func_002A0F48(POINTER(pvars, 0x280));
                {
                    char *child = POINTER(pvars, 0x280);
                    qcopy(child + 0x10, ((char *)moby + 0x10));
                    REAL(child, 0x18) += 0.75f;
                }
                POINTER(pvars, 0x278) = CreateMoby(0xff9 /* moby class 4089 */);
                if (POINTER(pvars, 0x278) == 0) return 1;
                BYTE(POINTER(pvars, 0x278), 0x30) = BYTE(moby, 0x30);
                UHALF(POINTER(pvars, 0x278), 0x32) = UHALF(moby, 0x32);
                BYTE(POINTER(pvars, 0x278), 0x31) = 1;
                *(long *)(POINTER(pvars, 0x278) + 0x38) = *(long *)(moby + 0x38);
                func_002A0F48(POINTER(pvars, 0x278));
                moby_copy_joint_transform_to_object(moby, POINTER(pvars, 0x278), 1, 0);
                WORD(pvars, 0x290) = 0;
            } else {
                STUB_printf(g_str_debug_rider);
                --g_active_rider_count;
                WORD(pvars, 0x26c) = 0;
                moby_set_state(moby, 4, 0);
                return 1;
            }
        } else {
            moby_set_state(moby, 4, 0);
            if (BYTE(moby, 0x43) != 0x24) anim_start_blended(moby, 0x24, 0, 0);
            kind = WORD(pvars, 0x540);
            if (kind == 1) {
                POINTER(pvars, 0x55c) = g_moby_l11_table + WORD(pvars, 0x544) * 0x100;
                moby_set_state(moby, 5, 0);
                if (BYTE(moby, 0x43) != 0x1c) anim_start_blended(moby, 0x1c, 0, 0);
            } else if (kind == 2) {
                POINTER(pvars, 0x55c) = g_moby_l11_table + WORD(pvars, 0x544) * 0x100;
                moby_set_state(moby, 5, 0);
                if (BYTE(moby, 0x43) != 0x1e) anim_start_blended(moby, 0x1e, 5, 0);
            } else if (kind == 3) {
                unsigned short *ids;
                char *candidate;
                ids = g_group_id_lists[BYTE(moby, 0x21)];
                for (;;) {
                    candidate = moby_at(group_entry_id(ids));
                    if (moby_state(candidate) >= 0 && moby_class(candidate) == MOBY_CLASS_JOBA_TRIBESMAN &&
                        rider_kind(candidate) == 1) {
                        POINTER(pvars, 0x55c) = candidate;
                        break;
                    }
                    if (*(short *)ids < 0) break;
                    ++ids;
                }
                moby_set_state(moby, 5, 0);
                if (BYTE(moby, 0x43) != 0x1e) anim_start_blended(moby, 0x1e, 0, 0);
            } else if (WORD(pvars, 0x54c) != -1) {
                moby_set_state(moby, 0xe, 0);
                if (BYTE(moby, 0x43) != 0x10) anim_start_blended(moby, 0x10, 0, 0);
                if (WORD(pvars, 0x578) != 0) moby_set_state(moby, 0xf, 0);
            }
            POINTER(pvars, 0x29c) = CreateMoby(0x9ac /* moby class 2476 */);
            if (POINTER(pvars, 0x29c) == 0) return 1;
            BYTE(POINTER(pvars, 0x29c), 0x30) = BYTE(moby, 0x30);
            UHALF(POINTER(pvars, 0x29c), 0x32) = UHALF(moby, 0x32);
            BYTE(POINTER(pvars, 0x29c), 0x31) = 1;
            *(long *)(POINTER(pvars, 0x29c) + 0x38) = *(long *)(moby + 0x38);
            func_002A0F48(POINTER(pvars, 0x29c));
            WORD(POINTER(pvars, 0x29c), 0x98) = 0;
            moby_copy_joint_transform_to_object(moby, POINTER(pvars, 0x29c), 3, 0);
        }
        if (WORD(pvars, 0x270) != -1 && POINTER(pvars, 0x278) == 0) {
            POINTER(pvars, 0x278) = CreateMoby(0xff9 /* moby class 4089 */);
            if (POINTER(pvars, 0x278) == 0) return 1;
            BYTE(POINTER(pvars, 0x278), 0x30) = BYTE(moby, 0x30);
            UHALF(POINTER(pvars, 0x278), 0x32) = UHALF(moby, 0x32);
            BYTE(POINTER(pvars, 0x278), 0x31) = 1;
            *(long *)(POINTER(pvars, 0x278) + 0x38) = *(long *)(moby + 0x38);
            func_002A0F48(POINTER(pvars, 0x278));
            moby_copy_joint_transform_to_object(moby, POINTER(pvars, 0x278), 1, 0);
            WORD(pvars, 0x290) = 0;
        }
        qcopy((char *)(pvars)+0x110, ((char *)moby + 0x10));
        REAL(pvars, 0x120) = 1.0f;
        REAL(pvars, 0x12c) = 8.0f;
        REAL(pvars, 0x130) = 10.0f;
    }
    if (BYTE(moby, 0x31) != 0 && fast_vec_dist(((char *)moby + 0x10), &g_hero_l11_position) < 24.0f) {
        moby_update_ground_check(moby);
        BYTE(moby, 0x6f) = 0x16;
    }
    if (BYTE(pvars, 0x2e) == 2) {
        if (POINTER(pvars, 0x29c) != 0) {
            moby_mark_spawned(POINTER(pvars, 0x29c));
            POINTER(pvars, 0x29c) = 0;
        }
        if (POINTER(pvars, 0x278) != 0) {
            moby_mark_spawned(POINTER(pvars, 0x278));
            POINTER(pvars, 0x278) = 0;
        }
        if (POINTER(pvars, 0x280) != 0) {
            moby_mark_spawned(POINTER(pvars, 0x280));
            POINTER(pvars, 0x280) = 0;
        }
        if (BYTE(moby, 0xbc) == 1) {
            char *damaged = (char *)(g_moby_l11_table + WORD(pvars, 0x548) * 0x100);
            if (BYTE(damaged, 0x20) != 5) {
                BYTE(damaged, 0x20) = 4;
                anim_start_blended(damaged, 0, 0, 5);
                REAL(damaged, 0x48) = 1.0f;
                REAL(moby, 0x48) = 1.0f;
                BYTE(moby, 0xbc) = 0;
            }
        }
        return 1;
    }
    if (POINTER(pvars, 0x29c) != 0) moby_copy_joint_transform_to_object(moby, POINTER(pvars, 0x29c), 3, 0);
    if (REAL(pvars, 0x20) <= 1.0f) {
        if (POINTER(pvars, 0x29c) != 0) {
            part_spawn_explosion_with_sparks(moby, POINTER(pvars, 0x29c) + 0x10, -1, 0.5f, 3.0f);
            moby_mark_spawned(POINTER(pvars, 0x29c));
            POINTER(pvars, 0x29c) = 0;
        }
        WORD(pvars, 0x290) = 0;
    }
    hit_result = moby_apply_damage_to_object(moby, pvars + 0x60, WORD(pvars, 0x290));
    if (hit_result != 0) {
        char *attacker = POINTER(pvars, 0x38);
        if (attacker != 0) {
            kind = HALF(attacker, 0xaa);
            if (kind != 0x47 /* moby class 71 */ && kind != 0xdd9 /* moby class 3545 */ && kind != 0xd1b /* moby class 3355 */ && kind != 0xce7 /* moby class 3303 */ && kind != MOBY_CLASS_JOBIAN_SAUR_BEAST && kind != 0)
                g_enemy_spawn_enabled = 0;
        }
        if (BYTE(moby, 0xbc) == 1 && hit_result != 1) {
            char *damaged = (char *)(g_moby_l11_table + WORD(pvars, 0x548) * 0x100);
            if (BYTE(damaged, 0x20) != 5) {
                BYTE(damaged, 0x20) = 4;
                anim_start_blended(damaged, 0, 0, 5);
                REAL(damaged, 0x48) = 1.0f;
                REAL(moby, 0x48) = 1.0f;
                BYTE(moby, 0xbc) = 0;
            }
        }
        if (REAL(moby, 0x48) != 1.0f) REAL(moby, 0x48) = 1.0f;
        if (WORD(pvars, 0x290) != 0) {
            moby_transform_joint_to_world((char *)moby, 3, (char *)&hit_position);
            part_l04_spawn_spinning_pairs(&hit_position, 8);
        }
        if (hit_result == 5) {
            REAL(pvars, 0xf4) = 0.83775818347930908203f;
            REAL(pvars, 0xf0) = 0.0f;
            if (POINTER(pvars, 0x29c) != 0) {
                part_spawn_explosion_with_sparks(moby, POINTER(pvars, 0x29c) + 0x10, -1, 0.5f, 3.0f);
                moby_mark_spawned(POINTER(pvars, 0x29c));
                POINTER(pvars, 0x29c) = 0;
            }
        }
        WORD(pvars, 0x290) = 0;
        BYTE(pvars, 0x57) = 0xd2;
        gfx_start_color_fade((int)moby, pvars + 0x50);
        if (BYTE(moby, 0x95) != 2) tribesman_alert_group(moby);
        if ((unsigned int)(hit_result - 4) < 2 && g_tribe_group_limit >= BYTE(moby, 0x21) &&
            moby_count_group_not_in_state(BYTE(moby, 0x21), -1) >= 2) {
            unsigned short *ids;
            unsigned short id;
            ids = g_group_id_lists[BYTE(moby, 0x21)];
            do {
                char *candidate;
                id = *ids;
                candidate = (char *)(g_moby_l11_table + (id & 0x7fff) * 0x100);
                if (HALF(candidate, 0xaa) == MOBY_CLASS_JOBA_TRIBESMAN && WORD(POINTER(candidate, 0x68), 0x294) == 0) {
                    WORD(POINTER(candidate, 0x68), 0x294) = 1;
                    break;
                }
                ++ids;
            } while ((short)id >= 0);
        }
    }
    if (POINTER(pvars, 0x278) != 0 && WORD(pvars, 0x270) != -1)
        moby_copy_joint_transform_to_object(moby, POINTER(pvars, 0x278), 1, 0);
    HALF(pvars, 0x264) = hero_check_distance_zones(moby, (int *)(pvars + 0x268), WORD(pvars, 0x250),
                                    WORD(pvars, 0x254), 0, REAL(pvars, 0x258), REAL(pvars, 0x25c));
    if (BYTE(moby, 0x95) != 4 && BYTE(moby, 0x20) != 0x25) {
        float ground = coll_probe_ground_height_below(((char *)moby + 0x10), 0, 0.5f);
        float drop = 0.31333333253860473633f;
        float height = REAL(moby, 0x18) - drop;
        REAL(moby, 0x18) = height;
        if (height < ground) REAL(moby, 0x18) = ground;
    }
    ground_height = coll_probe_ground_height_below(((char *)moby + 0x10), 0, 0.5f);
    if (REAL(moby, 0x18) - ground_height > 20.0f && ground_height < REAL(moby, 0x18) && BYTE(moby, 0x95) != 5) {
        moby_set_state(moby, 0x25, 9);
        if (BYTE(moby, 0x43) != 0x23) anim_start_blended(moby, 0x23, 0, 10);
    }
    if (REAL(moby, 0x18) < 75.0f && g_arena_progress_level >= 6) {
        SetDeathBits(moby, 0, 3);
        if (g_tribe_group_limit >= BYTE(moby, 0x21) && moby_count_group_not_in_state(BYTE(moby, 0x21), -1) >= 2) {
            unsigned short *ids;
            unsigned short id;
            ids = g_group_id_lists[BYTE(moby, 0x21)];
            do {
                char *member;
                id = *ids;
                member = g_moby_l11_table + (id & 0x7fff) * 0x100;
                other_pvars = POINTER(member, 0x68);
                if (WORD(other_pvars, 0x294) == 0) {
                    WORD(other_pvars, 0x294) = 1;
                    break;
                }
                ++ids;
            } while ((short)id >= 0);
        }
        if (POINTER(pvars, 0x29c) != 0) {
            part_spawn_explosion_with_sparks(moby, POINTER(pvars, 0x29c) + 0x10, -1, 0.5f, 3.0f);
            moby_mark_spawned(POINTER(pvars, 0x29c));
            POINTER(pvars, 0x29c) = 0;
        }
        --g_active_rider_count;
        return 1;
    }
    return 0;
}
