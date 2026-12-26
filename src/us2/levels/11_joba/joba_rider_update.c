/* func_US2_L11_00426260, the USA v2.00 copy of func_L11_00424A60: the same C, where the entry count only rises while
   D_US2_001A9050 is clear, and class 0xed8 joins the attackers that leave D_L11_001AED00 set. */
#include "common.h"
#include "pvars/joba_tribesman.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_active_rider_count;
extern int g_level_event_state;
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

static inline char *moby_at(int id)
{
    return g_moby_l11_table + id * 0x100;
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
int joba_rider_update_us2(Moby *object)
{
    Vec4 hit_position;
    JobaTribesmanVars *state = object->pvars;
    char *other_state;
    int index, kind, result;
    float angle, altitude;

    if (object->state == 0) {
        object->update_dist = 0x80;
        if (g_level_event_state == 0) ++g_active_rider_count;
        state->blocks.move = &state->move.radius;
        object->position[2] = coll_probe_ground_height_below(object->position, 0, 0.5f);
        *(s32 *)&state->unk_554 = 0;
        state->unk_560 = 0;
        state->unk_568 = 0;
        state->info.look_range = FloatToInt(20.0f);
        state->info.look_height = FloatToInt(14.0f);
        if (state->unk_528 != 0) {
            index = path_build_route_nodes(object, state->unk_524, (char *)state + 0x320, 16);
            state->node_index = index;
            STUB_printf(g_str_rider_debug_index, index);
        }
        angle = state->angle_298;
        if (angle == 0.0f) {
            state->angle_298 = 0.017453294f * math_random_signed_float_range(15.0f, 25.0f);
        } else {
            state->angle_298 = angle * 0.017453294f;
        }
        if (math_random_int_below(2) == 1) {
            object->flags |= 0x8000;
            moby_set_flag_bit(object, 1);
        }
        state->reaction.state = 0x24;
        state->reaction.behavior = 4;
        state->reaction.small_anim = 0x16;
        state->reaction.big_anim = 0x13;
        state->reaction.death_anim = 0x14;
        state->reaction.speed = 0.20000001788139343262f;
        state->reaction.rise_speed = 0.125f;
        state->reaction.gravity = 0.0055555556900799274445f;
        state->reaction.fall_gravity = 0.0097222225740551948547f;
        state->reaction.drag = 0.0041666668839752674103f;
        state->reaction.small_top_time = 5;
        state->reaction.small_land_time = 10;
        state->reaction.big_top_time = 8;
        state->reaction.big_land_time = 15;
        state->reaction.death_top_time = 6;
        state->reaction.death_land_time = 11;
        state->reaction.special_damage = 0.5f;
        state->reaction.small_hit = 0.18000000715255737305f;
        state->reaction.radius = 0.75f;
        state->reaction.height = 0.75f;
        state->reaction.bounce = 0.0f;
        if (state->unk_57C != -1) state->reaction.area_path = state->unk_57C;
        state->move.body_turns[0] = (char *)state + 0x2a0;
        state->move.arrive_distance = 0.25f;
        state->move.radius = 0.75f;
        state->move.clearance = 0.75f;
        state->move.max_step_up = 0.60000002384185791016f;
        state->move.max_step_down = 0.60000002384185791016f;
        if (state->unk_288 != -1) state->move.area_path = state->unk_288;
        state->move.max_slope = 1.5533431768417358398f;
        state->move.walk_angle = 1.4835300445556640625f;
        state->move.gravity = 0.0013888889225199818611f;
        moby_set_controller_speed_limits(object, 0.0015277778729796409607f, 0.04583333432674407959f,
                     0.0011635529808700084686f, 0.10471977293491363525f);
        state->unk_28C = (float)state->info.damage;
        state->info.weight = 3;
        state->info.unk_09 = 1;
        state->info.aim_height = 0.75f;
        state->info.morph = 1;
        if (state->unk_26C != 0) {
            char *mount;
            moby_set_state(object, 1, 5);
            if (state->unk_270 != -1) {
                mount = (char *)(g_moby_l11_table + state->unk_270 * 0x100);
                state->mount = mount;
                qcopy(object->position, mount + 0x10);
                qcopy((char *)(object)+0xf0, mount + 0xf0);
                object->collision = 0;
                object->flags &= 0xafff;
                *(char **)((u8 *)*(char **)((u8 *)((char *)state->mount) + 0x68) + 0x27c) = (char *)object;
                state->child_280 = CreateMoby(0x911);
                if ((void *)state->child_280 == 0) return 1;
                *(unsigned char *)((u8 *)((char *)(void *)state->child_280) + 0x30) = object->update_dist;
                *(unsigned char *)((u8 *)((char *)(void *)state->child_280) + 0x31) = 0;
                func_002A0F48((void *)state->child_280);
                {
                    Moby *child = (void *)state->child_280;
                    qcopy(child->position, object->position);
                    child->position[2] += 0.75f;
                }
                state->child_278 = CreateMoby(0xff9);
                if ((void *)state->child_278 == 0) return 1;
                *(unsigned char *)((u8 *)((char *)(void *)state->child_278) + 0x30) = object->update_dist;
                *(unsigned short *)((u8 *)((char *)(void *)state->child_278) + 0x32) = (unsigned short)object->draw_dist;
                *(unsigned char *)((u8 *)((char *)(void *)state->child_278) + 0x31) = 1;
                *(long *)(((char *)(void *)state->child_278) + 0x38) = object->light;
                func_002A0F48((void *)state->child_278);
                moby_copy_joint_transform_to_object(object, (void *)state->child_278, 1, 0);
                state->unk_290 = 0;
            } else {
                STUB_printf(g_str_debug_rider);
                --g_active_rider_count;
                state->unk_26C = 0;
                moby_set_state(object, 4, 0);
                return 1;
            }
        } else {
            moby_set_state(object, 4, 0);
            if (object->next_seq != 0x24) anim_start_blended(object, 0x24, 0, 0);
            kind = state->unk_540;
            if (kind == 1) {
                state->target = g_moby_l11_table + state->unk_544 * 0x100;
                moby_set_state(object, 5, 0);
                if (object->next_seq != 0x1c) anim_start_blended(object, 0x1c, 0, 0);
            } else if (kind == 2) {
                state->target = g_moby_l11_table + state->unk_544 * 0x100;
                moby_set_state(object, 5, 0);
                if (object->next_seq != 0x1e) anim_start_blended(object, 0x1e, 5, 0);
            } else if (kind == 3) {
                unsigned short *ids;
                Moby *candidate;
                ids = g_group_id_lists[object->group];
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
                moby_set_state(object, 5, 0);
                if (object->next_seq != 0x1e) anim_start_blended(object, 0x1e, 0, 0);
            } else if (state->unk_54C != -1) {
                moby_set_state(object, 0xe, 0);
                if (object->next_seq != 0x10) anim_start_blended(object, 0x10, 0, 0);
                if (state->unk_578 != 0) moby_set_state(object, 0xf, 0);
            }
            state->child_29C = CreateMoby(0x9ac);
            if ((void *)state->child_29C == 0) return 1;
            *(unsigned char *)((u8 *)((char *)(void *)state->child_29C) + 0x30) = object->update_dist;
            *(unsigned short *)((u8 *)((char *)(void *)state->child_29C) + 0x32) = (unsigned short)object->draw_dist;
            *(unsigned char *)((u8 *)((char *)(void *)state->child_29C) + 0x31) = 1;
            *(long *)(((char *)(void *)state->child_29C) + 0x38) = object->light;
            func_002A0F48((void *)state->child_29C);
            *(int *)((u8 *)((char *)(void *)state->child_29C) + 0x98) = 0;
            moby_copy_joint_transform_to_object(object, (void *)state->child_29C, 3, 0);
        }
        if (state->unk_270 != -1 && (void *)state->child_278 == 0) {
            state->child_278 = CreateMoby(0xff9);
            if ((void *)state->child_278 == 0) return 1;
            *(unsigned char *)((u8 *)((char *)(void *)state->child_278) + 0x30) = object->update_dist;
            *(unsigned short *)((u8 *)((char *)(void *)state->child_278) + 0x32) = (unsigned short)object->draw_dist;
            *(unsigned char *)((u8 *)((char *)(void *)state->child_278) + 0x31) = 1;
            *(long *)(((char *)(void *)state->child_278) + 0x38) = object->light;
            func_002A0F48((void *)state->child_278);
            moby_copy_joint_transform_to_object(object, (void *)state->child_278, 1, 0);
            state->unk_290 = 0;
        }
        qcopy(state->unk_110, object->position);
        state->unk_120 = 1.0f;
        state->unk_12C = 8.0f;
        state->unk_130 = 10.0f;
    }
    if (object->in_view != 0 && fast_vec_dist(object->position, &g_camera_l11_position) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (state->info.morph == 2) {
        if ((void *)state->child_29C != 0) {
            DeleteMoby((void *)state->child_29C);
            state->child_29C = 0;
        }
        if ((void *)state->child_278 != 0) {
            DeleteMoby((void *)state->child_278);
            state->child_278 = 0;
        }
        if ((void *)state->child_280 != 0) {
            DeleteMoby((void *)state->child_280);
            state->child_280 = 0;
        }
        if (object->unk_BC == 1) {
            char *damaged = (char *)(g_moby_l11_table + state->unk_548 * 0x100);
            if (*(unsigned char *)((u8 *)damaged + 0x20) != 5) {
                *(unsigned char *)((u8 *)damaged + 0x20) = 4;
                anim_start_blended(damaged, 0, 0, 5);
                *(float *)((u8 *)damaged + 0x48) = 1.0f;
                object->anim_speed = 1.0f;
                object->unk_BC = 0;
            }
        }
        return 1;
    }
    if ((void *)state->child_29C != 0) moby_copy_joint_transform_to_object(object, (void *)state->child_29C, 3, 0);
    if (state->info.health <= 1.0f) {
        if ((void *)state->child_29C != 0) {
            part_spawn_explosion_with_sparks(object, ((char *)(void *)state->child_29C) + 0x10, -1, 0.5f, 3.0f);
            DeleteMoby((void *)state->child_29C);
            state->child_29C = 0;
        }
        state->unk_290 = 0;
    }
    result = moby_apply_damage_to_object(object, &state->reaction.fade.timer, state->unk_290);
    if (result != 0) {
        Moby *attacker = (void *)state->info.attacker;
        if (attacker != 0) {
            kind = attacker->oclass;
            if (kind != MOBY_CLASS_CLANK_ZAPPER && kind != 0x47 && kind != 0xdd9 && kind != 0xd1b && kind != 0xce7 && kind != MOBY_CLASS_JOBIAN_SAUR_BEAST && kind != 0)
                g_enemy_spawn_enabled = 0;
        }
        if (object->unk_BC == 1 && result != 1) {
            char *damaged = (char *)(g_moby_l11_table + state->unk_548 * 0x100);
            if (*(unsigned char *)((u8 *)damaged + 0x20) != 5) {
                *(unsigned char *)((u8 *)damaged + 0x20) = 4;
                anim_start_blended(damaged, 0, 0, 5);
                *(float *)((u8 *)damaged + 0x48) = 1.0f;
                object->anim_speed = 1.0f;
                object->unk_BC = 0;
            }
        }
        if (object->anim_speed != 1.0f) object->anim_speed = 1.0f;
        if (state->unk_290 != 0) {
            moby_transform_joint_to_world((char *)object, 3, (char *)&hit_position);
            part_l04_spawn_spinning_pairs(&hit_position, 8);
        }
        if (result == 5) {
            state->reaction.spin[1] = 0.83775818347930908203f;
            state->reaction.spin[0] = 0.0f;
            if ((void *)state->child_29C != 0) {
                part_spawn_explosion_with_sparks(object, ((char *)(void *)state->child_29C) + 0x10, -1, 0.5f, 3.0f);
                DeleteMoby((void *)state->child_29C);
                state->child_29C = 0;
            }
        }
        state->unk_290 = 0;
        state->unk_057 = 0xd2;
        gfx_start_color_fade((int)object, (char *)state + 0x50);
        if (object->behavior != 2) tribesman_alert_group(object);
        if ((unsigned int)(result - 4) < 2 && g_tribe_group_limit >= object->group &&
            moby_count_group_not_in_state(object->group, -1) >= 2) {
            unsigned short *ids;
            unsigned short id;
            ids = g_group_id_lists[object->group];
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
    if ((void *)state->child_278 != 0 && state->unk_270 != -1)
        moby_copy_joint_transform_to_object(object, (void *)state->child_278, 1, 0);
    state->unk_264 = hero_check_distance_zones(object, (int *)((char *)state + 0x268), state->unk_250,
                                    state->unk_254, 0, state->near_distance, state->far_distance);
    if (object->behavior != 4 && object->state != 0x25) {
        float ground = coll_probe_ground_height_below(object->position, 0, 0.5f);
        float drop = 0.31333333253860473633f;
        float height = object->position[2] - drop;
        object->position[2] = height;
        if (height < ground) object->position[2] = ground;
    }
    altitude = coll_probe_ground_height_below(object->position, 0, 0.5f);
    if (object->position[2] - altitude > 20.0f && altitude < object->position[2] && object->behavior != 5) {
        moby_set_state(object, 0x25, 9);
        if (object->next_seq != 0x23) anim_start_blended(object, 0x23, 0, 10);
    }
    if (object->position[2] < 75.0f && g_arena_progress_level >= 6) {
        SetDeathBits(object, 0, 3);
        if (g_tribe_group_limit >= object->group && moby_count_group_not_in_state(object->group, -1) >= 2) {
            unsigned short *ids;
            unsigned short id;
            ids = g_group_id_lists[object->group];
            do {
                char *member;
                id = *ids;
                member = g_moby_l11_table + (id & 0x7fff) * 0x100;
                other_state = *(char **)((u8 *)member + 0x68);
                if (*(int *)((u8 *)other_state + 0x294) == 0) {
                    *(int *)((u8 *)other_state + 0x294) = 1;
                    break;
                }
                ++ids;
            } while ((short)id >= 0);
        }
        if ((void *)state->child_29C != 0) {
            part_spawn_explosion_with_sparks(object, ((char *)(void *)state->child_29C) + 0x10, -1, 0.5f, 3.0f);
            DeleteMoby((void *)state->child_29C);
            state->child_29C = 0;
        }
        --g_active_rider_count;
        return 1;
    }
    return 0;
}
