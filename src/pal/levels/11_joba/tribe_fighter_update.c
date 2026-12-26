#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TribeFighterVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x2];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0xE8];
    /* 0x110 */ f32 target[4];
    /* 0x120 */ u8 pad_120[0xC];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0x34];
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ u8 pad_168[0xC];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0xE8];
    /* 0x260 */ s16 unk_260;
    /* 0x262 */ u8 pad_262[0x2];
    /* 0x264 */ s16 unk_264;
    /* 0x266 */ s16 unk_266;
    /* 0x268 */ u8 pad_268[0x4];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 pad_270[0x4];
    /* 0x274 */ void *mount;
    /* 0x278 */ void *unk_278;
    /* 0x27C */ u8 pad_27C[0x4];
    /* 0x280 */ void *saddle;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ u8 pad_288[0x4];
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ f32 margin;
    /* 0x29C */ void *hurt_effect;
    /* 0x2A0 */ u8 pad_2A0[0x68];
    /* 0x308 */ f32 turn_angle;
    /* 0x30C */ u8 pad_30C[0x21C];
    /* 0x528 */ s32 unk_528;
    /* 0x52C */ u8 pad_52C[0x14];
    /* 0x540 */ s32 partner_kind;
    /* 0x544 */ u8 pad_544[0x4];
    /* 0x548 */ s32 unk_548;
    /* 0x54C */ s32 unk_54C;
    /* 0x550 */ u8 pad_550[0x4];
    /* 0x554 */ f32 unk_554;
    /* 0x558 */ s32 unk_558;
    /* 0x55C */ void *partner;
    /* 0x560 */ s32 bump_count;
    /* 0x564 */ s32 unk_564;
    /* 0x568 */ s32 unk_568;
    /* 0x56C */ s32 unk_56C;
    /* 0x570 */ s32 unk_570;
    /* 0x574 */ f32 unk_574;
    /* 0x578 */ s32 unk_578;
    /* 0x57C */ s32 unk_57C;
    /* 0x580 */ u8 pad_580[0x20];
    /* 0x5A0 */ f32 unk_5A0[4];
    /* 0x5B0 */ s32 unk_5B0;
    /* 0x5B4 */ s32 unk_5B4;
} TribeFighterVars;

/* func_PAL_L11_0042AFE0, the PAL copy of func_L11_00425F10: the same C at 50 Hz. Animation
   blend frames and the 0x260 timer are scaled by ((s32)(x) * 5 + 2) / 6 (constants folded:
   10 -> 8, 30 -> 25, 40 -> 33, the 300 timer limit -> 250), per-frame speeds are x6/5 and
   per-frame accelerations x36/25; the 15-degree facing test stays, the shared vector scale
   0.5f becomes 0.6f and the two 11.0f animation-frame tests become 14.0f and 12.0f.
   PAL-own callees take their func_PAL_ names. */

/* func_L11_00425F10: the level's two-switch AI update (state 0x95, then animation state 0x20).
   Built -G8 -g in its own unit: D_L11_001B0FEC/0FF8/0FFC are $gp-relative in ordinary flow,
   while the incomplete sda arrays below keep retail's lui form outside delay slots (and the
   $gp store of D_L11_001AED04 inside one). -g supplies the pre-div.s nop pair.
   The moby table base is read-only here; its const qualifier lets sched1 order the
   0x548 load before the 0x290 store as retail does. */

/* The hero block at g_hero; 0x80 is the position read as g_hero_position elsewhere. */

extern u8 *const g_moby_l11_table[] __attribute__((sda));
extern u8 *g_arena_camera_table[] __attribute__((sda));
extern void *g_group_id_lists[];
extern s32 *g_path_l11_table[];
extern s32 g_enemy_freeze_flag[];
extern s32 g_active_rider_count[] __attribute__((sda));
extern s32 g_tribe_group_limit __attribute__((sda));
extern s32 g_tribe_fighter_spark_color_a __attribute__((sda));
extern s32 g_tribe_fighter_spark_color_b __attribute__((sda));
extern f32 g_tribe_fighter_spark_frame_scale __attribute__((sda));
extern char g_identity_l11_matrix[] __attribute__((sda));

