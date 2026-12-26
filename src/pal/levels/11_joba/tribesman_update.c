#include "names.h"
/* func_PAL_L11_00425B68, the PAL copy of func_L11_00420C88: the same C, where the
 * per-frame float rates, the blend lengths (10 -> 8, 5 -> 4, 20 -> 17, 40 -> 33) and
 * one func_002A7750 argument (0x10 -> 0x13) change, and each func_002A7820 random length is scaled
 * to 50 Hz. The Joba NPC state machine (two switches over the object's
 * mode bytes 0x95 and 0x20). Its own unit for the -frac2-qcopy profile
 * (config/cflags.txt). Control-flow notes: each arm that ends in a
 * func_002A7750 call has its own call and break, so jump2 cross-jumps only the
 * shared call; float compares are strict (x < c); case-local pointers keep
 * object, state and path in $s2, $s3 and $s1. func_002B60B0 returns nothing
 * (src/game/moby/moby_set_controller_speed_limits.c; no retail call reads $v0), so the index load after it
 * may take $v0 (cases 14, 15 and 22).
 */
#include "common.h"
#include "structs/moby.h"
#include "pvars/joba_tribesman.h"
#include "structs/hero.h"

typedef unsigned int QuadWord __attribute__((mode(TI)));
typedef union { QuadWord word; float v[4]; } Vector;

