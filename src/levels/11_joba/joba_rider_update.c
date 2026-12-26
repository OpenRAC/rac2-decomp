#include "common.h"
#include "pvars/joba_tribesman.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_active_rider_count;
extern int g_enemy_spawn_enabled __attribute__((sda));
extern int g_arena_progress_level __attribute__((sda));
extern char *g_moby_l11_table;
extern int g_tribe_group_limit;
extern unsigned short *g_group_id_lists[];
extern Vec4 g_camera_l11_position;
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
    Vec4 hit_position;
    JobaTribesmanVars *pvars = moby->pvars;
    char *other_pvars;
    int route_node_count, kind, hit_result;
    float angle, ground_height;

    if (moby->state == 0) {
        moby->update_dist = 0x80;
        ++g_active_rider_count;
        pvars->blocks.move = &pvars->move.radius;
        moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        *(s32 *)&pvars->unk_554 = 0;
        pvars->unk_560 = 0;
        pvars->unk_568 = 0;
        pvars->info.look_range = FloatToInt(20.0f);
        pvars->info.look_height = FloatToInt(14.0f);
        if (pvars->unk_528 != 0) {
            route_node_count = path_build_route_nodes(moby, pvars->unk_524, (char *)pvars + 0x320, 16);
            pvars->node_index = route_node_count;
            STUB_printf(g_str_rider_debug_index, route_node_count);
        }
        angle = pvars->angle_298;
        if (angle == 0.0f) {
            pvars->angle_298 = 0.017453294f * math_random_signed_float_range(15.0f, 25.0f);
        } else {
            pvars->angle_298 = angle * 0.017453294f;
        }
        if (math_random_int_below(2) == 1) {
            moby->flags |= 0x8000;
            moby_set_flag_bit(moby, 1);
        }
        pvars->reaction.state = 0x24;
        pvars->reaction.behavior = 4;
        pvars->reaction.small_anim = 0x16;
        pvars->reaction.big_anim = 0x13;
        pvars->reaction.death_anim = 0x14;
        pvars->reaction.speed = 0.20000001788139343262f;
        pvars->reaction.rise_speed = 0.125f;
        pvars->reaction.gravity = 0.0055555556900799274445f;
        pvars->reaction.fall_gravity = 0.0097222225740551948547f;
        pvars->reaction.drag = 0.0041666668839752674103f;
        pvars->reaction.small_top_time = 5;
        pvars->reaction.small_land_time = 10;
        pvars->reaction.big_top_time = 8;
        pvars->reaction.big_land_time = 15;
        pvars->reaction.death_top_time = 6;
        pvars->reaction.death_land_time = 11;
        pvars->reaction.special_damage = 0.5f;
        pvars->reaction.small_hit = 0.18000000715255737305f;
        pvars->reaction.radius = 0.75f;
        pvars->reaction.height = 0.75f;
        pvars->reaction.bounce = 0.0f;
        if (pvars->unk_57C != -1) pvars->reaction.area_path = pvars->unk_57C;
        pvars->move.body_turns[0] = (char *)pvars + 0x2a0;
        pvars->move.arrive_distance = 0.25f;
        pvars->move.radius = 0.75f;
        pvars->move.clearance = 0.75f;
        pvars->move.max_step_up = 0.60000002384185791016f;
        pvars->move.max_step_down = 0.60000002384185791016f;
        if (pvars->unk_288 != -1) pvars->move.area_path = pvars->unk_288;
        pvars->move.max_slope = 1.5533431768417358398f;
        pvars->move.walk_angle = 1.4835300445556640625f;
        pvars->move.gravity = 0.0013888889225199818611f;
        moby_set_controller_speed_limits(moby, 0.0015277778729796409607f, 0.04583333432674407959f,
                     0.0011635529808700084686f, 0.10471977293491363525f);
        pvars->unk_28C = (float)pvars->info.damage;
        pvars->info.weight = 3;
        pvars->info.unk_09 = 1;
        pvars->info.aim_height = 0.75f;
        pvars->info.morph = 1;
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
                if ((void *)pvars->child_280 == 0) return 1;
                *(unsigned char *)((u8 *)((char *)(void *)pvars->child_280) + 0x30) = moby->update_dist;
                *(unsigned char *)((u8 *)((char *)(void *)pvars->child_280) + 0x31) = 0;
                func_002A0F48((void *)pvars->child_280);
                {
                    char *child = (void *)pvars->child_280;
                    qcopy(child + 0x10, moby->position);
                    *(float *)((u8 *)child + 0x18) += 0.75f;
                }
                pvars->child_278 = CreateMoby(0xff9 /* moby class 4089 */);
                if ((void *)pvars->child_278 == 0) return 1;
                *(unsigned char *)((u8 *)((char *)(void *)pvars->child_278) + 0x30) = moby->update_dist;
                *(unsigned short *)((u8 *)((char *)(void *)pvars->child_278) + 0x32) = (unsigned short)moby->draw_dist;
                *(unsigned char *)((u8 *)((char *)(void *)pvars->child_278) + 0x31) = 1;
                *(long *)(((char *)(void *)pvars->child_278) + 0x38) = moby->light;
                func_002A0F48((void *)pvars->child_278);
                moby_copy_joint_transform_to_object(moby, (void *)pvars->child_278, 1, 0);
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
                pvars->target = g_moby_l11_table + pvars->unk_544 * 0x100;
                moby_set_state(moby, 5, 0);
                if (moby->next_seq != 0x1c) anim_start_blended(moby, 0x1c, 0, 0);
            } else if (kind == 2) {
                pvars->target = g_moby_l11_table + pvars->unk_544 * 0x100;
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
                        pvars->target = candidate;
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
            if ((void *)pvars->child_29C == 0) return 1;
            *(unsigned char *)((u8 *)((char *)(void *)pvars->child_29C) + 0x30) = moby->update_dist;
            *(unsigned short *)((u8 *)((char *)(void *)pvars->child_29C) + 0x32) = (unsigned short)moby->draw_dist;
            *(unsigned char *)((u8 *)((char *)(void *)pvars->child_29C) + 0x31) = 1;
            *(long *)(((char *)(void *)pvars->child_29C) + 0x38) = moby->light;
            func_002A0F48((void *)pvars->child_29C);
            *(int *)((u8 *)((char *)(void *)pvars->child_29C) + 0x98) = 0;
            moby_copy_joint_transform_to_object(moby, (void *)pvars->child_29C, 3, 0);
        }
        if (pvars->unk_270 != -1 && (void *)pvars->child_278 == 0) {
            pvars->child_278 = CreateMoby(0xff9 /* moby class 4089 */);
            if ((void *)pvars->child_278 == 0) return 1;
            *(unsigned char *)((u8 *)((char *)(void *)pvars->child_278) + 0x30) = moby->update_dist;
            *(unsigned short *)((u8 *)((char *)(void *)pvars->child_278) + 0x32) = (unsigned short)moby->draw_dist;
            *(unsigned char *)((u8 *)((char *)(void *)pvars->child_278) + 0x31) = 1;
            *(long *)(((char *)(void *)pvars->child_278) + 0x38) = moby->light;
            func_002A0F48((void *)pvars->child_278);
            moby_copy_joint_transform_to_object(moby, (void *)pvars->child_278, 1, 0);
            pvars->unk_290 = 0;
        }
        qcopy(pvars->unk_110, moby->position);
        pvars->unk_120 = 1.0f;
        pvars->unk_12C = 8.0f;
        pvars->unk_130 = 10.0f;
    }
    if (moby->in_view != 0 && fast_vec_dist(moby->position, &g_camera_l11_position) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 0x16;
    }
    if (pvars->info.morph == 2) {
        if ((void *)pvars->child_29C != 0) {
            DeleteMoby((void *)pvars->child_29C);
            pvars->child_29C = 0;
        }
        if ((void *)pvars->child_278 != 0) {
            DeleteMoby((void *)pvars->child_278);
            pvars->child_278 = 0;
        }
        if ((void *)pvars->child_280 != 0) {
            DeleteMoby((void *)pvars->child_280);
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
    if ((void *)pvars->child_29C != 0) moby_copy_joint_transform_to_object(moby, (void *)pvars->child_29C, 3, 0);
    if (pvars->info.health <= 1.0f) {
        if ((void *)pvars->child_29C != 0) {
            part_spawn_explosion_with_sparks(moby, ((char *)(void *)pvars->child_29C) + 0x10, -1, 0.5f, 3.0f);
            DeleteMoby((void *)pvars->child_29C);
            pvars->child_29C = 0;
        }
        pvars->unk_290 = 0;
    }
    hit_result = moby_apply_damage_to_object(moby, &pvars->reaction.fade.timer, pvars->unk_290);
    if (hit_result != 0) {
        char *attacker = (void *)pvars->info.attacker;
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
            pvars->reaction.spin[1] = 0.83775818347930908203f;
            pvars->reaction.spin[0] = 0.0f;
            if ((void *)pvars->child_29C != 0) {
                part_spawn_explosion_with_sparks(moby, ((char *)(void *)pvars->child_29C) + 0x10, -1, 0.5f, 3.0f);
                DeleteMoby((void *)pvars->child_29C);
                pvars->child_29C = 0;
            }
        }
        pvars->unk_290 = 0;
        pvars->unk_057 = 0xd2;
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
    if ((void *)pvars->child_278 != 0 && pvars->unk_270 != -1)
        moby_copy_joint_transform_to_object(moby, (void *)pvars->child_278, 1, 0);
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
        if ((void *)pvars->child_29C != 0) {
            part_spawn_explosion_with_sparks(moby, ((char *)(void *)pvars->child_29C) + 0x10, -1, 0.5f, 3.0f);
            DeleteMoby((void *)pvars->child_29C);
            pvars->child_29C = 0;
        }
        --g_active_rider_count;
        return 1;
    }
    return 0;
}