extern void anim_start_blended_pal(u8 *a0, u32 a1, u32 a2, u32 a3);
extern f32 FastCos(f32 a0);
extern f32 FastSin(f32 a0);
extern void FastVecAdd(void *, void *, void *);
extern s32 jobian_lieutenant_update_pal(u8 *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_arc_tan(f32, f32);
extern f32 fast_subtract_rotations(f32, f32);
extern s32 flag_is_third_pending_set(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 math_random_int_range(s32, s32);
extern f32 moby_get_anim_value(u8 *);
extern f32 coll_probe_ground_height_below(void *, s32, f32);
extern s32 math_random_int_below(s32);
extern void moby_set_controller_speed_limits(u8 *, f32, f32, f32, f32);
extern s32 moby_count_group_not_in_state(s32, s32);
extern u8 *moby_find_linked_object(u8 *);
extern s32 moby_step_controller_pal(u8 *, void *, f32);
extern s32 path_follow_nodes_pal(u8 *, void *);
extern s32 path_set_follower_nodes(u8 *, void *, s32, s32);
extern int moby_l01_turn_toward_target_pal(u8 *, void *);
extern s32 moby_turn_toward_target_and_step_pal(u8 *, void *, f32);
extern f32 vec_spring_to_target(void *, void *, void *, f32, f32, f32);
extern void euler_rotation_basis(void *, void *);
extern f32 math_spring_float_to_goal(void *, void *, f32, f32, f32, f32);
extern f32 math_fabs(f32);
extern s32 math_is_value_within_step_pal(u8 *, f32);
extern char *SpawnStateVectorMoby(u8 *, f32 *, f32 *, f32);
extern f32 math_random_float_range(f32, f32);
extern void *part_spawn_ground_effect(void *, u32, u32, u32, s32, void *, f32, f32, f32, s32);
extern f32 moby_turn_toward_position(u8 *, void *, void *, f32, f32, f32);
extern void moby_set_flag_bit(u8 *, s32);
extern int coll_sweep_from_object(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 flag_set_second_pending(u8 *);
extern void DeleteMoby(void *);
extern s32 moby_dispatch_action_by_kind(u8 *, void *);
extern void SetDeathBits_pal(u8 *, s32, s32);
extern void part_queue_moby_for_glow(u8 *, s32, void *);
extern void moby_copy_joint_transform_to_object(u8 *, void *, s32, s32);
extern void part_spawn_explosion_with_sparks_pal(u8 *, void *, f32, f32, s32);
extern s32 tribesman_tick_linked_clock(u8 *);
extern void func_002A0F48(void *);
extern void build_axis_rotation_quaternion(void *, s32, f32);
extern void saur_beast_prepare_two_stage_anim_pal(u8 *arg0);
extern int saur_beast_walk_to_target_pal(u8 *object, void *target, f32 desiredHeading, f32 speed, f32 stopDistance, f32 margin);
extern void FastVecSub(void *, void *, void *);
extern f32 FastDiffRots(f32, f32);
extern void vec_scale_to_length(void *, void *, f32);
extern int moby_move_over_ground(void *, void *, void *, f32, f32, f32, f32, int);

/* Updates one of the Joba tribe fighters (a sibling of the Tribesman). It picks animations
   from its mode, chases and faces the hero, throws spark shots, rides or follows a linked
   partner, and removes itself when it is done (PAL: 50 Hz timings). */
void tribe_fighter_update_pal(Moby *moby) {
    f32 step_vec[4] __attribute__((aligned(16)));
    f32 side_vec[4] __attribute__((aligned(16)));
    f32 spawn_pos[4] __attribute__((aligned(16)));
    f32 spawn_dir[4] __attribute__((aligned(16)));
    TribeFighterVars *vars;
    f32 start_z;
    f32 max_turn;
    f32 turn_angle;
    s32 i1_9;
    s32 phase;
    f32 best_distance;
    s32 node_index;
    s32 best_node;
    f32 node_distance;
    s32 i1_2;
    s32 i1_8;
    f32 f1_4;
    s32 action_result;
    u8 *partner;
    u8 *rider;
    u8 *spawned;
    Moby *linked;
    u8 *linked_vars;
    f32 tilt_angle;
    f32 f1_7;
    f32 anim_value;
    f32 anim_value_b;
    s32 flag;
    s32 roll;
    Moby *target_moby;
    u8 target_anim;
    s32 *path_a;
    f32 path_a_distance;
    s32 *path_b;
    f32 path_b_distance;
    f32 f2_23;
    u8 group_id;
    u16 *member_ptr;
    u8 *moby_table;
    u8 *member;
    u8 *member_vars;
    f32 member_distance;
    Moby *mount;
    u8 *mount_vars;
    Moby *mount_b;
    f32 f2_32;
    u8 *mount_c;
    s32 *path_point;
    s32 *path_point_b;
    u8 *mount_d;
    f32 f2_19;
    f32 f2_20;
    s32 roll_b;
    f32 f2_22;
    f32 spark_size;
    f32 anim_frame;
    s32 spark_sign;
    f32 f2_28;
    f32 spark_size_b, anim_frame_c;
    f32 anim_frame_b;
    s32 spark_sign_b;

    if (g_enemy_freeze_flag[0] != 0)
        return;
    if (g_hero.state.current == HERO_STATE_STAND_STILL && moby->behavior != 4)
        return;
    start_z = moby->position[2];
    vars = moby->pvars;
    if (jobian_lieutenant_update_pal(moby) != 0) {
        DeleteMoby(moby);
        return;
    }
    switch (moby->behavior) {
    case 9:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 6.0f) {
            max_turn = 1.5707965f;
            turn_angle = fast_subtract_rotations(fast_arc_tan(g_hero.moby->position[0] - moby->position[0],
                                            g_hero.moby->position[1] - moby->position[1]),
                              moby->rot[2]);
            if (flag_is_third_pending_set(moby) != 0)
                turn_angle = -turn_angle;
            if (turn_angle > max_turn)
                turn_angle = max_turn;
            else if (turn_angle < -max_turn)
                turn_angle = -max_turn;
            vars->turn_angle = turn_angle;
        }
        if (g_hero.items[0].item_id != 0x41)
            moby->behavior = 0;
        break;
    case 0:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0022f, 0.055000003f, 0.0016755164f, 0.12566373f);
        if (vars->unk_264 == 2) {
            if (vars->unk_284 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, 0x1A, 2);
            }
            if (vars->unk_548 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, 0x19, 2);
            } else if (vars->unk_294 == 1) {
                if (moby->next_seq != 0xA)
                    anim_start_blended_pal(moby, 0xA, math_random_int_below(4), ((s32)(math_random_int_range(7, 0x14)) * 5 + 2) / 6);
                moby_set_state(moby, 0x13, 2);
            } else {
                if (vars->unk_570 != 0) {
                    if (moby->next_seq != 2)
                        anim_start_blended_pal(moby, 2, 0, 0x8);
                    moby_set_state(moby, 0x13, 3);
                } else {
                    vars->unk_290 = 1;
                    if (moby->next_seq != 2)
                        anim_start_blended_pal(moby, 2, 0, 0x21);
                    moby_set_state(moby, 0x13, 3);
                }
            }
        } else if (vars->unk_266 != 0) {
            if (vars->unk_558 != -1) {
                phase = vars->bump_count;
                if (phase == 1) {
                    if (moby->next_seq != 9)
                        anim_start_blended_pal(moby, 9, 0, ((s32)(math_random_int_range(5, 0xF)) * 5 + 2) / 6);
                    moby_set_state(moby, 6, -1);
                } else if (phase >= 2) {
                    if (moby->next_seq != 3)
                        anim_start_blended_pal(moby, 3, 0, ((s32)(math_random_int_range(5, 0xF)) * 5 + 2) / 6);
                    moby_set_state(moby, 7, -1);
                    moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.004886923f, 0.31415933f);
                }
            }
            if (vars->unk_548 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, 0x19, 2);
            }
            if ((u16)(vars->unk_264 - 1) < 2) {
                if (vars->unk_294 == 1) {
                    if (moby->next_seq != 0xA)
                        anim_start_blended_pal(moby, 0xA, 0, ((s32)(math_random_int_range(0xA, 0x14)) * 5 + 2) / 6);
                    moby_set_state(moby, 0x13, 2);
                } else if (vars->unk_570 != 0) {
                    if (moby->next_seq != 2)
                        anim_start_blended_pal(moby, 2, 0, 0x21);
                    moby_set_state(moby, 0x13, 3);
                } else {
                    vars->unk_290 = 1;
                    if (moby->next_seq != 2)
                        anim_start_blended_pal(moby, 2, 0, 0x8);
                    moby_set_state(moby, 0x13, 3);
                }
            }
            vars->unk_266 = 0;
        }
        break;
    case 1:
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0022f, 0.055000003f, 0.005445428f, 0.35604724f);
            vars->unk_12C = 6.0f;
        }
        if ((u16)(vars->unk_264 - 1) < 2) {
            if (vars->unk_284 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                best_distance = 100.0f;
                moby_set_state(moby, 0x1A, 2);
                node_index = 0;
                best_node = 0;
                for (; node_index < *g_path_l11_table[vars->unk_284]; ) {
                    node_distance = vec_distance_xy(moby->position, (u8 *)g_path_l11_table[vars->unk_284] + 0x10 + node_index * 0x10);
                    if (node_distance < best_distance) {
                        best_distance = node_distance;
                        best_node = node_index;
                    }
                    node_index++;
                }
                path_set_follower_nodes(moby, g_path_l11_table[vars->unk_284], -1, best_node);
            }
            if (vars->unk_548 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, 0x19, 2);
            } else if (vars->unk_294 == 1) {
                if (moby->next_seq != 0xA)
                    anim_start_blended_pal(moby, 0xA, math_random_int_below(4), ((s32)(math_random_int_range(7, 0x14)) * 5 + 2) / 6);
                moby_set_state(moby, 0x13, 2);
            } else {
                vars->unk_290 = 1;
                if (moby->next_seq != 2)
                    anim_start_blended_pal(moby, 2, 0, 0x21);
                moby_set_state(moby, 0x13, 3);
            }
        }
        break;
    case 2:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.005445428f, 0.35604724f);
        if ((u16)(vars->unk_264 - 1) >= 2 && moby->state != 0x19 && math_random_int_below(4) == 1) {
            moby->anim_speed = 1.0f;
            if (moby->next_seq != 2)
                anim_start_blended_pal(moby, 2, 0, 0x8);
            moby_set_state(moby, 0xE, 1);
            vars->bump_count = 0;
            vars->unk_260 = ((s32)(math_random_int_range(0x244, 0x258)) * 5 + 2) / 6;
        }
        if (g_hero.state.current == HERO_STATE_RIDE && vars->unk_558 != -1) {
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, ((s32)(math_random_int_range(5, 0xF)) * 5 + 2) / 6);
            moby_set_state(moby, 7, 8);
            moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.004886923f, 0.31415933f);
        }
        break;
    case 8:
        if (g_hero.state.current != HERO_STATE_RIDE) {
            if (vars->unk_548 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, 0x19, 2);
            } else {
                if (moby->next_seq != 0xA)
                    anim_start_blended_pal(moby, 0xA, 0, 0x8);
                moby_set_state(moby, 0x13, 2);
            }
        }
        break;
    case 4:
        if (vars->unk_20 > 0.0f)
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                           g_hero.motion.pos[1] - moby->position[1]));
        action_result = moby_dispatch_action_by_kind(moby, (u8 *)vars + 0x60);
        if (action_result & 1) {
            DeleteMoby(vars->unk_278);
            g_active_rider_count[0] = g_active_rider_count[0] - 1;
            SetDeathBits_pal(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (action_result & 2) {
            vars->unk_26 = 0;
            if ((u16)(vars->unk_264 - 1) < 2) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, 0x17, 2);
                if (vec_distance_xy(moby->position, g_hero.motion.pos) < 6.5f &&
                    FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                     g_hero.motion.pos[1] - moby->position[1])) < 0.6108653f) {
                    if (moby->next_seq != 5)
                        anim_start_blended_pal(moby, 5, 1, 3);
                    moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
                    moby_set_state(moby, 0x1D, 2);
                }
            } else if (vars->unk_558 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, ((s32)(math_random_int_range(5, 0xF)) * 5 + 2) / 6);
                moby_set_state(moby, 7, 0);
                moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.004886923f, 0.31415933f);
            } else {
                if (moby->next_seq != 0)
                    anim_start_blended_pal(moby, 0, 0, 0x8);
                moby_set_state(moby, 0xE, 1);
                vars->unk_260 = ((s32)(math_random_int_range(0x244, 0x258)) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
        if (vars->unk_294 == 1) {
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 0x8);
            moby_set_state(moby, 0x17, 2);
            if (vars->unk_284 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, 0x1A, 2);
            }
        }
        if ((u16)(vars->unk_264 - 1) >= 2) {
            if (moby->next_seq != 0xB)
                anim_start_blended_pal(moby, 0xB, 0, 0x19);
            moby_set_state(moby, 0xE, 1);
            vars->unk_260 = ((s32)(math_random_int_range(0x244, 0x258)) * 5 + 2) / 6;
            vars->bump_count = 0;
        }
        break;
    case 5:
        if (vars->unk_278 != 0)
            moby_copy_joint_transform_to_object(moby, vars->unk_278, 1, 0);
        partner = vars->mount;
        qcopy(moby->position, partner + 0x10);
        qcopy(moby->rot, partner + 0xF0);
        rider = vars->saddle;
        qcopy(rider + 0x10, moby->position);
        qcopy(rider + 0xF0, moby->rot);
        qcopy(rider + 0x10, moby->position);
        *(f32 *)(rider + 0x18) = *(f32 *)(rider + 0x18) + 0.65f;
        if (vars->unk_26C == 0) {
            part_spawn_explosion_with_sparks_pal(moby, ((u8 *)vars->unk_278) + 0x10, 0.5f, 3.0f, -1);
            DeleteMoby(vars->unk_278);
            DeleteMoby(vars->saddle);
            *(s32 *)(*(u8 **)(((u8 *)vars->mount) + 0x68) + 0x27C) = 0;
            moby_set_state(moby, 2, 6);
        } else if (tribesman_tick_linked_clock(moby) != 0) {
            part_spawn_explosion_with_sparks_pal(moby, ((u8 *)vars->unk_278) + 0x10, 0.5f, 3.0f, -1);
            DeleteMoby(vars->unk_278);
            DeleteMoby(vars->saddle);
            *(s32 *)(*(u8 **)(((u8 *)vars->mount) + 0x68) + 0x27C) = 0;
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0);
            moby_set_state(moby, 3, 6);
        }
        break;
    case 6:
        if (flag_set_second_pending(moby) != 0) {
            spawned = CreateMoby(0x9AC);
            vars->hurt_effect = spawned;
            if (spawned != 0) {
                spawned[0x30] = moby->update_dist;
                *(u16 *)(((u8 *)vars->hurt_effect) + 0x32) = (u16)moby->draw_dist;
                (((u8 *)vars->hurt_effect))[0x31] = 1;
                *(s64 *)(((u8 *)vars->hurt_effect) + 0x38) = moby->light;
                func_002A0F48(vars->hurt_effect);
                *(s32 *)(((u8 *)vars->hurt_effect) + 0x98) = 0;
                moby_copy_joint_transform_to_object(moby, vars->hurt_effect, 3, 0);
                vars->unk_290 = 1;
                moby->rot[0] = 0.0f;
                moby->rot[1] = 0.0f;
                euler_rotation_basis(moby->rot_rows, moby->rot);
            } else {
                DeleteMoby(moby);
                return;
            }
        }
        break;
    case 7:
        vars->unk_290 = 0;
        linked = g_moby_l11_table[0] + (vars->unk_548 << 8);
        linked_vars = linked->pvars;
        if (moby->state != 0x22) {
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                           g_hero.motion.pos[1] - moby->position[1]));
            tilt_angle = fast_arc_tan(vec_distance_xy(moby->position, g_hero.motion.near_ground_point),
                                 g_hero.motion.near_ground_point[2] - moby->position[2]);
            build_axis_rotation_quaternion(linked_vars + 0x10, 1, -tilt_angle);
        }
        moby->position[0] = linked->position[0];
        moby->position[1] = linked->position[1];
        moby->position[2] = linked->position[2] + 1.5f;
        euler_rotation_basis(linked->rot_rows, moby->rot);
        if ((u16)(vars->unk_264 - 1) >= 2 && moby->state != 0x20) {
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0x8);
            anim_start_blended_pal(linked, 0, 0, 0x8);
            moby_set_state(moby, 0x22, -1);
        }
        if (moby->state == 0x22 && vars->unk_264 == 2) {
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0x8);
            moby_set_state(moby, 0x21, -1);
            anim_start_blended_pal(linked, 1, 0, 0x8);
        }
        break;
    }

    switch (moby->state) {
    case 1:
        break;
    case 2:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
            moby->collision = moby->pclass->collision;
            moby_set_state(moby, 0xE, 1);
            if (vars->unk_260 < 0xFA)
                vars->unk_260 = ((s32)(math_random_int_range(0x1E0, 0x258)) * 5 + 2) / 6;
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 0x8);
        }
        anim_value = moby_get_anim_value(moby);
        if (anim_value >= 10.0f)
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        if (anim_value >= 1.5f && anim_value <= 17.0f) {
            step_vec[0] = FastCos(moby->rot[2] + 3.141593f) * 0.15f;
            step_vec[1] = FastSin(moby->rot[2] + 3.141593f) * 0.15f;
            step_vec[2] = 0.0f;
            FastVecAdd(moby->position, moby->position, step_vec);
            side_vec[0] = FastCos(moby->rot[2] + 1.5707965f) * 0.05f;
            side_vec[1] = FastSin(moby->rot[2] + 1.5707965f) * 0.05f;
            side_vec[2] = 0.0f;
            FastVecAdd(moby->position, moby->position, side_vec);
        }
        break;
    case 3:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
            moby->collision = moby->pclass->collision;
            moby_set_state(moby, 0xE, 1);
            if (vars->unk_260 < 0xFA)
                vars->unk_260 = ((s32)(math_random_int_range(0x1E0, 0x258)) * 5 + 2) / 6;
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 0x8);
        }
        anim_value_b = moby_get_anim_value(moby);
        if (anim_value_b >= 10.0f)
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        if (anim_value_b >= 1.5f && anim_value_b <= 17.0f) {
            step_vec[0] = FastCos(moby->rot[2] + 3.141593f) * 0.15f;
            step_vec[1] = FastSin(moby->rot[2] + 3.141593f) * 0.15f;
            step_vec[2] = 0.0f;
            side_vec[0] = FastCos(moby->rot[2] + 1.5707965f) * 0.05f;
            side_vec[1] = FastSin(moby->rot[2] + 1.5707965f) * 0.05f;
            side_vec[2] = 0.0f;
            qcopy(spawn_pos, moby->position);
            FastVecAdd(spawn_pos, moby->position, side_vec);
            FastVecAdd(spawn_pos, moby->position, step_vec);
            moby_move_over_ground(moby, moby->position, spawn_pos, 0.5f, 0.55f, 0.5f, 0.523598849773407f, 0);
        }
        break;
    case 5:
        if (vars->partner != 0) {
            flag = vars->partner_kind;
            if (flag == 1 && moby->seq == 0xD) {
                roll = math_random_int_below(0xC8);
                if (roll == flag) {
                    if (moby->next_seq != 0xC)
                        anim_start_blended_pal(moby, 0xC, 0, 0x19);
                    if (math_random_int_below(3) == roll && moby->next_seq != 0xB)
                        anim_start_blended_pal(moby, 0xB, 0, 0x19);
                }
            }
            if ((u8)(moby->seq - 0xB) < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                if (moby->next_seq != 0xE)
                    anim_start_blended_pal(moby, 0xE, 0, 0x19);
                target_moby = vars->partner;
                if (target_moby->oclass == 0xCF6) {
                    *(s32 *)(target_moby->pvars + 0x540) = 1;
                    vars->partner_kind = 2;
                }
            }
            if (moby->seq == 0xE && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                if (moby->next_seq != 0xF)
                    anim_start_blended_pal(moby, 0xF, 0, 0x19);
                if (vars->partner_kind == 1 && moby->next_seq != 0xD)
                    anim_start_blended_pal(moby, 0xD, 0, 0x19);
            }
            if (vars->partner_kind == 1 && moby->seq == 0xF && moby->next_seq != 0xE)
                anim_start_blended_pal(moby, 0xE, 0, 0x11);
            if (vars->partner_kind == 3) {
                target_anim = (((u8 *)vars->partner))[0x42];
                if (target_anim == 0xE && moby->next_seq != target_anim)
                    anim_start_blended_pal(moby, 0xE, 0, 0x1D);
            }
        }
        break;
    case 6:
        vars->unk_290 = 1;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 7, -1);
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 0x19);
            vars->unk_290 = 0;
        }
        break;
    case 7:
        if (path_follow_nodes_pal(moby, g_path_l11_table[vars->unk_558]) != 0) {
            moby_set_state(moby, 8, -1);
            if (moby->next_seq != 9)
                anim_start_blended_pal(moby, 9, 0, 0x11);
        }
        break;
    case 8:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(moby, 0.0022f, 0.055000003f, 0.0016755164f, 0.12566373f);
            if (moby_count_group_not_in_state(moby->group, -1) >= 2) {
                vars->partner = moby_find_linked_object(moby);
                moby_set_state(moby, 0xA, -1);
                if (moby->next_seq != 0xD)
                    anim_start_blended_pal(moby, 0xD, 0, 0x19);
                vars->partner_kind = 1;
                if ((((u8 *)vars->partner))[0x42] == 0xD) {
                    if (moby->next_seq != 0xF)
                        anim_start_blended_pal(moby, 0xF, 0, 0x19);
                    vars->partner_kind = 2;
                }
            }
        }
        break;
    case 10:
        moby_step_controller_pal(moby, moby->position, fast_arc_tan(*(f32 *)(((u8 *)vars->partner) + 0x10) - moby->position[0],
                                                       *(f32 *)(((u8 *)vars->partner) + 0x14) - moby->position[1]));
        if (FastDiffRots(moby->rot[2], fast_arc_tan(*(f32 *)(((u8 *)vars->partner) + 0x10) - moby->position[0],
                                                              *(f32 *)(((u8 *)vars->partner) + 0x14) - moby->position[1])) < 0.087266475f)
            moby_set_state(moby, 5, -1);
        break;
    case 11:
        moby_set_controller_speed_limits(moby, 0.0022f, 0.055000003f, 0.005445428f, 0.35604724f);
        if (path_follow_nodes_pal(moby, g_path_l11_table[vars->unk_54C]) != 0) {
            moby_set_state(moby, 0xC, -1);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 0x11);
        }
        break;
    case 12:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            path_a = g_path_l11_table[vars->unk_54C];
            path_a_distance = vec_distance_xy(moby->position, path_a + 4);
            if (vec_distance_xy(moby->position, (u8 *)path_a + *path_a * 0x10) < path_a_distance)
                path_set_follower_nodes(moby, g_path_l11_table[vars->unk_54C], 0, *path_a - 1);
            else
                path_set_follower_nodes(moby, g_path_l11_table[vars->unk_54C], *path_a - 1, 0);
            moby_set_state(moby, 0xB, -1);
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 0x11);
        }
        break;
    case 14:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 0x11);
            moby_set_state(moby, 0xF, -1);
            if (vars->unk_56C != -1)
                moby_set_state(moby, 0x11, -1);
        }
        break;
    case 15:
        moby_l01_turn_toward_target_pal(moby, vars->target);
        if (vec_distance_xy(moby->position, vars->target) < 2.0f) {
            moby_set_state(moby, 0x10, -1);
            if (moby->next_seq != 9)
                anim_start_blended_pal(moby, 9, 0, 0x11);
        }
        break;
    case 17:
        moby_set_controller_speed_limits(moby, 0.0022f, 0.055000003f, 0.005445428f, 0.35604724f);
        if (path_follow_nodes_pal(moby, g_path_l11_table[vars->unk_56C]) != 0) {
            moby_set_state(moby, 0x12, -1);
            if (moby->next_seq != 9)
                anim_start_blended_pal(moby, 9, 0, 0x11);
        }
        break;
    case 18:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            path_b = g_path_l11_table[vars->unk_56C];
            path_b_distance = vec_distance_xy(moby->position, path_b + 4);
            if (vec_distance_xy(moby->position, (u8 *)path_b + *path_b * 0x10) < path_b_distance)
                path_set_follower_nodes(moby, g_path_l11_table[vars->unk_56C], 0, *path_b - 1);
            else
                path_set_follower_nodes(moby, g_path_l11_table[vars->unk_56C], *path_b - 1, 0);
            moby_set_state(moby, 0x11, -1);
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 0x11);
        }
        break;
    case 23:
        if (vars->unk_57C != -1) {
            moby_set_state(moby, 0x18, -1);
        } else if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f &&
                   FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                    g_hero.motion.pos[1] - moby->position[1])) < 0.3490659f) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 5);
            moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
            moby_set_state(moby, 0x1C, 2);
        } else if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                           g_hero.motion.pos[1] - moby->position[1]));
        } else if (vars->unk_528 != 0) {
            if (saur_beast_walk_to_target_pal(moby, &g_hero.motion, moby->rot[2], 7.0f, 0.25f, vars->margin) != 0) {
                group_id = moby->group;
                if (g_tribe_group_limit >= group_id && moby_count_group_not_in_state(group_id, -1) >= 2) {
                    moby_table = g_moby_l11_table[0];
                    member_ptr = g_group_id_lists[moby->group];
                    do {
                        member = moby_table + ((*member_ptr & 0x7FFF) << 8);
                        member_vars = *(u8 **)(member + 0x68);
                        if (*(s32 *)(member_vars + 0x294) == 0) {
                            member_distance = vec_distance_xy(member + 0x10, g_hero.motion.pos);
                            if (member_distance < vec_distance_xy(moby->position, g_hero.motion.pos) && *(f32 *)(member_vars + 0x20) > 0.0f) {
                                *(s32 *)(member_vars + 0x294) = 1;
                                vars->unk_294 = 0;
                                if (moby->next_seq != 2)
                                    anim_start_blended_pal(moby, 2, 0, 0x8);
                                moby_set_state(moby, 0x13, 3);
                            }
                            break;
                        }
                    } while (*(s16 *)member_ptr++ >= 0);
                }
            }
        } else {
            moby_turn_toward_target_and_step_pal(moby, g_hero.motion.pos, vars->margin);
        }
        break;
    case 24:
        vars->unk_290 = 0;
        moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.004886923f, 0.33510327f);
        *(VecQuad *)step_vec = *(VecQuad *)&g_arena_camera_table[0][(vars->unk_57C << 7) + 0x30];
        moby_l01_turn_toward_target_pal(moby, step_vec);
        if (vec_distance_xy(moby->position, step_vec) < 1.5f) {
            if (moby->next_seq != 0x12)
                anim_start_blended_pal(moby, 0x12, 0, 0xD);
            moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0051661753f, 0.33510327f);
            moby_set_state(moby, 0x1B, 2);
        }
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 5);
            moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0051661753f, 0.33510327f);
            moby_set_state(moby, 0x1D, 2);
        }
        break;
    case 25:
        mount = g_moby_l11_table[0] + (vars->unk_548 << 8);
        mount_vars = mount->pvars;
        if (mount->state != 5) {
            vec_spring_to_target(mount->rot, moby->rot, (u8 *)vars + 0x550, 0.0016755164f, 0.0033510327f, 0.12566373f);
            euler_rotation_basis(mount->rot_rows, mount->rot);
            mount->position[2] = mount->position[2] + ((*(f32 *)(mount_vars + 0x5C) - 1.2f) - mount->position[2]) * 0.11f;
        }
        moby_l01_turn_toward_target_pal(moby, mount->position);
        if (vec_distance_xy(moby->position, mount->position) < 1.5f && mount->state != 5) {
            mount->state = 6;
            moby->position[0] = mount->position[0];
            moby->position[1] = mount->position[1];
            moby->position[2] = mount->position[2] + 1.5f;
            vars->unk_554 = mount->position[2] + 0.75f;
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0x15);
            moby_set_state(moby, 0x20, 7);
            moby->unk_BC = 1;
        }
        break;
    case 32:
        mount_b = g_moby_l11_table[0] + (vars->unk_548 << 8);
        math_spring_float_to_goal(&mount_b->position[2], (u8 *)vars + 0x550, vars->unk_554, 0.00040000002f, 0.0024f, 0.040000003f);
        moby->position[2] = mount_b->position[2] + 1.5f;
        if (math_fabs(mount_b->position[2] - vars->unk_554) < 0.1f) {
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 4);
            moby_set_state(moby, 0x21, -1);
            if (mount_b->next_seq != 1)
                anim_start_blended_pal(mount_b, 1, 0, 4);
        }
        if (FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                              g_hero.motion.pos[1] - moby->position[1])) < 0.26179942f &&
            mount_b->next_seq != 1) {
            anim_start_blended_pal(mount_b, 1, 0, 4);
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 4);
        } else if (mount_b->seq == 1) {
            if (math_is_value_within_step_pal(mount_b, 6.0f) != 0 || math_is_value_within_step_pal(mount_b, 12.0f) != 0 || math_is_value_within_step_pal(mount_b, 0.0f) != 0) {
                moby_transform_joint_to_world((u32)mount_b, 1, step_vec);
                FastVecSub(side_vec, g_hero.motion.near_ground_point, step_vec);
                vec_scale_to_length(side_vec, side_vec, 0.6f);
                SpawnStateVectorMoby(mount_b, side_vec, step_vec, 1.0f);
            } else if (math_is_value_within_step_pal(mount_b, 3.0f) != 0 || math_is_value_within_step_pal(mount_b, 9.0f) != 0 || math_is_value_within_step_pal(mount_b, 15.0f) != 0) {
                moby_transform_joint_to_world((u32)mount_b, 0, step_vec);
                FastVecSub(side_vec, g_hero.motion.near_ground_point, step_vec);
                vec_scale_to_length(side_vec, side_vec, 0.6f);
                SpawnStateVectorMoby(mount_b, side_vec, step_vec, 1.0f);
            }
        }
        break;
    case 33:
        mount_c = g_moby_l11_table[0] + (vars->unk_548 << 8);
        if (math_is_value_within_step_pal(mount_c, 6.0f) != 0 || math_is_value_within_step_pal(mount_c, 12.0f) != 0 || math_is_value_within_step_pal(mount_c, 0.0f) != 0) {
            moby_transform_joint_to_world((u32)mount_c, 1, step_vec);
            FastVecSub(side_vec, g_hero.motion.near_ground_point, step_vec);
            vec_scale_to_length(side_vec, side_vec, 0.6f);
            SpawnStateVectorMoby(mount_c, side_vec, step_vec, 1.0f);
        } else if (math_is_value_within_step_pal(mount_c, 3.0f) != 0 || math_is_value_within_step_pal(mount_c, 9.0f) != 0 || math_is_value_within_step_pal(mount_c, 15.0f) != 0) {
            moby_transform_joint_to_world((u32)mount_c, 0, step_vec);
            FastVecSub(side_vec, g_hero.motion.near_ground_point, step_vec);
            vec_scale_to_length(side_vec, side_vec, 0.6f);
            SpawnStateVectorMoby(mount_c, side_vec, step_vec, 1.0f);
        }
        break;
    case 34:
        if (vars->unk_564 != -1) {
            path_point = (s32 *)((u8 *)g_path_l11_table[vars->unk_564] + vars->unk_568 * 0x10);
            mount_d = g_moby_l11_table[0] + (vars->unk_548 << 8);
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(*(f32 *)((u8 *)path_point + 0x10) - moby->position[0],
                                                           *(f32 *)((u8 *)path_point + 0x14) - moby->position[1]));
            moby->position[0] = *(f32 *)(mount_d + 0x10);
            moby->position[1] = *(f32 *)(mount_d + 0x14);
            moby->position[2] = *(f32 *)(mount_d + 0x18) + 1.5f;
            euler_rotation_basis(mount_d + 0xC0, moby->rot);
            path_point_b = (s32 *)((u8 *)g_path_l11_table[vars->unk_564] + vars->unk_568 * 0x10);
            if (fast_arc_tan(*(f32 *)((u8 *)path_point_b + 0x10) - moby->position[0],
                              *(f32 *)((u8 *)path_point_b + 0x14) - moby->position[1]) <= 0.6108653f) {
                if (++vars->unk_568 >= 2)
                    vars->unk_568 = 0;
            }
        }
        break;
    case 19:
        vars->unk_290 = 0;
        moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                       g_hero.motion.pos[1] - moby->position[1]));
        if (vars->unk_294 == 0) {
            vars->unk_290 = 1;
            if (moby->next_seq != 0x11)
                anim_start_blended_pal(moby, 0x11, 0, 0x8);
            moby_set_state(moby, 0x14, -1);
        } else {
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 0x8);
            moby_set_state(moby, 0x17, 2);
            if (vars->unk_284 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, 0x1A, 2);
            }
        }
        break;
    case 20:
        moby_turn_toward_position(moby, g_hero.moby, (u8 *)vars + 0x27C, 0.001f, 0.01f, 0.1f);
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 0x8);
            moby_set_state(moby, 0x1C, -1);
        }
        roll_b = math_random_int_below(3);
        if (roll_b == 1 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            if (moby->next_seq != 0xA)
                anim_start_blended_pal(moby, 0xA, 0, 0x8);
            if (math_random_int_below(3) == roll_b && moby->next_seq != 9)
                anim_start_blended_pal(moby, 9, 0, 0x8);
            moby_set_state(moby, 0x13, 3);
        }
        break;
    case 21:
        if (vars->unk_528 != 0) {
            if (saur_beast_walk_to_target_pal(moby, &g_hero.motion, moby->rot[2], 7.0f, 0.25f, vars->margin) != 0) {
                if (moby->next_seq != 0x11)
                    anim_start_blended_pal(moby, 0x11, 0, 0x8);
                moby_set_state(moby, 0x14, -1);
            }
        } else {
            moby_turn_toward_target_and_step_pal(moby, g_hero.motion.pos, vars->margin);
        }
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 8.0f) {
            if (moby->next_seq != 0x11)
                anim_start_blended_pal(moby, 0x11, 0, 0x8);
            moby_set_state(moby, 0x14, -1);
        }
        break;
    case 22:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f &&
            FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                             g_hero.motion.pos[1] - moby->position[1])) < 0.3490659f) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 5);
            moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
            moby_set_state(moby, 0x1C, 2);
        } else if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                           g_hero.motion.pos[1] - moby->position[1]));
        } else if (vec_distance_xy(moby->position, g_hero.motion.pos) > 6.0f) {
            moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 0x8);
            moby_set_state(moby, 0x17, -1);
        } else {
            moby_set_controller_speed_limits(moby, 0.00080000004f, 0.020000001f, 0.0016755164f, 0.12566373f);
            moby_turn_toward_target_and_step_pal(moby, g_hero.motion.pos, vars->margin);
        }
        break;
    case 26:
        vars->unk_174 = 1.5f;
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 2);
            moby_set_state(moby, 0x1C, -1);
            vars->unk_284 = -1;
            vars->unk_164 = 0.0012f;
        } else {
            vars->unk_164 = 0.006f;
            if (path_follow_nodes_pal(moby, g_path_l11_table[vars->unk_284]) != 0) {
                if (vars->unk_294 == 1) {
                    if (moby->next_seq != 3)
                        anim_start_blended_pal(moby, 3, 0, 0x8);
                    moby_set_state(moby, 0x17, 2);
                } else {
                    vars->unk_290 = 1;
                    if (math_random_int_below(3) == 1) {
                        if (moby->next_seq != 2)
                            anim_start_blended_pal(moby, 2, 0, 0x8);
                        moby_set_state(moby, 0x13, 3);
                    } else {
                        if (moby->next_seq != 3)
                            anim_start_blended_pal(moby, 3, 0, 0x8);
                        moby_set_state(moby, 0x15, 3);
                    }
                }
                vars->unk_284 = -1;
            }
        }
        break;
    case 27:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0x13)
                anim_start_blended_pal(moby, 0x13, 0, 5);
            moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0016755164f, 0.12566373f);
            moby_set_state(moby, 0x1C, 2);
        }
        moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                       g_hero.motion.pos[1] - moby->position[1]));
        if (moby->seq == 0x12) {
            anim_frame = moby_get_anim_value(moby);
            moby_transform_joint_to_world((u32)vars->unk_278, 0, step_vec);
            side_vec[0] = FastCos(moby->rot[2]) * 0.1f;
            side_vec[1] = FastSin(moby->rot[2]) * 0.1f;
            side_vec[2] = 0.0f;
            FastVecAdd(step_vec, step_vec, side_vec);
            step_vec[2] = step_vec[2] - 0.05f;
            spark_size = math_random_float_range(0.2f, 0.9f) * (anim_frame / g_tribe_fighter_spark_frame_scale);
            spark_sign = math_random_int_below(2);
            if (spark_sign == 0) spark_sign = spark_sign - 1;
            part_spawn_ground_effect(step_vec, 2, g_tribe_fighter_spark_color_a, 0, spark_sign, g_identity_l11_matrix, spark_size * 0.3f, spark_size, 0.0f, 0);
            part_spawn_ground_effect(step_vec, 2, g_tribe_fighter_spark_color_b, 1, -spark_sign, g_identity_l11_matrix, spark_size * 0.04f, spark_size * 0.4f, 0.0f, 0);
            vars->unk_574 = vars->unk_574 + 1.0f;
        }
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 5);
            moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0051661753f, 0.33510327f);
            moby_set_state(moby, 0x1D, 2);
        }
        break;
    case 28:
        moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                       g_hero.motion.pos[1] - moby->position[1]));
        vars->unk_290 = 0;
        if (math_is_value_within_step_pal(moby, 1.0f) != 0 || math_is_value_within_step_pal(moby, 7.0f) != 0 || math_is_value_within_step_pal(moby, 14.0f) != 0) {
            if (FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                  g_hero.motion.pos[1] - moby->position[1])) < 0.78539824f) {
                moby_transform_joint_to_world((u32)vars->unk_278, 0, step_vec);
                side_vec[0] = FastCos(moby->rot[2]) * 0.1f;
                side_vec[1] = FastSin(moby->rot[2]) * 0.1f;
                side_vec[2] = 0.0f;
                FastVecAdd(step_vec, step_vec, side_vec);
                step_vec[2] = step_vec[2] - 0.05f;
                *(VecQuad *)((u8 *)vars + 0x580) = *(VecQuad *)step_vec;
                FastVecSub(vars->unk_5A0, g_hero.motion.near_ground_point, step_vec);
                vars->unk_578 = 0;
                moby_set_flag_bit(moby, 0);
                *(VecQuad *)spawn_pos = *(VecQuad *)((u8 *)vars + 0x580);
                *(VecQuad *)spawn_dir = *(VecQuad *)vars->unk_5A0;
                SpawnStateVectorMoby(moby, spawn_pos, spawn_dir, vars->unk_28C);
                FastVecSub(spawn_pos, g_hero.motion.near_ground_point, step_vec);
                vec_scale_to_length(spawn_pos, spawn_pos, 1.0000001f);
            } else {
                moby_transform_joint_to_world((u32)vars->unk_278, 0, step_vec);
                side_vec[0] = FastCos(moby->rot[2]) * 0.1f;
                side_vec[1] = FastSin(moby->rot[2]) * 0.1f;
                side_vec[2] = 0.0f;
                FastVecAdd(step_vec, step_vec, side_vec);
                step_vec[2] = step_vec[2] - 0.05f;
                *(VecQuad *)((u8 *)vars + 0x580) = *(VecQuad *)step_vec;
                side_vec[0] = FastCos(moby->rot[2]) * 25.0f;
                side_vec[1] = FastSin(moby->rot[2]) * 25.0f;
                side_vec[2] = 0.0f;
                FastVecAdd(side_vec, side_vec, moby->position);
                FastVecSub(vars->unk_5A0, side_vec, step_vec);
                vars->unk_578 = 0;
                moby_set_flag_bit(moby, 0);
                *(VecQuad *)spawn_pos = *(VecQuad *)((u8 *)vars + 0x580);
                *(VecQuad *)spawn_dir = *(VecQuad *)vars->unk_5A0;
                SpawnStateVectorMoby(moby, spawn_pos, spawn_dir, vars->unk_28C);
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0x14)
                anim_start_blended_pal(moby, 0x14, 0, 0x11);
            if (vars->unk_5B4 != 0 && moby->next_seq != 0xA)
                anim_start_blended_pal(moby, 0xA, 0, 0x11);
            moby_set_state(moby, 0x1E, -1);
            if (moby->behavior != 2) {
                moby_set_state(moby, 0x14, -1);
                if (moby->next_seq != 0x11)
                    anim_start_blended_pal(moby, 0x11, 0, 0x8);
            }
            vars->unk_574 = 0.0f;
        }
        break;
    case 29:
        moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                       g_hero.motion.pos[1] - moby->position[1]));
        vars->unk_290 = 0;
        if (moby->seq == 5 && moby_get_anim_value(moby) < 14.0f) {
            anim_frame_b = moby_get_anim_value(moby);
            moby_transform_joint_to_world((u32)vars->unk_278, 0, step_vec);
            side_vec[0] = FastCos(moby->rot[2]) * 0.1f;
            side_vec[1] = FastSin(moby->rot[2]) * 0.1f;
            side_vec[2] = 0.0f;
            FastVecAdd(step_vec, step_vec, side_vec);
            step_vec[2] = step_vec[2] - 0.05f;
            spark_size_b = math_random_float_range(0.2f, 0.9f) * (anim_frame_b / g_tribe_fighter_spark_frame_scale);
            spark_sign_b = math_random_int_below(2);
            if (spark_sign_b == 0) spark_sign_b = spark_sign_b - 1;
            part_spawn_ground_effect(step_vec, 2, g_tribe_fighter_spark_color_a, 0, spark_sign_b, g_identity_l11_matrix, spark_size_b * 0.3f, spark_size_b, 0.0f, 0);
            part_spawn_ground_effect(step_vec, 2, g_tribe_fighter_spark_color_b, 1, -spark_sign_b, g_identity_l11_matrix, spark_size_b * 0.04f, spark_size_b * 0.4f, 0.0f, 0);
            vars->unk_574 = vars->unk_574 + 1.0f;
        }
        if (math_is_value_within_step_pal(moby, 12.0f) != 0) {
            if (FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                  g_hero.motion.pos[1] - moby->position[1])) < 0.78539824f) {
                moby_transform_joint_to_world((u32)vars->unk_278, 0, step_vec);
                side_vec[0] = FastCos(moby->rot[2]) * 0.1f;
                side_vec[1] = FastSin(moby->rot[2]) * 0.1f;
                side_vec[2] = 0.0f;
                FastVecAdd(step_vec, step_vec, side_vec);
                step_vec[2] = step_vec[2] - 0.05f;
                *(VecQuad *)((u8 *)vars + 0x580) = *(VecQuad *)step_vec;
                FastVecSub(vars->unk_5A0, g_hero.motion.near_ground_point, step_vec);
                vars->unk_578 = 0;
                moby_set_flag_bit(moby, 0);
                *(VecQuad *)spawn_pos = *(VecQuad *)((u8 *)vars + 0x580);
                *(VecQuad *)spawn_dir = *(VecQuad *)vars->unk_5A0;
                SpawnStateVectorMoby(moby, spawn_pos, spawn_dir, vars->unk_28C);
            } else {
                moby_transform_joint_to_world((u32)vars->unk_278, 0, step_vec);
                side_vec[0] = FastCos(moby->rot[2]) * 0.1f;
                side_vec[1] = FastSin(moby->rot[2]) * 0.1f;
                side_vec[2] = 0.0f;
                FastVecAdd(step_vec, step_vec, side_vec);
                step_vec[2] = step_vec[2] - 0.05f;
                *(VecQuad *)((u8 *)vars + 0x580) = *(VecQuad *)step_vec;
                side_vec[0] = FastCos(moby->rot[2]) * 25.0f;
                side_vec[1] = FastSin(moby->rot[2]) * 25.0f;
                side_vec[2] = 0.0f;
                FastVecAdd(side_vec, side_vec, moby->position);
                FastVecSub(vars->unk_5A0, side_vec, step_vec);
                vars->unk_578 = 0;
                moby_set_flag_bit(moby, 0);
                *(VecQuad *)spawn_pos = *(VecQuad *)((u8 *)vars + 0x580);
                *(VecQuad *)spawn_dir = *(VecQuad *)vars->unk_5A0;
                SpawnStateVectorMoby(moby, spawn_pos, spawn_dir, vars->unk_28C);
            }
        }
        anim_frame_c = moby_get_anim_value(moby);
        if (moby->seq == 5 && anim_frame_c >= 10.0f && anim_frame_c <= 15.0f) {
            moby_transform_joint_to_world((u32)vars->unk_278, 0, step_vec);
            coll_sweep_from_object(moby, step_vec, 1, 0.4f, vars->unk_28C, 1.0f, 0, 1, 0);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0x11)
                anim_start_blended_pal(moby, 0x11, 0, 0x11);
            math_random_int_below(3);
            moby_set_state(moby, 0x1E, -1);
            if (moby->behavior != 2) {
                moby_set_state(moby, 0x14, -1);
                if (moby->next_seq != 0x11)
                    anim_start_blended_pal(moby, 0x11, 0, 0x8);
            }
            vars->unk_574 = 0.0f;
        }
        break;
    case 30:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->unk_5B0 = 0;
            if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, 0x17, -1);
            } else {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, 0x17, -1);
            }
            *(VecQuad *)step_vec = *(VecQuad *)&g_arena_camera_table[0][(vars->unk_57C << 7) + 0x30];
            moby_l01_turn_toward_target_pal(moby, step_vec);
            if (vec_distance_xy(moby->position, step_vec) < 1.5f) {
                if (vars->unk_5B4 != 0) {
                    if (moby->next_seq != 0x12)
                        anim_start_blended_pal(moby, 0x12, 0, 0x11);
                } else if (moby->next_seq != 0x12) {
                    anim_start_blended_pal(moby, 0x12, 0, 5);
                }
                moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0051661753f, 0.33510327f);
                moby_set_state(moby, 0x1B, 2);
            }
            if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
                if (moby->next_seq != 5)
                    anim_start_blended_pal(moby, 5, 0, 5);
                moby_set_controller_speed_limits(moby, 0.0056000003f, 0.14000002f, 0.0051661753f, 0.33510327f);
                moby_set_state(moby, 0x1D, 2);
            }
        }
        break;
    }
    saur_beast_prepare_two_stage_anim_pal(moby);
    if (math_fabs(moby->position[2] - start_z) < 0.005f)
        moby->position[2] = start_z;
}
