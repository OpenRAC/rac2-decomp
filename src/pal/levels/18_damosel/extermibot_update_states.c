#include "names.h"
/* func_PAL_L18_00435E70, the PAL copy of func_L18_00430E58: the same C, where frame counts
 * are rescaled to 50 Hz, the per-frame rates rise (x6/5, x36/25) and nine callees take PAL names. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ExtermibotPalVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 pad_3C[0xF8];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ u8 pad_13C[0x44];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0x8];
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ u8 pad_198[0x58];
    /* 0x1F0 */ f32 target_1F0[4];
    /* 0x200 */ u8 pad_200[0x550];
    /* 0x750 */ f32 target_750[4];
    /* 0x760 */ f32 unk_760[4];
    /* 0x770 */ u8 pad_770[0x2C];
    /* 0x79C */ s32 unk_79C;
    /* 0x7A0 */ u8 pad_7A0[0x8];
    /* 0x7A8 */ s32 timer_7A8;
    /* 0x7AC */ s32 timer_7AC;
    /* 0x7B0 */ u8 pad_7B0[0x8];
    /* 0x7B8 */ void *nearest;
    /* 0x7BC */ void *unk_7BC;
    /* 0x7C0 */ void *target_7C0;
    /* 0x7C4 */ void *unk_7C4;
    /* 0x7C8 */ void *unk_7C8;
    /* 0x7CC */ u8 pad_7CC[0x4];
    /* 0x7D0 */ s32 unk_7D0;
    /* 0x7D4 */ u8 pad_7D4[0x18];
    /* 0x7EC */ void *unk_7EC;
    /* 0x7F0 */ u8 pad_7F0[0x4];
    /* 0x7F4 */ s16 unk_7F4;
    /* 0x7F6 */ s16 unk_7F6;
    /* 0x7F8 */ u8 pad_7F8[0x2];
    /* 0x7FA */ s16 unk_7FA;
    /* 0x7FC */ s16 unk_7FC;
    /* 0x7FE */ u8 pad_7FE[0x6];
    /* 0x804 */ s16 unk_804;
    /* 0x806 */ s16 unk_806;
    /* 0x808 */ u8 pad_808[0x2];
    /* 0x80A */ s16 timer_80A;
    /* 0x80C */ s16 unk_80C;
    /* 0x80E */ s16 unk_80E;
} ExtermibotPalVars;

extern u8 *g_waypoint_table MACRO_ADDR;