extern int g_active_rider_count;
extern int g_enemy_spawn_enabled __attribute__((sda));
extern int g_arena_progress_level __attribute__((sda));
extern int g_moby_l11_table;
extern int g_tribe_group_limit;
extern unsigned short *g_group_id_lists[];
extern Vector g_camera_l11_position;
extern char g_str_rider_debug_index[], g_str_debug_rider[];
extern float coll_probe_ground_height_below(void *, int, float);
extern void STUB_printf(const char *, ...);
extern int math_random_int_below(int);
extern void moby_set_flag_bit(unsigned char *, int);
extern void moby_set_controller_speed_limits(unsigned char *, float, float, float, float);
extern void moby_set_state(unsigned char *, unsigned char, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void func_002A0F48(void *);
extern void moby_copy_joint_transform_to_object(void *, void *, int, int);
extern void DeleteMoby(void *);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern int moby_count_group_not_in_state(int, int);
extern void SetDeathBits_pal(void *, int, int);

struct family_27f9_object;
extern int g_enemy_freeze_flag __attribute__((nosda));
extern char *g_path_l11_table[];
extern char g_str_tribesman_debug[];
extern int joba_rider_update_pal(unsigned char *);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastAddRotations(float, float);
extern float FastDiffRots(float, float);
extern int flag_is_third_pending_set(unsigned char *);
extern int flag_set_second_pending(unsigned char *);
extern int math_random_int_range(int, int);
extern int path_set_follower_nodes(void *, void *, int, int);
extern int moby_step_controller_pal(void *, void *, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void part_queue_moby_for_glow(void *, int, void (*)(void *));
extern int joba_enemy_apply_source_damage(unsigned char *);
extern void euler_rotation_basis(void *, void *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern float moby_get_anim_value(char *);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int moby_move_over_ground(void *, void *, void *, float, float, float, float, int);
extern u8 *moby_find_linked_object(unsigned char *);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern float moby_turn_toward_position(struct family_27f9_object *, float *, float *, float, float, float);
extern float MobySpringTurn(struct family_27f9_object *, float *, float, float, float, float);
extern int moby_turn_toward_target_and_step_pal(char *, float *, float);
extern int tribesman_turn_toward_point_pal(char *, char *, float, float, float, float);
extern float math_fabs(float);
extern int math_is_value_within_step_pal(char *, float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern char *robot_spawn_debris_pal(void *, void *, void *, int, float);
extern int coll_sweep_from_object(void *, void *, int, float, float, float, int, int, int);
extern void tribesman_rearm_guard_nodes_pal(char *);

/* A group's ID list entry names an object; bit 15 only marks the list's last entry. */
static inline int group_entry_id(unsigned short *entry)
{
    return *entry & 0x7fff;
}

static inline char *moby_at(int id)
{
    return (char *)(g_moby_l11_table + id * 0x100);
}

static inline signed char moby_state(Moby *moby)
{
    return ((signed char)moby->state);
}

static inline short moby_class(Moby *moby)
{
    return (moby->oclass);
}

static inline char *moby_vars(Moby *moby)
{
    return (moby->pvars);
}

static inline int rider_kind(char *moby)
{
    return (*(int *)((char *)(moby_vars(moby)) + 0x540));
}

/* The guarded animation transition is repeated throughout both state machines. */

/* Updates a Joba Tribesman. It follows its paths, turns to face the hero, picks fight or idle
   animations, reacts to its linked mount and group, and removes itself when its health object
   says it is done (PAL: 50 Hz timings). */
void tribesman_l11_update_pal(Moby *object)
{
    Vector offset, side, point;
    JobaTribesmanVars *state;
    char *path;
    int index, kind;
    float old_z, distance, angle, other_angle, pitch, limit;
    int flags;

    if (g_enemy_freeze_flag != 0) return;
    if (g_hero.state.current == HERO_STATE_STAND_STILL && (object->behavior) != 4) return;
    old_z = (object->position[2]);
    state = (object->pvars);
    if (joba_rider_update_pal(object) != 0) {
        DeleteMoby(object);
        return;
    }
    switch ((object->behavior)) {
    case 10:
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 6.0f) {
            limit = 1.5707965f;
            angle = fast_arc_tan((*(float *)((char *)((char *)g_hero.moby) + 0x10)) - (object->position[0]), (*(float *)((char *)((char *)g_hero.moby) + 0x14)) - (object->position[1]));
            angle = fast_subtract_rotations(angle, (object->rot[2]));
            if (flag_is_third_pending_set(object) != 0) angle = -angle;
            if (angle > limit) angle = limit;
            else if (angle < -limit) angle = -limit;
            (state->angle_308) = angle;
        }
        if (g_hero.items[0].item_id != 0x41) (object->behavior) = 0;
        break;
    case 0: {
        char *linked;

        if (flag_set_second_pending(object) != 0)
            moby_set_controller_speed_limits(object, 0.0022f, 0.055000003f, 0.0016755164f, 0.12566373f);
        if ((*(short *)&state->unk_264) == 2) {
            if ((state->unk_284) != -1) {
                ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                moby_set_state(object, 0x1e, 2);
            }
            if ((state->unk_548) != -1) {
                linked = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
                if ((unsigned int)((*(unsigned char *)((char *)(linked) + 0x20)) - 5) > 1) {
                    ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                    moby_set_state(object, 0x1d, 2);
                    (*(unsigned char *)((char *)(linked) + 0x20)) = 6;
                    (object->unk_BC) = 1;
                    break;
                }
                if ((state->unk_294) == 1) {
                    if ((object->next_seq) != 0x22)
                        anim_start_blended_pal(object, 0x22, 0, ((s32)math_random_int_range(7, 20) * 5 + 2) / 6);
                    moby_set_state(object, 0x18, 2);
                } else {
                    if ((state->unk_570) != 0) {
                        ((object->next_seq) != 0x21 ? anim_start_blended_pal(object, 0x21, 0, 8) : (void)0);
                        moby_set_state(object, 0x18, 3);
                    } else {
                        (state->unk_290) = 1;
                        ((object->next_seq) != 14 ? anim_start_blended_pal(object, 14, 0, 4) : (void)0);
                        moby_set_state(object, 0x18, 3);
                    }
                }
            } else {
                if ((state->unk_580) != -1) {
                    ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                    moby_set_state(object, 0x20, 2);
                } else {
                    if ((state->unk_294) == 1) {
                        if ((object->next_seq) != 0x22)
                            anim_start_blended_pal(object, 0x22, 0, ((s32)math_random_int_range(7, 20) * 5 + 2) / 6);
                        moby_set_state(object, 0x18, 2);
                    } else {
                        if ((state->unk_570) != 0) {
                            ((object->next_seq) != 0x21 ? anim_start_blended_pal(object, 0x21, 0, 8) : (void)0);
                            moby_set_state(object, 0x18, 3);
                        } else {
                            (state->unk_290) = 1;
                            ((object->next_seq) != 14 ? anim_start_blended_pal(object, 14, 0, 4) : (void)0);
                            moby_set_state(object, 0x18, 3);
                        }
                    }
                    if ((state->unk_270) == -1) break;
                    ((int)state->mount) = g_moby_l11_table + (state->unk_270) * 0x100;
                    moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.004886923f, 0.31415933f);
                    ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                    moby_set_state(object, 0x1f, 2);
                }
            }
            break;
        } else {
            if ((state->unk_266) == 0) break;
            if ((state->unk_558) != -1 && (state->unk_560) == 1) {
                if ((object->next_seq) != 0x18)
                    anim_start_blended_pal(object, 0x18, 0, ((s32)math_random_int_range(5, 15) * 5 + 2) / 6);
                moby_set_state(object, 6, -1);
            } else if ((state->unk_558) != -1 && (state->unk_560) > 1) {
                if ((object->next_seq) != 15)
                    anim_start_blended_pal(object, 15, 0, ((s32)math_random_int_range(5, 15) * 5 + 2) / 6);
                moby_set_state(object, 7, -1);
                moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.004886923f, 0.31415933f);
            } else {
                (object->behavior) = 1;
                ((object->next_seq) != 0x18 ? anim_start_blended_pal(object, 0x18, 0, 17) : (void)0);
            }
            if ((unsigned int)((state->unk_264) - 1) < 2) {
                if ((state->unk_284) != -1) {
                    ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                    moby_set_state(object, 0x1e, 2);
                } else if ((state->unk_580) != -1) {
                    ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                    moby_set_state(object, 0x20, 2);
                } else if ((state->unk_294) == 1) {
                    if ((object->next_seq) != 0x22)
                        anim_start_blended_pal(object, 0x22, 0, ((s32)math_random_int_range(7, 20) * 5 + 2) / 6);
                    moby_set_state(object, 0x18, 2);
                } else if ((state->unk_570) != 0) {
                    ((object->next_seq) != 0x21 ? anim_start_blended_pal(object, 0x21, 0, 4) : (void)0);
                    moby_set_state(object, 0x18, 3);
                } else {
                    (state->unk_290) = 1;
                    ((object->next_seq) != 14 ? anim_start_blended_pal(object, 14, 0, 8) : (void)0);
                    moby_set_state(object, 0x18, 3);
                }
            }
            (state->unk_266) = 0;
            if ((state->unk_548) != -1) {
                linked = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
                if ((unsigned int)((*(unsigned char *)((char *)(linked) + 0x20)) - 5) > 1) {
                    ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                    moby_set_state(object, 0x1d, 2);
                    (*(unsigned char *)((char *)(linked) + 0x20)) = 6;
                    (object->unk_BC) = 1;
                }
                (state->unk_266) = 1;
            }
            break;
        }
    }
    case 1: {
        char *linked;

        if (flag_set_second_pending(object) != 0) (state->unk_12C) = 6.0f;
        if ((state->unk_548) != -1) {
            linked = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
            if ((unsigned int)((*(unsigned char *)((char *)(linked) + 0x20)) - 5) > 1) {
                (state->move.flags) &= ~0x10;
                ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                moby_set_state(object, 0x1d, 2);
                (*(unsigned char *)((char *)(linked) + 0x20)) = 6;
                (object->unk_BC) = 1;
            }
        }
        if ((unsigned int)((state->unk_264) - 1) > 1) break;
        (state->move.flags) &= ~0x10;
        if ((state->unk_284) != -1) {
            float nearest_distance;
            int node, nearest;

            ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
            nearest_distance = 100.0f;
            moby_set_state(object, 0x1e, 2);
            node = 0;
            nearest = 0;
            for (; node < (*(int *)((char *)(g_path_l11_table[(state->unk_284)]) + 0)); ++node) {
                float d = vec_distance_xy((((char *)object->position)), g_path_l11_table[(state->unk_284)] + 0x10 + node * 0x10);
                if (d < nearest_distance) {
                    nearest_distance = d;
                    nearest = node;
                }
            }
            path_set_follower_nodes(object, g_path_l11_table[(state->unk_284)], -1, nearest);
        }
        if ((state->unk_548) != -1) {
            linked = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
            if ((unsigned int)((*(unsigned char *)((char *)(linked) + 0x20)) - 5) > 1) {
                (state->move.flags) &= ~0x10;
                ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                moby_set_state(object, 0x1d, 2);
                (*(unsigned char *)((char *)(linked) + 0x20)) = 6;
                (object->unk_BC) = 1;
                break;
            }
            if ((state->unk_294) == 1) {
                if ((object->next_seq) != 0x19) {
                    index = math_random_int_below(4);
                    anim_start_blended_pal(object, 0x19, index, ((s32)math_random_int_range(7, 20) * 5 + 2) / 6);
                }
                moby_set_state(object, 0x18, 2);
            } else {
                (state->unk_290) = 1;
                ((object->next_seq) != 14 ? anim_start_blended_pal(object, 14, 0, 33) : (void)0);
                moby_set_state(object, 0x18, 3);
            }
        } else {
            if ((state->unk_294) == 1) {
                if ((object->next_seq) != 0x22) {
                    index = math_random_int_below(4);
                    anim_start_blended_pal(object, 0x22, index, ((s32)math_random_int_range(7, 20) * 5 + 2) / 6);
                }
                moby_set_state(object, 0x18, 2);
            } else {
                (state->unk_290) = 1;
                ((object->next_seq) != 14 ? anim_start_blended_pal(object, 14, 0, 33) : (void)0);
                moby_set_state(object, 0x18, 3);
            }
        }
        break;
    }
    case 2: {
        char *linked;

        if (flag_set_second_pending(object) != 0)
            moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.005445428f, 0.35604724f);
        if ((unsigned int)((state->unk_264) - 1) > 1 && (object->state) != 0x1d &&
            (object->state) != 0x22 && (object->state) != 0x20 && math_random_int_below(4) == 1) {
            (object->anim_speed) = 1.0f;
            kind = math_random_int_below(4);
            if (kind == 0) ((object->next_seq) != 14 ? anim_start_blended_pal(object, 14, 0, 8) : (void)0);
            else if (kind == 2) ((object->next_seq) != 0x1e ? anim_start_blended_pal(object, 0x1e, 0, 17) : (void)0);
            else ((object->next_seq) != 0x18 ? anim_start_blended_pal(object, 0x18, 0, 17) : (void)0);
            moby_set_state(object, 0x13, 1);
            (state->unk_560) = 0;
            (state->unk_260) = ((s32)math_random_int_range(580, 600) * 5 + 2) / 6;
        }
        if ((state->unk_548) != -1) {
            linked = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
            if ((unsigned int)((*(unsigned char *)((char *)(linked) + 0x20)) - 5) > 1) {
                ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                moby_set_state(object, 0x1d, 2);
                (*(unsigned char *)((char *)(linked) + 0x20)) = 6;
                (object->unk_BC) = 1;
            }
        }
        goto check_route;
    }
    case 8: {
        char *linked;

        if (g_hero.state.current != HERO_STATE_RIDE) {
            if ((state->unk_548) != -1) {
                linked = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
                ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                moby_set_state(object, 0x1d, 2);
                (*(unsigned char *)((char *)(linked) + 0x20)) = 6;
                (object->unk_BC) = 1;
            } else if ((state->unk_294) != 0) {
                ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                moby_set_state(object, 0x1c, 2);
            } else {
                ((object->next_seq) != 0x19 ? anim_start_blended_pal(object, 0x19, 0, 8) : (void)0);
                moby_set_state(object, 0x18, 2);
            }
        }
        break;
    }
    case 4:
        if ((state->info.health) > 0.0f) {
            moby_step_controller_pal(object, (((char *)object->position)),
                          fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1])));
        }
        flags = moby_dispatch_action_by_kind(object, &state->reaction.fade.timer);
        if ((flags & 1) != 0) {
            --g_active_rider_count;
            SetDeathBits_pal(object, 0, 3);
            part_queue_moby_for_glow(object, 0, 0);
            return;
        }
        if ((flags & 2) == 0) break;
        (state->info.hit_timer) = 0;
        if ((unsigned int)((state->unk_264) - 1) < 2) {
            ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
            moby_set_state(object, 0x1c, 2);
            if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 2.5f) {
                angle = fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1]));
                if (FastDiffRots((object->rot[2]), angle) < 0.6108653f) {
                    ((object->next_seq) != 0x11 ? anim_start_blended_pal(object, 0x11, 9, 3) : (void)0);
                    moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
                    moby_set_state(object, 0x22, 2);
                }
            }
            if ((state->info.hit_kind) == 10) {
                ((object->next_seq) != 0x11 ? anim_start_blended_pal(object, 0x11, 9, 3) : (void)0);
                moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
                moby_set_state(object, 0x22, 2);
            }
            if (g_hero.state.current == HERO_STATE_RIDE && (state->unk_574) != -1) {
                if ((object->next_seq) != 15) anim_start_blended_pal(object, 15, 0, ((s32)math_random_int_range(5, 15) * 5 + 2) / 6);
                moby_set_state(object, 8, 8);
            }
        } else if ((state->unk_558) != -1) {
            (state->move.flags) &= ~0x10;
            if ((object->next_seq) != 15) anim_start_blended_pal(object, 15, 0, ((s32)math_random_int_range(5, 15) * 5 + 2) / 6);
            moby_set_state(object, 7, 1);
            moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.004886923f, 0.31415933f);
        } else {
            ((object->next_seq) != 0x18 ? anim_start_blended_pal(object, 0x18, 0, 8) : (void)0);
            moby_set_state(object, 0x13, 1);
            (state->unk_260) = ((s32)math_random_int_range(580, 600) * 5 + 2) / 6;
        }
        break;
    case 3:
        if (flag_set_second_pending(object) != 0)
            moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
        if ((state->unk_294) == 1) {
            ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
            moby_set_state(object, 0x1c, 2);
        }
        if ((unsigned int)((state->unk_264) - 1) > 1) {
            ((object->next_seq) != 0x1a ? anim_start_blended_pal(object, 0x1a, 0, 25) : (void)0);
            moby_set_state(object, 0x13, 1);
            (state->unk_260) = ((s32)math_random_int_range(580, 600) * 5 + 2) / 6;
            (state->unk_560) = 0;
        }
    check_route:
        if (g_hero.state.current == HERO_STATE_RIDE && (state->unk_574) != -1) {
            if ((object->next_seq) != 15) anim_start_blended_pal(object, 15, 0, ((s32)math_random_int_range(5, 15) * 5 + 2) / 6);
            moby_set_state(object, 9, 8);
            moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.004886923f, 0.31415933f);
        }
        break;
    case 5: {
        char *linked;

        if (((char *)state->child_278) != 0) moby_copy_joint_transform_to_object(object, ((char *)state->child_278), 1, 0);
        linked = (state->mount);
        (*(QuadWord *)object->position) = (*(QuadWord *)((char *)(linked) + 0x10));
        (*(QuadWord *)object->rot) = (*(QuadWord *)((char *)(linked) + 0xf0));
        {
            Moby *carrier = ((char *)state->child_280);
            (*(QuadWord *)carrier->position) = (*(QuadWord *)object->position);
            (*(QuadWord *)carrier->rot) = (*(QuadWord *)object->rot);
            (*(QuadWord *)carrier->position) = (*(QuadWord *)object->position);
            (carrier->position[2]) += 0.65f;
        }
        if ((state->unk_26C) == 0 || (state->mount) == 0 ||
            (*(unsigned char *)((char *)((state->mount)) + 0x20)) == 0xfe || (*(unsigned char *)((char *)((state->mount)) + 0x20)) == 0xfd) {
            part_spawn_explosion_with_sparks_pal(object, ((char *)state->child_278) + 0x10, -1, 0.5f, 3.0f);
            DeleteMoby(((char *)state->child_278));
            ((char *)state->child_278) = 0;
            DeleteMoby(((char *)state->child_280));
            (*(int *)((char *)((*(char **)((char *)((state->mount)) + 0x68))) + 0x27c)) = 0;
            moby_set_state(object, 2, 6);
        } else {
            if (joba_enemy_apply_source_damage(object) == 0) break;
            part_spawn_explosion_with_sparks_pal(object, ((char *)state->child_278) + 0x10, -1, 0.5f, 3.0f);
            DeleteMoby(((char *)state->child_278));
            ((char *)state->child_278) = 0;
            DeleteMoby(((char *)state->child_280));
            (*(int *)((char *)((*(char **)((char *)((state->mount)) + 0x68))) + 0x27c)) = 0;
            ((object->next_seq) != 9 ? anim_start_blended_pal(object, 9, 0, 0) : (void)0);
            moby_set_state(object, 3, 6);
        }
        break;
    }
    case 6:
        if (flag_set_second_pending(object) != 0 && ((char *)state->child_29C) == 0) {
            ((char *)state->child_29C) = CreateMoby(0x9ac);
            if (((char *)state->child_29C) != 0) {
                (*(unsigned char *)((char *)(((char *)state->child_29C)) + 0x30)) = (object->update_dist);
                (*(unsigned short *)((char *)(((char *)state->child_29C)) + 0x32)) = ((unsigned short)object->draw_dist);
                (*(unsigned char *)((char *)(((char *)state->child_29C)) + 0x31)) = 1;
                *(long *)(((char *)state->child_29C) + 0x38) = *(long *)&object->light;
                func_002A0F48(((char *)state->child_29C));
                (*(int *)((char *)(((char *)state->child_29C)) + 0x98)) = 0;
                moby_copy_joint_transform_to_object(object, ((char *)state->child_29C), 3, 0);
                (state->unk_290) = 1;
                (object->rot[0]) = 0.0f;
                (object->rot[1]) = 0.0f;
                euler_rotation_basis(object->rot_rows, object->rot);
            } else {
                DeleteMoby(object);
                return;
            }
        }
        break;
    case 7: {
        char *other_state;
        Moby *linked;

        linked = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
        (state->unk_290) = 0;
        other_state = (linked->pvars);
        if ((linked->next_seq) == 1) {
            (linked->anim_speed) = 0.65f;
            (object->anim_speed) = 0.65f;
            if ((state->unk_58C) != 0) {
                (linked->anim_speed) = 0.35f;
                (object->anim_speed) = 0.35f;
            }
        } else { (linked->anim_speed) = 1.0f; (object->anim_speed) = 1.0f; }
        if ((object->state) != 0x28) {
            moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1])));
            distance = vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.near_ground_point);
            pitch = fast_arc_tan(distance, g_hero.motion.near_ground_point[2] - (object->position[2]));
            if (pitch < -0.52359885f) pitch = -0.52359885f;
            else if (pitch > 0.52359885f) pitch = 0.52359885f;
            (*(float *)((char *)(other_state) + 0xb4)) = -pitch;
            moby_update_eased_node(linked, other_state + 0x70, 2, 0.0432f, 0.43200004f);
        }
        (object->position[0]) = (linked->position[0]);
        (object->position[1]) = (linked->position[1]);
        (object->position[2]) = (linked->position[2]) + 1.5f;
        euler_rotation_basis(linked->rot_rows, object->rot);
        if ((unsigned int)((state->unk_264) - 1) > 1 && (object->state) != 0x26 && (object->state) != 0x28) {
            ((object->next_seq) != 0x1f ? anim_start_blended_pal(object, 0x1f, 0, 8) : (void)0);
            anim_start_blended_pal(linked, 0, 0, 8);
            moby_set_state(object, 0x28, -1);
        }
        if ((object->state) == 0x28 && (*(short *)&state->unk_264) == 2) {
            moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
            ((object->next_seq) != 0x20 ? anim_start_blended_pal(object, 0x20, 0, 8) : (void)0);
            moby_set_state(object, 0x27, -1);
            anim_start_blended_pal(linked, 1, 0, 8);
        }
        break;
    }
    case 9:
        distance = coll_probe_ground_height_below((((char *)object->position)), 0, 0.5f);
        math_spring_float_to_goal((float *)&object->position[2], (float *)((char *)state + 0x550), distance,
                     0.00080000004f, 0.00040000002f, 0.37600002f);
        break;
    default:
        break;
    }
    switch ((object->state)) {
    case 2:
    case 3: {
        float range;

        if (((object->anim_flags) & 2) != 0) {
            (object->flags) |= 0x5000;
            ((int)object->collision) = (*(int *)((char *)(((char *)object->pclass)) + 0x10));
            moby_set_state(object, 0x13, 1);
            if ((state->unk_260) < 250) (state->unk_260) = ((s32)math_random_int_range(480, 600) * 5 + 2) / 6;
            ((object->next_seq) != 13 ? anim_start_blended_pal(object, 13, 0, 8) : (void)0);
            if ((state->info.health) <= 0.0f) (state->info.health) = 0.1f;
        }
        range = moby_get_anim_value((char *)object);
        if (range >= 10.0f) (object->position[2]) = coll_probe_ground_height_below((((char *)object->position)), 0, 0.5f);
        if (range >= 1.5f && range <= 17.0f) {
            offset.v[0] = FastCos((object->rot[2]) + 3.141593f) * 0.15f;
            offset.v[1] = FastSin((object->rot[2]) + 3.141593f) * 0.15f;
            offset.v[2] = 0.0f;
            side.v[0] = FastCos((object->rot[2]) + 1.5707965f) * 0.05f;
            side.v[1] = FastSin((object->rot[2]) + 1.5707965f) * 0.05f;
            side.v[2] = 0.0f;
            point.word = (*(QuadWord *)object->position);
            FastVecAdd(&point, (((char *)object->position)), &side);
            FastVecAdd(&point, (((char *)object->position)), &offset);
            moby_move_over_ground(object, (((char *)object->position)), &point, 0.5f, 0.55f, 0.5f, 0.52359885f, 0);
        }
        break;
    }
    case 5: {
        Moby *target = ((char *)state->target);

        if (target == 0) break;
        if ((state->unk_540) == 3 && (object->behavior) != 10) {
            limit = 1.5707965f;
            angle = fast_arc_tan((target->position[0]) - (object->position[0]), (target->position[1]) - (object->position[1]));
            angle = fast_subtract_rotations(angle, (object->rot[2]));
            if (flag_is_third_pending_set(object) != 0) angle = -angle;
            if (angle > limit) angle = limit;
            else if (angle < -limit) angle = -limit;
            (state->angle_308) = angle;
        }
    }
        if ((state->unk_540) == 1 && (object->seq) == 0x1c && math_random_int_below(200) == 1) {
            ((object->next_seq) != 0x1b ? anim_start_blended_pal(object, 0x1b, 0, 25) : (void)0);
            if (math_random_int_below(3) == 1) ((object->next_seq) != 0x1a ? anim_start_blended_pal(object, 0x1a, 0, 25) : (void)0);
        }
        if ((unsigned int)((object->seq) - 0x1a) < 2 && ((object->anim_flags) & 2) != 0) {
            ((object->next_seq) != 0x1d ? anim_start_blended_pal(object, 0x1d, 0, 25) : (void)0);
            if ((*(short *)((char *)(((char *)state->target)) + 0xaa)) == MOBY_CLASS_JOBA_TRIBESMAN) {
                (*(int *)((char *)((*(char **)((char *)(((char *)state->target)) + 0x68))) + 0x540)) = 1;
                (state->unk_540) = 2;
            }
        }
        if ((object->seq) == 0x1d && ((object->anim_flags) & 2) != 0) {
            ((object->next_seq) != 0x1e ? anim_start_blended_pal(object, 0x1e, 0, 25) : (void)0);
            if ((state->unk_540) == 1) ((object->next_seq) != 0x1c ? anim_start_blended_pal(object, 0x1c, 0, 25) : (void)0);
            if ((state->unk_540) == 3) {
                unsigned short *ids;
                char *linked;

                ids = g_group_id_lists[(object->group)];
                for (;;) {
                    linked = moby_at(group_entry_id(ids));
                    if (moby_state(linked) >= 0 && moby_class(linked) == MOBY_CLASS_JOBA_TRIBESMAN &&
                        rider_kind(linked) == 1)
                        break;
                    if (*(short *)ids++ < 0) goto partner_done;
                }
                ((char *)state->target) = linked;
            partner_done:;
            }
        }
        if ((state->unk_540) == 1 && (object->seq) == 0x1e) ((object->next_seq) != 0x1d ? anim_start_blended_pal(object, 0x1d, 0, 17) : (void)0);
        if ((state->unk_540) == 3 && (*(unsigned char *)((char *)(((char *)state->target)) + 0x42)) == 0x1d) ((object->next_seq) != 0x1d ? anim_start_blended_pal(object, 0x1d, 0, 29) : (void)0);
        break;
    case 6:
        (state->unk_290) = 1;
        if (((object->anim_flags) & 2) != 0) {
            moby_set_state(object, 7, -1);
            ((object->next_seq) != 0x10 ? anim_start_blended_pal(object, 0x10, 0, 25) : (void)0);
            (state->unk_290) = 0;
        }
        break;
    case 7:
        if (path_follow_nodes_pal((char *)object, g_path_l11_table[(state->unk_558)]) == 0) break;
        moby_set_state(object, 11, -1);
        ((object->next_seq) != 0x18 ? anim_start_blended_pal(object, 0x18, 0, 17) : (void)0);
        if ((object->behavior) == 1 && (state->unk_56C) != -1) moby_set_state(object, 0x17, -1);
        break;
    case 8:
        if (path_follow_nodes_pal((char *)object, g_path_l11_table[(state->unk_574)]) != 0) {
            moby_set_state(object, 11, -1);
            ((object->next_seq) != 0x18 ? anim_start_blended_pal(object, 0x18, 0, 17) : (void)0);
        }
        break;
    case 9:
        moby_l01_turn_toward_target_pal((char *)object, g_path_l11_table[(state->unk_574)] + 0x10);
        if (vec_distance_xy((((char *)object->position)), g_path_l11_table[(state->unk_574)] + 0x10) < 0.5f) {
            ((object->next_seq) != 0x25 ? anim_start_blended_pal(object, 0x25, 0, 8) : (void)0);
            moby_set_state(object, 10, -1);
        }
        if ((state->unk_588) != 0) {
            if ((object->next_seq) != 15) anim_start_blended_pal(object, 15, 0, ((s32)math_random_int_range(5, 15) * 5 + 2) / 6);
            moby_set_state(object, 8, 8);
        }
        break;
    case 10:
        if (((object->anim_flags) & 2) != 0) {
            if ((object->next_seq) != 15) anim_start_blended_pal(object, 15, 0, ((s32)math_random_int_range(5, 15) * 5 + 2) / 6);
            moby_set_state(object, 8, 8);
            (state->unk_588) = 1;
        }
        break;
    case 11:
        if (((object->anim_flags) & 2) != 0) {
            moby_set_controller_speed_limits(object, 0.0022f, 0.055000003f, 0.0016755164f, 0.12566373f);
            if (moby_count_group_not_in_state((object->group), -1) > 1) {
                ((char *)state->target) = (char *)moby_find_linked_object(object);
                moby_set_state(object, 13, -1);
                ((object->next_seq) != 0x1c ? anim_start_blended_pal(object, 0x1c, 0, 25) : (void)0);
                (state->unk_540) = 1;
                if ((*(unsigned char *)((char *)(((char *)state->target)) + 0x42)) == 0x1c) {
                    ((object->next_seq) != 0x1e ? anim_start_blended_pal(object, 0x1e, 0, 25) : (void)0);
                    (state->unk_540) = 2;
                }
            }
        }
        break;
    case 13:
        moby_step_controller_pal(object, (((char *)object->position)),
                      fast_arc_tan((*(float *)((char *)(((char *)state->target)) + 0x10)) - (object->position[0]), (*(float *)((char *)(((char *)state->target)) + 0x14)) - (object->position[1])));
        angle = fast_arc_tan((*(float *)((char *)(((char *)state->target)) + 0x10)) - (object->position[0]), (*(float *)((char *)(((char *)state->target)) + 0x14)) - (object->position[1]));
        if (FastDiffRots((object->rot[2]), angle) < 0.087266475f) moby_set_state(object, 5, -1);
        break;
    case 14:
        moby_set_controller_speed_limits(object, 0.0022f, 0.055000003f, 0.005445428f, 0.35604724f);
        if (path_follow_nodes_pal((char *)object, g_path_l11_table[(state->unk_54C)]) != 0) {
            moby_set_state(object, 0x11, -1);
            ((object->next_seq) != 13 ? anim_start_blended_pal(object, 13, 0, 17) : (void)0);
        }
        break;
    case 15: {
        float turn_scale = 1.0f;
        float turned;

        moby_set_controller_speed_limits(object, 0.0022f, 0.055000003f, 0.010890856f, 0.7120945f);
        if (path_follow_nodes_pal((char *)object, g_path_l11_table[(state->unk_54C)]) != 0) {
            path = g_path_l11_table[(state->unk_54C)];
            distance = vec_distance_xy((((char *)object->position)), path + 0x10);
            other_angle = vec_distance_xy((((char *)object->position)), path + (*(int *)((char *)(path) + 0)) * 0x10);
            if (other_angle < distance) path_set_follower_nodes(object, g_path_l11_table[(state->unk_54C)], 0, (*(int *)((char *)(path) + 0)) - 1);
            else path_set_follower_nodes(object, g_path_l11_table[(state->unk_54C)], (*(int *)((char *)(path) + 0)) - 1, 0);
            if (math_random_int_below(5) == 1) {
                ((object->next_seq) != 0x19 ? anim_start_blended_pal(object, 0x19, 0, 12) : (void)0);
                moby_set_state(object, 0x10, -1);
            }
        }
        limit = 1.5707965f;
        angle = fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1]));
        angle = fast_subtract_rotations(angle, (object->rot[2]));
        if (flag_is_third_pending_set(object) != 0) angle = FastAddRotations(angle, 3.141593f);
        if (angle > limit) angle = limit;
        else if (angle < -limit) angle = -limit;
        turned = FastAddRotations(angle * turn_scale, (state->angle_308));
        (state->angle_308) = turned;
        if (turned > limit) (state->angle_308) = limit;
        else if (turned < -limit) (state->angle_308) = -limit;
        break;
    }
    case 16:
        moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1])));
        if (((object->anim_flags) & 2) != 0) {
            moby_set_state(object, 15, -1);
            ((object->next_seq) != 0x10 ? anim_start_blended_pal(object, 0x10, 0, 17) : (void)0);
        }
        break;
    case 17:
        if (((object->anim_flags) & 2) != 0) {
            path = g_path_l11_table[(state->unk_54C)];
            distance = vec_distance_xy((((char *)object->position)), path + 0x10);
            other_angle = vec_distance_xy((((char *)object->position)), path + (*(int *)((char *)(path) + 0)) * 0x10);
            if (other_angle < distance) path_set_follower_nodes(object, g_path_l11_table[(state->unk_54C)], 0, (*(int *)((char *)(path) + 0)) - 1);
            else path_set_follower_nodes(object, g_path_l11_table[(state->unk_54C)], (*(int *)((char *)(path) + 0)) - 1, 0);
            moby_set_state(object, 14, -1);
            ((object->next_seq) != 0x10 ? anim_start_blended_pal(object, 0x10, 0, 17) : (void)0);
        }
        break;
    case 19:
        moby_turn_toward_position((struct family_27f9_object *)object, (float *)g_hero.moby, (float *)&state->brake,
                     0.001f, 0.01f, 0.1f);
        if (((object->anim_flags) & 2) != 0) {
            ((object->next_seq) != 0x17 ? anim_start_blended_pal(object, 0x17, 0, 17) : (void)0);
            moby_set_state(object, 0x14, -1);
            (state->move.flags) |= 0x10;
            if ((state->unk_56C) != -1) (*(QuadWord *)state->unk_110) = (*(QuadWord *)((char *)(g_path_l11_table[(state->unk_56C)]) + 0x10));
        }
        break;
    case 20:
        (state->unk_290) = 1;
        moby_turn_toward_position((struct family_27f9_object *)object, (float *)g_hero.moby, (float *)&state->brake,
                     0.001f, 0.01f, 0.1f);
        moby_set_controller_speed_limits(object, 0.00080000004f, 0.020000001f, 0.0016755164f, 0.12566373f);
        moby_l01_turn_toward_target_pal((char *)object, state->unk_110);
        if (vec_distance_xy((((char *)object->position)), state->unk_110) < 2.0f) {
            (state->move.flags) &= ~0x10;
            moby_set_state(object, 0x15, -1);
            ((object->next_seq) != 0x18 ? anim_start_blended_pal(object, 0x18, 0, 17) : (void)0);
            if ((state->unk_56C) != -1) moby_set_state(object, 0x17, -1);
        }
        break;
    case 22:
        moby_set_controller_speed_limits(object, 0.0022f, 0.055000003f, 0.005445428f, 0.35604724f);
        if (path_follow_nodes_pal((char *)object, g_path_l11_table[(state->unk_56C)]) != 0) {
            moby_set_state(object, 0x17, -1);
            ((object->next_seq) != 0x18 ? anim_start_blended_pal(object, 0x18, 0, 17) : (void)0);
        }
        break;
    case 23:
        if (((object->anim_flags) & 2) != 0) {
            path = g_path_l11_table[(state->unk_56C)];
            distance = vec_distance_xy((((char *)object->position)), path + 0x10);
            other_angle = vec_distance_xy((((char *)object->position)), path + (*(int *)((char *)(path) + 0)) * 0x10);
            if (other_angle < distance) path_set_follower_nodes(object, g_path_l11_table[(state->unk_56C)], 0, (*(int *)((char *)(path) + 0)) - 1);
            else path_set_follower_nodes(object, g_path_l11_table[(state->unk_56C)], (*(int *)((char *)(path) + 0)) - 1, 0);
            moby_set_state(object, 22, -1);
            ((object->next_seq) != 0x10 ? anim_start_blended_pal(object, 0x10, 0, 17) : (void)0);
        }
        break;
    case 28: {
        char *other_state;

        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 3.5f && (state->info.health) > 1.0f) {
            (state->unk_290) = 1;
            moby_set_controller_speed_limits(object, 0.00080000004f, 0.020000001f, 0.0016755164f, 0.12566373f);
            moby_set_state(object, 0x1b, -1);
            ((object->next_seq) != 0x17 ? anim_start_blended_pal(object, 0x17, 0, 8) : (void)0);
            break;
        }
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 2.5f) {
            angle = fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1]));
            if (FastDiffRots((object->rot[2]), angle) < 0.3490659f) {
                ((object->next_seq) != 0x11 ? anim_start_blended_pal(object, 0x11, 0, 8) : (void)0);
                moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
                moby_set_state(object, 0x22, 2);
                break;
            }
        }
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 2.5f) {
            moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1])));
            break;
        }
        if ((state->unk_528) == 0) {
            moby_turn_toward_target_and_step_pal((char *)object, (&g_hero.motion), (state->angle_298));
        } else if (tribesman_turn_toward_point_pal((char *)object, (char *)(Vector *)&g_hero.motion, (object->rot[2]), 7.0f, 0.25f, (state->angle_298)) != 0 &&
                   (object->group) <= g_tribe_group_limit && moby_count_group_not_in_state((object->group), -1) > 1) {
            unsigned short *ids;
            unsigned int id;

            ids = g_group_id_lists[(object->group)];
            do {
                char *partner;

                id = *ids;
                partner = (char *)(g_moby_l11_table + (id & 0x7fff) * 0x100);
                other_state = (*(char **)((char *)(partner) + 0x68));
                if ((*(int *)((char *)(other_state) + 0x294)) == 0) {
                    distance = vec_distance_xy(partner + 0x10, (Vector *)g_hero.motion.pos);
                    other_angle = vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos);
                    if (distance < other_angle && (*(float *)((char *)(other_state) + 0x20)) > 0.0f) {
                        (*(int *)((char *)(other_state) + 0x294)) = 1;
                        (state->unk_294) = 0;
                        ((object->next_seq) != 14 ? anim_start_blended_pal(object, 14, 0, 8) : (void)0);
                        moby_set_state(object, 0x18, 3);
                    }
                    break;
                }
                ++ids;
            } while ((short)id >= 0);
        }
        break;
    }
    case 29: {
        char *other_state;
        Moby *linked;

        linked = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
        other_state = (linked->pvars);
        if ((linked->state) != 5) {
            vec_spring_to_target(linked->rot, object->rot, (char *)state + 0x550, 0.0016755164f, 0.0033510327f, 0.12566373f);
            euler_rotation_basis(linked->rot_rows, linked->rot);
            (linked->position[2]) += (((*(float *)((char *)(other_state) + 0x5c)) - 1.2f) - (linked->position[2])) * 0.11f;
        }
        moby_l01_turn_toward_target_pal((char *)object, linked->position);
        if (vec_distance_xy((((char *)object->position)), linked->position) < 1.5f && (linked->state) != 5) {
            (linked->state) = 6;
            (object->position[0]) = (linked->position[0]);
            (object->position[1]) = (linked->position[1]);
            (object->position[2]) = (linked->position[2]) + 1.5f;
            (state->unk_554) = (linked->position[2]) + 0.75f;
            ((object->next_seq) != 0x1f ? anim_start_blended_pal(object, 0x1f, 0, 21) : (void)0);
            moby_set_state(object, 0x26, 7);
            (state->unk_584) = 0;
            (object->unk_BC) = 1;
        }
        break;
    }
    case 32: {
        char *linked;

        linked = (char *)(g_moby_l11_table + (state->unk_580) * 0x100);
        moby_l01_turn_toward_target_pal((char *)object, linked + 0x10);
        if (vec_distance_xy((((char *)object->position)), linked + 0x10) < 0.25f) {
            if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 8.0f) {
                (state->unk_290) = 1;
                ((object->next_seq) != 0x15 ? anim_start_blended_pal(object, 0x15, 0, 8) : (void)0);
                moby_set_state(object, 0x19, -1);
            } else {
                (state->unk_290) = 1;
                ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                moby_set_state(object, 0x1a, 3);
            }
            if ((state->unk_294) != 0) {
                ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                moby_set_state(object, 0x1c, 2);
            }
            moby_set_flag_bit((unsigned char *)linked, 5);
        }
        break;
    }
    case 38: {
        char *linked;

        linked = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
        math_spring_float_to_goal((float *)(linked + 0x18), (float *)((char *)state + 0x550), (state->unk_554),
                     0.00040000002f, 0.0024f, 0.040000003f);
        (object->position[2]) = (*(float *)((char *)(linked) + 0x18)) + 1.5f;
        if (math_fabs((*(float *)((char *)(linked) + 0x18)) - (state->unk_554)) < 0.1f) {
            ((object->next_seq) != 0x20 ? anim_start_blended_pal(object, 0x20, 0, 4) : (void)0);
            moby_set_state(object, 0x27, -1);
            ((*(unsigned char *)((char *)(linked) + 0x43)) != 1 ? anim_start_blended_pal(linked, 1, 0, 4) : (void)0);
        }
        angle = fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1]));
        if (FastDiffRots((object->rot[2]), angle) < 0.26179942f && (*(unsigned char *)((char *)(linked) + 0x43)) != 1) {
            anim_start_blended_pal(linked, 1, 0, 4);
            ((object->next_seq) != 0x20 ? anim_start_blended_pal(object, 0x20, 0, 4) : (void)0);
            break;
        }
        if ((*(unsigned char *)((char *)(linked) + 0x42)) != 1) break;
        if (math_is_value_within_step_pal(linked, 6.0f) != 0 || math_is_value_within_step_pal(linked, 12.0f) != 0 || math_is_value_within_step_pal(linked, 0.0f) != 0) {
            moby_transform_joint_to_world(linked, 1, (char *)&offset);
            FastVecSub(&side, (Vector *)g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, 0.6f);
            robot_spawn_debris_pal(linked, &side, &offset, 0, (float)(state->info.unk_15[1]));
            break;
        } else if (math_is_value_within_step_pal(linked, 3.0f) != 0 || math_is_value_within_step_pal(linked, 9.0f) != 0 || math_is_value_within_step_pal(linked, 15.0f) != 0) {
            moby_transform_joint_to_world(linked, 0, (char *)&offset);
            FastVecSub(&side, (Vector *)g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, 0.6f);
            robot_spawn_debris_pal(linked, &side, &offset, 0, (float)(state->info.unk_15[1]));
            break;
        }
        break;
    }
    case 39: {
        char *linked;

        linked = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
        if (math_is_value_within_step_pal(linked, 6.0f) != 0 || math_is_value_within_step_pal(linked, 12.0f) != 0 || math_is_value_within_step_pal(linked, 0.0f) != 0) {
            moby_transform_joint_to_world(linked, 1, (char *)&offset);
            FastVecSub(&side, (Vector *)g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, 0.6f);
            robot_spawn_debris_pal(linked, &side, &offset, 0, (float)(state->info.unk_15[1]));
            break;
        } else if (math_is_value_within_step_pal(linked, 3.0f) != 0 || math_is_value_within_step_pal(linked, 9.0f) != 0 || math_is_value_within_step_pal(linked, 15.0f) != 0) {
            moby_transform_joint_to_world(linked, 0, (char *)&offset);
            FastVecSub(&side, (Vector *)g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, 0.6f);
            robot_spawn_debris_pal(linked, &side, &offset, 0, (float)(state->info.unk_15[1]));
            break;
        }
        break;
    }
    case 40: {
        char *mount, *node, *next;

        if ((state->unk_564) == -1) break;
        moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.0027925272f, 0.0069813184f);
        node = g_path_l11_table[(state->unk_564)] + (state->unk_568) * 0x10;
        mount = (char *)(g_moby_l11_table + (state->unk_548) * 0x100);
        moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan((*(float *)((char *)(node) + 0x10)) - (object->position[0]), (*(float *)((char *)(node) + 0x14)) - (object->position[1])));
        (object->position[0]) = (*(float *)((char *)(mount) + 0x10));
        (object->position[1]) = (*(float *)((char *)(mount) + 0x14));
        (object->position[2]) = (*(float *)((char *)(mount) + 0x18)) + 1.5f;
        euler_rotation_basis(mount + 0xc0, object->rot);
        next = g_path_l11_table[(state->unk_564)] + (state->unk_568) * 0x10;
        angle = fast_arc_tan((*(float *)((char *)(next) + 0x10)) - (object->position[0]), (*(float *)((char *)(next) + 0x14)) - (object->position[1]));
        if (FastDiffRots((object->rot[2]), angle) <= 0.087266475f) {
            ++(state->unk_568);
            if ((state->unk_568) > 1) (state->unk_568) = 0;
            if ((object->seq) == 0x20 && (object->state_time) > 120) {
                ((object->next_seq) != 0x1f ? anim_start_blended_pal(object, 0x1f, 0, 8) : (void)0);
                anim_start_blended_pal(mount, 0, 0, 8);
            }
        }
        if ((state->unk_584) != 0) {
            STUB_printf(g_str_tribesman_debug);
            ((object->next_seq) != 0x20 ? anim_start_blended_pal(object, 0x20, 0, 4) : (void)0);
            anim_start_blended_pal(mount, 1, 0, 4);
            (state->unk_584) = 0;
            (object->state_time) = 0;
        }
        if ((object->seq) != 0x20) break;
        if (math_is_value_within_step_pal(mount, 6.0f) != 0 || math_is_value_within_step_pal(mount, 12.0f) != 0 || math_is_value_within_step_pal(mount, 0.0f) != 0) {
            moby_transform_joint_to_world(mount, 1, (char *)&offset);
            vec_build_spherical_offset(side.v, 0.6f, (object->rot[2]),
                          fast_arc_tan(vec_distance_xy(&offset, (Vector *)g_hero.motion.near_ground_point), g_hero.motion.near_ground_point[2] - offset.v[2]));
            robot_spawn_debris_pal(mount, &side, &offset, 0, (float)(state->info.unk_15[1]));
        } else if (math_is_value_within_step_pal(mount, 3.0f) != 0 || math_is_value_within_step_pal(mount, 9.0f) != 0 || math_is_value_within_step_pal(mount, 15.0f) != 0) {
            moby_transform_joint_to_world(mount, 0, (char *)&offset);
            vec_build_spherical_offset(side.v, 0.6f, (object->rot[2]),
                          fast_arc_tan(vec_distance_xy(&offset, (Vector *)g_hero.motion.near_ground_point), g_hero.motion.near_ground_point[2] - offset.v[2]));
            robot_spawn_debris_pal(mount, &side, &offset, 0, (float)(state->info.unk_15[1]));
        }
        break;
    }
    case 24:
        (state->unk_290) = 0;
        moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1])));
        if (((object->anim_flags) & 2) == 0 && (state->unk_578) == 0 && (object->seq) != 15) break;
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 8.0f) {
            (state->unk_290) = 1;
            ((object->next_seq) != 0x15 ? anim_start_blended_pal(object, 0x15, 0, 8) : (void)0);
            moby_set_state(object, 0x19, -1);
        } else {
            (state->unk_290) = 1;
            ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
            moby_set_state(object, 0x1a, 3);
        }
        if ((state->unk_294) != 0) {
            ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
            moby_set_state(object, 0x1c, 2);
        }
        break;
    case 31:
        moby_l01_turn_toward_target_pal((char *)object, (state->mount) + 0x10);
        if (vec_distance_xy((((char *)object->position)), (state->mount) + 0x10) < 2.1f) {
            ((object->next_seq) != 0 ? anim_start_blended_pal(object, 0, 0, 17) : (void)0);
            moby_set_state(object, 0x21, -1);
        }
        break;
    case 33:
        MobySpringTurn((struct family_27f9_object *)object, (float *)&state->brake, (*(float *)((char *)((state->mount)) + 0xf8)),
                     0.003f, 0.03f, 0.12566373f);
        FastVecSub(&offset, (state->mount) + 0x10, (((char *)object->position)));
        vec_scale_to_length(&offset, &offset, 0.120000005f);
        FastVecAdd((((char *)object->position)), (((char *)object->position)), &offset);
        if (vec_distance_xy((((char *)object->position)), (state->mount) + 0x10) < 0.05f) {
            moby_set_state(object, 1, 5);
            {
                char *dock = (state->mount);

                (*(QuadWord *)object->position) = (*(QuadWord *)((char *)(dock) + 0x10));
                (*(QuadWord *)object->rot) = (*(QuadWord *)((char *)(dock) + 0xf0));
            }
            ((int)object->collision) = 0;
            (object->flags) &= 0xafff;
            {
                char *dock_state = (*(char **)((char *)((state->mount)) + 0x68));

                (*(char **)((char *)(dock_state) + 0x27c)) = (char *)object;
                (*(int *)((char *)(dock_state) + 0x2c8)) = 0;
            }
            ((char *)state->child_280) = CreateMoby(0x911);
            if (((char *)state->child_280) != 0) {
                (*(unsigned char *)((char *)(((char *)state->child_280)) + 0x30)) = (object->update_dist);
                (*(unsigned char *)((char *)(((char *)state->child_280)) + 0x31)) = 0;
                func_002A0F48(((char *)state->child_280));
                {
                    Moby *carrier = ((char *)state->child_280);

                    (*(QuadWord *)carrier->position) = (*(QuadWord *)object->position);
                    (carrier->position[2]) += 0.75f;
                }
            }
            (state->unk_26C) = 1;
        }
        break;
    case 25:
        moby_turn_toward_position((struct family_27f9_object *)object, (float *)g_hero.moby, (float *)&state->brake, 0.001f, 0.01f, 0.1f);
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) > 12.0f) {
            ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
            moby_set_state(object, 0x1a, -1);
        }
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 2.5f) {
            ((object->next_seq) != 0x11 ? anim_start_blended_pal(object, 0x11, 0, 8) : (void)0);
            moby_set_state(object, 0x22, -1);
        }
        if (math_random_int_below(3) == 1 && ((object->anim_flags) & 2) != 0) {
            ((object->next_seq) != 0x19 ? anim_start_blended_pal(object, 0x19, 0, 8) : (void)0);
            if (math_random_int_below(3) == 1) ((object->next_seq) != 0x18 ? anim_start_blended_pal(object, 0x18, 0, 8) : (void)0);
            moby_set_state(object, 0x18, 3);
        }
        break;
    case 26:
        if ((state->unk_528) != 0) {
            if (tribesman_turn_toward_point_pal((char *)object, (char *)(Vector *)&g_hero.motion, (object->rot[2]), 7.0f, 0.25f, (state->angle_298)) != 0) {
                ((object->next_seq) != 0x15 ? anim_start_blended_pal(object, 0x15, 0, 8) : (void)0);
                moby_set_state(object, 0x19, -1);
            }
        } else {
            moby_turn_toward_target_and_step_pal((char *)object, (&g_hero.motion), (state->angle_298));
        }
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 8.0f) {
            ((object->next_seq) != 0x15 ? anim_start_blended_pal(object, 0x15, 0, 8) : (void)0);
            moby_set_state(object, 0x19, -1);
        }
        break;
    case 27:
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 2.5f) {
            angle = fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1]));
            if (FastDiffRots((object->rot[2]), angle) < 0.3490659f) {
                ((object->next_seq) != 0x11 ? anim_start_blended_pal(object, 0x11, 0, 5) : (void)0);
                moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
                moby_set_state(object, 0x22, 2);
                break;
            }
        }
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 2.5f) {
            moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan(g_hero.motion.pos[0] - (object->position[0]), g_hero.motion.pos[1] - (object->position[1])));
            break;
        }
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) > 5.0f) {
            moby_set_controller_speed_limits(object, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
            ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
            moby_set_state(object, 0x1c, -1);
        } else {
            moby_set_controller_speed_limits(object, 0.00080000004f, 0.020000001f, 0.0016755164f, 0.12566373f);
            moby_turn_toward_target_and_step_pal((char *)object, (&g_hero.motion), (state->angle_298));
        }
        break;
    case 30:
        if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 2.5f) {
            ((object->next_seq) != 0x11 ? anim_start_blended_pal(object, 0x11, 0, 2) : (void)0);
            moby_set_state(object, 0x22, -1);
            (state->unk_284) = -1;
            (state->move.braking) = 0.0012f;
        } else {
            (state->move.braking) = 0.006f;
            if (path_follow_nodes_pal((char *)object, g_path_l11_table[(state->unk_284)]) != 0) {
                if ((state->unk_294) == 1) {
                    ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                    moby_set_state(object, 0x1c, 2);
                } else {
                    (state->unk_290) = 1;
                    if (math_random_int_below(3) == 1) {
                        ((object->next_seq) != 14 ? anim_start_blended_pal(object, 14, 0, 8) : (void)0);
                        moby_set_state(object, 0x18, 3);
                    } else {
                        ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                        moby_set_state(object, 0x1a, 3);
                    }
                }
                (state->unk_284) = -1;
            }
        }
        break;
    case 34: {
        float range;

        (state->unk_290) = 0;
        range = moby_get_anim_value((char *)object);
        if ((object->seq) == 0x11 && range >= 10.0f && range <= 15.0f) {
            moby_transform_joint_to_world((char *)object, 2, (char *)&offset);
            side.v[0] = FastCos((object->rot[2])) * 0.5f;
            side.v[1] = FastSin((object->rot[2])) * 0.5f;
            side.v[2] = 0.0f;
            FastVecAdd(&offset, &offset, &side);
            coll_sweep_from_object(object, &offset, 1, 0.4f, (state->unk_28C), 1.0f, 0, 1, 0);
            side.v[0] = FastCos((object->rot[2]));
            side.v[1] = FastSin((object->rot[2]));
            side.v[2] = 0.0f;
            FastVecAdd(&offset, &offset, &side);
            coll_sweep_from_object(object, &offset, 1, 0.4f, (state->unk_28C), 1.0f, 0, 1, 0);
        } else (object->anim_speed) = 1.0f;
        if (((object->anim_flags) & 2) == 0) break;
        if ((state->info.health) > 1.0f) {
            ((object->next_seq) != 0x22 ? anim_start_blended_pal(object, 0x22, 0, 8) : (void)0);
            if (math_random_int_below(2) == 1) ((object->next_seq) != 14 ? anim_start_blended_pal(object, 14, 0, 8) : (void)0);
            moby_set_state(object, 0x23, -1);
        } else {
            ((object->next_seq) != 0x22 ? anim_start_blended_pal(object, 0x22, 0, 8) : (void)0);
            if (math_random_int_below(2) == 1) ((object->next_seq) != 14 ? anim_start_blended_pal(object, 14, 0, 8) : (void)0);
            moby_set_state(object, 0x23, -1);
        }
        if ((object->behavior) != 2) {
            moby_set_state(object, 0x19, -1);
            ((object->next_seq) != 0x15 ? anim_start_blended_pal(object, 0x15, 0, 8) : (void)0);
        }
        break;
    }
    case 35:
        if (((object->anim_flags) & 2) != 0) {
            if (vec_distance_xy((((char *)object->position)), (Vector *)g_hero.motion.pos) < 2.5f) {
                ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                moby_set_state(object, 0x1c, -1);
            } else {
                ((object->next_seq) != 15 ? anim_start_blended_pal(object, 15, 0, 8) : (void)0);
                moby_set_state(object, 0x1c, -1);
            }
        }
        break;
    case 1:
    default:
        break;
    }
    tribesman_rearm_guard_nodes_pal((char *)object);
    if (math_fabs((object->position[2]) - old_z) < 0.005f) (object->position[2]) = old_z;
}