extern int fast_dec_word_timer(void *);
extern int FastDecTimer(void *);
extern void FastVecAdd(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void SetDeathBits_pal(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern int coll_test_hit_at_bone(void *, float, float, int, int, float, int, int, int);
extern float ApproachValue(void *, float, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern int moby_aim_move_record_at_target(void *, void *, float, float);
extern int hero_adjust_jump_speed_to_target_pal(void *, float, float, float);
extern void extermibot_set_aim_toward_point(void *, void *, int);
extern int extermibot_is_position_short(void *, void *);
extern float extermibot_get_position_length_offset(void *, void *);
extern float extermibot_get_turn_angle_to_point(void *, void *);
extern int extermibot_is_path_to_point_clear(void *, void *);
extern int extermibot_is_cooldown_finished_pal(void *);
extern int extermibot_is_facing_point(void *, void *);
extern int extermibot_find_nearest_protopet(void *);
extern void extermibot_set_slow_limits_pal(void *);
extern void extermibot_set_fast_limits_pal(void *);
extern void extermibot_destroy_piece_and_parts_pal(void *);
extern void extermibot_set_anim_on_parts(void *, int, int, int);
extern void extermibot_fire_shot_at_target_pal(void *);
extern void extermibot_start_attack_timer(void *);
extern void extermibot_clear_attack_counters(void *);

/* Runs the Extermibot's main behaviour: it idles, picks a target, walks toward it, attacks and finally blows up. Each state starts an animation and moves on when the animation ends. (PAL: 50 Hz timings) */
void extermibot_update_states_pal(Moby *self)
{
    float point[4] __attribute__((aligned(16)));
    ExtermibotPalVars *vars = self->pvars;

    switch (self->state) {
    case 0:
    case 1:
        break;
    case 2:
        if (flag_set_first_pending(self) != 0)
            extermibot_set_anim_on_parts(self, 1, 0, 8);
        break;
    case 3:
        if (flag_set_first_pending(self) != 0) {
            self->unk_BC = 0;
            vars->unk_80C = math_random_int_below(30);
        } else {
            if (self->unk_BC == 0 && self->state_time > ((s32)(vars->unk_80C) * 5 + 2) / 6) {
                vars->unk_188 = 0;
                extermibot_set_anim_on_parts(self, 2, 0, 2);
                self->unk_BC = 1;
                vec_scale_to_length(point, self->rot_rows, 2.0f);
                FastVecAdd(point, point, self->position);
                point[2] -= 6.0f;
                moby_aim_move_record_at_target(self, point, 0.040000003f, 0.008f);
            }
            if (self->unk_BC == 1) {
                ApproachValue(self->rot, 0.0f, 0.062831864f);
                ApproachValue(&self->rot[1], 0.0f, 0.062831864f);
                vars->unk_138 |= 2;
                if (vars->unk_7EC != 0)
                    *(int *)(((u8 *)vars->unk_7EC) + 0x98) = 0;
                if (hero_adjust_jump_speed_to_target_pal(self, 11.0f, 18.0f, 27.0f) != 0) {
                    extermibot_set_fast_limits_pal(self);
                    extermibot_set_anim_on_parts(self, 9, 0, 8);
                    vars->unk_134 = 0.2f;
                    if (vars->unk_7D0 != -1) {
                        self->unk_BC = 2;
                        qcopy(vars->target_750, (u8 *)((vars->unk_7D0 << 7) + (s32)g_waypoint_table) + 0x30);
                    } else {
                        moby_set_state(self, 4, 1);
                    }
                }
                vars->unk_138 &= ~2;
                if (vars->unk_7EC != 0)
                    *(int *)(((u8 *)vars->unk_7EC) + 0x98) = *(int *)(*(u8 **)(((u8 *)vars->unk_7EC) + 0x24) + 0x10);
            } else if (self->unk_BC == 2) {
                if (vec_distance_xy(self->position, g_waypoint_table + (vars->unk_7D0 << 7) + 0x30) < 0.5f)
                    moby_set_state(self, 4, 1);
            }
        }
        break;
    case 4:
        if (flag_set_first_pending(self) != 0) {
            extermibot_set_anim_on_parts(self, math_random_int_below(2) + 3, 0, 8);
            if (self->prev_state != 4)
                vars->timer_7AC = ((s32)(math_random_int_range(0, 30)) * 5 + 2) / 6;
        } else if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, 4, -1);
        } else if (vars->unk_7FA == 0 && vars->unk_79C == 1 && fast_dec_word_timer((u8 *)vars + 0x7AC) != 0) {
            moby_set_state(self, 6, -1);
            moby_set_state(self, 5, -1);
        }
        break;
    case 5:
        if (flag_set_first_pending(self) != 0)
            extermibot_set_anim_on_parts(self, 5, 0, 8);
        else if (self->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(self, self->prev_state, -1);
        break;
    case 6:
        if (flag_set_first_pending(self) != 0) {
            extermibot_set_anim_on_parts(self, math_random_int_below(2) + 6, 0, 8);
            vars->timer_7A8 = ((s32)(math_random_int_range(480, 600)) * 5 + 2) / 6;
        } else if (vars->unk_79C == 1) {
            if (vars->unk_7F4 == -1 || vars->unk_7F6 < vars->unk_7F4)
                moby_set_state(self, 8, -1);
            else if (extermibot_find_nearest_protopet(self) != 0)
                moby_set_state(self, 7, 1);
        } else if (vars->timer_7A8 <= 0) {
            moby_set_state(self, 4, -1);
        }
        fast_dec_word_timer(&vars->timer_7A8);
        break;
    case 9: {
        float anim_frame;
        if (flag_set_first_pending(self) != 0) {
            vars->unk_134 = 2.0f;
            switch (self->seq) {
            case 8:
                extermibot_set_slow_limits_pal(self);
                self->unk_BC = 1;
                break;
            case 9:
                extermibot_set_fast_limits_pal(self);
                self->unk_BC = 2;
                break;
            default:
                extermibot_set_slow_limits_pal(self);
                self->unk_BC = 1;
                extermibot_set_anim_on_parts(self, 8, 0, 8);
                break;
            }
        }
        if (vars->unk_7BC != 0) {
            Moby *target = vars->unk_7BC;
            if (target->state != MOBY_FREE && (((u8 *)vars->unk_7BC))[0x20] != 0xFD && ((target->flags ^ 1) & 1))
                qcopy(vars->target_750, target->position);
            else
                moby_set_state(self, self->prev_state, -1);
        } else {
            qcopy(vars->target_750, vars->target_1F0);
        }
        extermibot_set_aim_toward_point(self, vars->target_750, 0);
        anim_frame = moby_get_anim_value(self);
        if (self->unk_BC == 2) {
            if (extermibot_get_position_length_offset(self, vars->target_750) < 4.0f && (self->anim_flags & MOBY_ANIM_ENDED)) {
                extermibot_set_slow_limits_pal(self);
                self->unk_BC = 1;
                extermibot_set_anim_on_parts(self, 8, 0, 8);
            }
        } else if (self->unk_BC == 1) {
            if (extermibot_get_position_length_offset(self, vars->target_750) > 7.0f && anim_frame > 4.0f && anim_frame < 9.0f) {
                extermibot_set_fast_limits_pal(self);
                self->unk_BC = 2;
                extermibot_set_anim_on_parts(self, 9, 6, 8);
            }
            if (((anim_frame > 4.0f && anim_frame < 9.0f) || (anim_frame > 21.0f && anim_frame < 26.0f))
                && extermibot_get_position_length_offset(self, vars->target_750) < 0.0f && extermibot_get_turn_angle_to_point(self, vars->target_750) < 0.0f
                && extermibot_is_path_to_point_clear(self, vars->target_750) != 0) {
                extermibot_set_anim_on_parts(self, math_random_int_below(2) + 6, 0, 8);
                moby_set_state(self, self->prev_state, -1);
            }
        } else {
            if ((self->anim_flags & MOBY_ANIM_ENDED) && self->state_time >= 101) {
                extermibot_set_slow_limits_pal(self);
                self->unk_BC = 1;
                extermibot_set_anim_on_parts(self, 8, 0, 8);
            }
            if (extermibot_get_position_length_offset(self, vars->target_750) < 0.0f && extermibot_get_turn_angle_to_point(self, vars->target_750) < 0.0f
                && extermibot_is_path_to_point_clear(self, vars->target_750) != 0) {
                extermibot_set_anim_on_parts(self, math_random_int_below(2) + 6, 0, 8);
                moby_set_state(self, self->prev_state, -1);
            }
        }
        if ((self->unk_BC == 1 || self->unk_BC == 2)
            && (vars->unk_180 >= 2 || (vars->unk_194 & 0xF))) {
            self->unk_BC = 0;
            extermibot_set_anim_on_parts(self, math_random_int_below(2) + 6, 0, 8);
            self->state_time = 0;
        }
        if (self->prev_state == 7 && vars->unk_79C == 1
            && (vars->unk_7F4 == -1 || vars->unk_7F6 < vars->unk_7F4)) {
            vars->unk_7BC = 0;
            moby_set_state(self, 8, -1);
        }
        break;
    }
    case 7:
        if (flag_set_first_pending(self) != 0 && extermibot_find_nearest_protopet(self) == 0) {
            moby_set_state(self, 6, -1);
        } else if (extermibot_get_position_length_offset(self, ((u8 *)vars->nearest) + 0x10) >= 0.0f
                   || extermibot_get_turn_angle_to_point(self, ((u8 *)vars->nearest) + 0x10) >= 0.0f
                   || extermibot_is_path_to_point_clear(self, ((u8 *)vars->nearest) + 0x10) == 0) {
            vars->unk_7BC = vars->nearest;
            moby_set_state(self, 9, -1);
        } else if (vars->unk_79C == 1
                   && (vars->unk_7F4 == -1 || vars->unk_7F6 < vars->unk_7F4)) {
            vars->unk_7BC = 0;
            moby_set_state(self, 6, -1);
        } else if (extermibot_is_position_short(self, ((u8 *)vars->nearest) + 0x10) != 0) {
            vars->unk_7BC = vars->nearest;
            moby_set_state(self, 0xB, -1);
        } else if (extermibot_is_cooldown_finished_pal(self) != 0) {
            vars->unk_7BC = vars->nearest;
            moby_set_state(self, 0xA, -1);
        }
        break;
    case 8: {
        u8 *p;
        if (flag_set_first_pending(self) != 0)
            extermibot_set_anim_on_parts(self, math_random_int_below(2) + 6, 0, 8);
        if (vars->unk_79C != 1) {
            moby_set_state(self, 6, -1);
            break;
        }
        p = vars->target_1F0;
        if (extermibot_is_position_short(self, p) != 0) {
            vars->unk_7BC = 0;
            moby_set_state(self, 0xB, -1);
        } else if (extermibot_get_position_length_offset(self, p) >= 0.0f || extermibot_get_turn_angle_to_point(self, p) >= 0.0f
                   || extermibot_is_path_to_point_clear(self, p) == 0) {
            vars->unk_7BC = 0;
            moby_set_state(self, 9, -1);
        } else if (extermibot_is_cooldown_finished_pal(self) != 0) {
            vars->unk_7BC = 0;
            moby_set_state(self, 0xA, -1);
        }
        break;
    }
    case 10:
        if (flag_set_first_pending(self) != 0) {
            extermibot_set_anim_on_parts(self, 0xA, 0, 8);
            self->unk_BC = 0;
            self->anim_speed = 2.0f;
            if (vars->unk_7FC != 0)
                vars->unk_806 = 0;
            break;
        }
        if (vars->unk_7BC != 0)
            qcopy(point, ((u8 *)vars->unk_7BC) + 0x10);
        else
            qcopy(point, vars->target_1F0);
        extermibot_set_aim_toward_point(self, point, 0);
        if (self->unk_BC == 0) {
            if (extermibot_is_position_short(self, point) != 0) {
                u8 s = self->prev_state;
                moby_set_state(self, 0xB, -1);
                self->prev_state = s;
                break;
            }
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                if (extermibot_is_facing_point(self, point) != 0) {
                    self->unk_BC = 2;
                    if (vars->unk_7FC != 0) {
                        extermibot_set_anim_on_parts(self, 0xC, 0, 8);
                        self->anim_speed = 1.0f;
                    } else {
                        extermibot_set_anim_on_parts(self, 0xD, 0, 8);
                        self->anim_speed = 1.0f;
                    }
                } else {
                    self->unk_BC = 1;
                    extermibot_set_anim_on_parts(self, 0xB, 0, 8);
                    self->anim_speed = 1.0f;
                }
            }
        }
        if (self->unk_BC == 1) {
            if (extermibot_is_position_short(self, point) != 0) {
                u8 s = self->prev_state;
                moby_set_state(self, 0xB, -1);
                self->prev_state = s;
                break;
            }
            if (extermibot_is_facing_point(self, point) != 0) {
                self->unk_BC = 2;
                if (vars->unk_7FC != 0)
                    extermibot_set_anim_on_parts(self, 0xC, 0, 8);
                else
                    extermibot_set_anim_on_parts(self, 0xD, 0, 8);
                self->anim_speed = 1.0f;
            }
        } else if (self->unk_BC == 2) {
            float anim_frame = moby_get_anim_value(self);
            if (vars->unk_7FC != 0) {
                if (anim_frame < 2.0f && vars->unk_806 == 0) {
                    qcopy(vars->unk_760, point);
                    extermibot_fire_shot_at_target_pal(self);
                    vars->unk_806 = 1;
                }
            } else if (anim_frame < 5.0f && vars->unk_806 == 0) {
                extermibot_start_attack_timer(self);
            }
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                if (vars->unk_7BC == 0) {
                    if (extermibot_is_position_short(self, point) != 0) {
                        u8 s = self->prev_state;
                        moby_set_state(self, 0xB, -1);
                        self->prev_state = s;
                        break;
                    }
                    if (extermibot_is_cooldown_finished_pal(self) != 0 && extermibot_get_position_length_offset(self, point) < 0.0f
                        && extermibot_is_facing_point(self, point) != 0) {
                        self->unk_BC = 2;
                        if (vars->unk_7FC != 0) {
                            extermibot_set_anim_on_parts(self, 0xC, 0, 8);
                            self->anim_speed = 1.0f;
                        } else {
                            extermibot_set_anim_on_parts(self, 0xD, 0, 8);
                            self->anim_speed = 1.0f;
                        }
                    }
                }
                self->unk_BC = 3;
                extermibot_set_anim_on_parts(self, 0xE, 0, 8);
                self->anim_speed = 1.0f;
            }
        } else if (self->unk_BC == 3) {
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                extermibot_set_anim_on_parts(self, 8, 0, 8);
                moby_set_state(self, self->prev_state, -1);
                self->anim_speed = 1.0f;
            }
        }
        break;
    case 11: {
        float anim_frame;
        if (flag_set_first_pending(self) != 0) {
            extermibot_set_anim_on_parts(self, 0xF, 0, 8);
            break;
        }
        if (vars->unk_7BC != 0)
            extermibot_set_aim_toward_point(self, ((u8 *)vars->unk_7BC) + 0x10, 1);
        else
            extermibot_set_aim_toward_point(self, vars->target_1F0, 1);
        anim_frame = moby_get_anim_value(self);
        if (anim_frame > 11.0f && anim_frame < 17.0f)
            coll_test_hit_at_bone(self, 0.8f, (float)((u8 *)vars)[0x36], 2, 0x10001, 4.0f, 0, 1, 0);
        if (self->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(self, self->prev_state, -1);
        break;
    }
    case 12: {
        float anim_frame;
        if (flag_set_first_pending(self) != 0) {
            extermibot_set_anim_on_parts(self, 0xF, 2, 8);
            break;
        }
        if (vars->unk_7BC != 0)
            extermibot_set_aim_toward_point(self, ((u8 *)vars->unk_7BC) + 0x10, 1);
        else
            extermibot_set_aim_toward_point(self, vars->target_1F0, 1);
        anim_frame = moby_get_anim_value(self);
        if (anim_frame > 11.0f && anim_frame < 17.0f)
            coll_test_hit_at_bone(self, 0.8f, (float)((u8 *)vars)[0x36], 2, 0x10001, 4.0f, 0, 1, 0);
        if (self->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(self, self->prev_state, -1);
        break;
    }
    case 13: {
        int flags;
        float anim_frame;
        if (flag_set_first_pending(self) != 0) {
            extermibot_clear_attack_counters(self);
            vars->unk_804 = 0;
            vars->unk_80E = 1;
        }
        flags = moby_dispatch_action_by_kind(self, (u8 *)vars + 0x50);
        anim_frame = moby_get_anim_value(self);
        if (self->state_time >= 151 || (flags & 1)) {
            SetDeathBits_pal(self, 0, 3);
            extermibot_destroy_piece_and_parts_pal(self);
        } else if ((self->seq == 0x10 && anim_frame > 27.0f) || (self->seq == 0x11 && anim_frame > 47.0f) || (flags & 2)) {
            if (vars->target_7C0 != 0) {
                if (extermibot_is_position_short(self, vars->target_1F0) != 0) {
                    self->anim_speed = 0.0f;
                    vars->unk_7BC = 0;
                    moby_set_state(self, 8, 1);
                    moby_set_state(self, 0xB, -1);
                } else {
                    extermibot_set_anim_on_parts(self, math_random_int_below(2) + 6, 0, 8);
                    moby_set_state(self, 8, 1);
                }
                break;
            }
            moby_set_state(self, 0xE, 1);
        }
        if (vars->unk_80E != 0 && vars->unk_38 != 0
            && *(s16 *)(((u8 *)vars->unk_38) + 0xAA) == 0x47 && vars->target_7C0 != 0
            && self->seq == 0x10 && anim_frame > 13.0f) {
            self->anim_speed = 0.0f;
            vars->unk_7BC = 0;
            moby_set_state(self, 8, 1);
            moby_set_state(self, 0xC, -1);
        }
        break;
    }
    case 14:
        if (flag_set_first_pending(self) != 0) {
            if (vars->timer_80A == 0)
                vars->timer_80A = 500;
            if (vars->target_7C0 != 0) {
                moby_transform_joint_to_world(self, 0, point);
                SpawnExplosion_pal(point, 1, 10, 30, 0, 10, 45, 1, 0.5f, 20.0f, 0, 0, 0, 0);
                DeleteMoby(vars->target_7C0);
                vars->target_7C0 = 0;
            }
            if (vars->unk_7C4 != 0) {
                DeleteMoby(vars->unk_7C4);
                vars->unk_7C4 = 0;
            }
            if (vars->unk_7C8 != 0) {
                DeleteMoby(vars->unk_7C8);
                vars->unk_7C8 = 0;
            }
            if (self->next_seq != 8)
                anim_start_blended_pal(self, 8, 0, 8);
        } else {
            qcopy(vars->target_750, vars->target_1F0);
            if (extermibot_is_position_short(self, vars->target_1F0) != 0) {
                moby_set_state(self, 0xB, -1);
            } else if (FastDecTimer((u8 *)vars + 0x80A) != 0) {
                SetDeathBits_pal(self, 0, 3);
                extermibot_destroy_piece_and_parts_pal(self);
            }
        }
        break;
    }
}
