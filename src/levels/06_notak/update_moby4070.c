/* -G16 -Wa,-G16 lets the two 9-byte state-transition tables (nw + old * 3) take retail's $gp form.
 * Both func_0029F338(self); return; tails are written out: jump2 cross-jumps them after sched2, and
 * until then the second a0 set in case 14's block gives a0 = self its extra dependent. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateMoby4070Vars {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x75];
    /* 0xC0 */ f32 unk_C0[4];
    /* 0xD0 */ u8 pad_D0[0x20];
    /* 0xF0 */ f32 unk_F0[4];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 cuboid_index;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ u8 pad_10C[0xC];
    /* 0x118 */ void *unk_118;
    /* 0x11C */ void *unk_11C;
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ s32 timer;
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ f32 target_heading;
    /* 0x130 */ u8 pad_130[0x8];
    /* 0x138 */ void *unk_138;
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ f32 node[4];
} UpdateMoby4070Vars;

#define NULL ((void *)0)
typedef int Quad __attribute__((mode(TI)));
typedef union { Quad quad; float f[4]; } Vector;
typedef struct { Vector pos, v30, v40, v50; void *obj; int kind; } Hit;
extern char g_hero_position[];
extern int g_game_l06_frame_counter[] __attribute__((sda));
extern int g_ripple_l06_disturb_y[] __attribute__((sda));
extern u8 g_trace_start_pos[];
extern char g_str_actor_debug_a[], g_str_actor_debug_b[];
extern u8 *g_moby_l06_table __attribute__((sda));
extern int g_ripple_l06_disturb_x __attribute__((sda));
extern u8 g_next_state_table[9] __attribute__((sda));
extern u8 g_next_anim_table[9] __attribute__((sda));
extern void STUB_printf(const char *, ...);
extern int coll_test_point(void *, int, void *, float);
extern int GetCollHitMaterial(void);
extern int fast_dec_word_timer(void *);
extern float math_fabs(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern int FloatToInt(float);
extern void DeleteMoby(void *);
extern void anim_start_blended(void *, int, int, int);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern float MobySpringTurn(void *, float, void *, float, float, float);
extern int moby_move_over_ground(void *, void *, void *, float, float, float, float, int);
extern int point_in_path_xy(void *, void *, int);
extern float coll_get_ground_height_at_position(void *, void *);
extern void gfx_update_color_fade(void *, void *);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern int IsPointInCuboid(void *, int);
extern void *part_spawn_ripple(void *, void *, int, float, float);
extern int PlayMobySound(int, int, void *);
extern void RippleDisturb(int, int, int, float, float, float, float);
extern s32 hero_l00_set_move_state(int, int);
extern void moby_update_empty_alt(void *, void *, void *);
extern float math_turn_angle_toward_target(void *, float, float, float, float, float);
extern int math_blend_scaled_count(void *, void *, int, int, float, float);
extern int func_001163B0(void);
extern int mine_fall(void *, void *);
extern int moby_find_nearest_target(void *, void *, float);
extern void part_update_attached_scale(void *, int, void *, float);
extern int actor_classify_headroom(void *, void *);
extern void actor_start_size_anim(void *, void *);
extern int spawn_record_resolve_links(void *, void *);
extern void actor_choose_free_heading(void *, void *);
extern void actor_apply_fall_move(void *, void *, float, float, float);
extern int actor_adjust_speed_facing(void *, void *, float, float, float, float, float, float, float);
extern void actor_try_pickup_transition(void *, void *, int, int, float, float, float, float, float, int, int, int, void *);
extern int actor_probe_hits_target(void *, void *, float);
extern int group_is_member_in_state_range(void *, int, int);


/* Updates a Notak walking creature: it wanders, chases the player when it spots them, grabs and carries them, and removes itself if it leaves the map. */
void UpdateMoby4070(Moby *self) {
    Hit hit;
    Vector vec_head, vec_delta, vec_tmp1, vec_tmp2, vec_prev_pos, vec_target;
    UpdateMoby4070Vars *vars;
    u8 *path_data;
    float *unused_ptr;
    u8 *self_pos_a, *self_pos_b, *self_pos_c, *vel_a, *vel_b, *vel_c, *vel_d, *vel_e;
    int ray_hit, timer_expired, close_enough, table_idx;
    u8 next_anim, next_state;
    u8 old_mode;
    int cur_index;
    int new_mode;
    float float_a, float_b, float_c;

    if (self != NULL && (vars = self->pvars) != NULL) {
        part_update_attached_scale(self, 0, vars->node, 2.20000005f);
        if (self->state == 0) {
            if (spawn_record_resolve_links(self, vars) != 0) {
                STUB_printf(g_str_actor_debug_a, self->uid);
                DeleteMoby(self);
                return;
            }
            goto check;
        }
        moby_find_nearest_target(self, &hit, 30.0f);
        moby_update_empty_alt(self, vars, (u8 *)vars + 0x20);
        gfx_update_color_fade(self, (u8 *)vars + 0x50);
        timer_expired = fast_dec_word_timer((u8 *)vars + 0x124) != 0;
        if (vars->unk_100 != 0 && self->state >= 7) {
            path_data = vars->unk_138;
            ray_hit = point_in_path_xy(&hit, path_data + 0x10, *(int *)path_data) != 0;
        } else {
            path_data = vars->unk_138;
            ray_hit = point_in_path_xy(g_hero_position, path_data + 0x10, *(int *)path_data) != 0;
            if (vec_distance_xy(self->position, g_hero_position) < 30.0f) {
                hit.obj = *(void **)(g_hero_position + 0x2210);
                qcopy(&hit.pos, g_hero_position);
                qcopy(&hit.v30, g_hero_position + 0x10);
                qcopy(&hit.v40, g_hero_position + 0x50);
                qcopy(&hit.v50, g_hero_position + 0x60);
                hit.kind = 0;
            } else {
                hit.obj = NULL;
                qzero(&hit.pos);
                qzero(&hit.v30);
                qzero(&hit.v50);
                qzero(&hit.v40);
                hit.kind = 2;
            }
        }
        if (vars->unk_100 != 0) {
            path_data = vars->unk_118;
            point_in_path_xy(self->position, path_data + 0x10, *(int *)path_data);
        }
        old_mode = self->unk_BC;
        next_state = 0xFF;
        new_mode = actor_classify_headroom(self, vars);
        next_anim = 0xFF;
        self->unk_BC = new_mode;
        if (old_mode != (u8)new_mode) {
            table_idx = (u8)new_mode + old_mode * 3;
            next_state = g_next_state_table[table_idx];
            next_anim = g_next_anim_table[table_idx];
        }
        moby_transform_joint_to_world(self, 0, vec_head.f);
        if (coll_test_point(vec_head.f, 1, self, 0.800000012f) != 0 && GetCollHitMaterial() == 0) {
            float_a = *((float *)vars->unk_11C);
            float_a -= vars->unk_120;
            float_a *= 0.5f;
            if (float_a < math_fabs(self->position[2] - vec_head.f[2])) {
                float_a = (*((float *)vars->unk_11C) - vars->unk_120) * 0.5f;
            } else {
                float_a = math_fabs(self->position[2] - vec_head.f[2]);
            }
            if (vars->unk_C0[2] < 0.0f) {
                float_a = -float_a;
            }
            if (self->state == 0xE || self->state == 0xC) {
                float_a *= 2.0f;
            }
            self_pos_a = self->position;
            if (vec_distance_xy(self_pos_a, g_trace_start_pos) > 0.5f) {
                float_b = vec_distance_xy(self_pos_a, g_trace_start_pos) * 2.0f;
            } else {
                float_b = 1.0f;
            }
            if (g_game_l06_frame_counter[0] % 45 == self->uid && math_random_int_below(2) == 0) {
                RippleDisturb(g_ripple_l06_disturb_x, g_ripple_l06_disturb_y[0], 1, self->position[0], self->position[1], float_b, float_a);
            }
            if (g_game_l06_frame_counter[0] % ((func_001163B0() & 7) + 0x14) == 0) {
                float_c = math_random_float_range(1.5f, 2.4000001f);
                vec_head.f[0] += math_random_float_range(-0.150000006f, 0.150000006f);
                vec_head.f[1] += math_random_float_range(-0.150000006f, 0.150000006f);
                vec_head.f[2] = coll_get_ground_height_at_position(g_trace_start_pos, NULL);
                part_spawn_ripple(vec_head.f, NULL, -1, float_c, 5250.0f);
            }
        }
        if (vars->unk_13C >= 1.0f) {
            *(Quad *)g_hero_position = *(Quad *)self->position;
        }
        cur_index = vars->unk_108;
        if (cur_index != -1 && *(u8 *)((u8 *)*(u8 **)(g_moby_l06_table + (cur_index << 8) + 0x68) + 0x14) != 0) {
            if (self->next_seq != 0xD) {
                anim_start_blended(self, 0xD, 0, 0xA);
            }
            self->state = 0x14;
        }
        switch (self->state) {
        case 0:
            STUB_printf(g_str_actor_debug_b);
            break;
        case 20:
            cur_index = vars->unk_108;
            if (cur_index != -1 && *(u8 *)((u8 *)*(u8 **)(g_moby_l06_table + (cur_index << 8) + 0x68) + 0x14) == 0) {
                self->state = 0x15;
            }
            break;
        case 21:
            if (self->state_time >= 0x168) {
                if (self->next_seq != 0) {
                    anim_start_blended(self, 0, 0, 0xA);
                }
                self->state_time = 0;
                self->state = 1;
            } else {
                actor_apply_fall_move(self, vars, 0.00416666688f, 0.013888889f, 0.13333334f);
                self->state_time = self->state_time + 1;
            }
            break;
        case 1:
            if ((self->anim_flags & 2) && self->next_seq != 0) {
                anim_start_blended(self, 0, 0, 0xA);
            }
            if (ray_hit != 0 && hit.obj != NULL && hit.obj == g_hero.moby && group_is_member_in_state_range(self, 4, 6) == 0) {
                if (self->next_seq != 1) {
                    anim_start_blended(self, 1, 0, 0xA);
                }
                self->state = 4;
            }
            if (hit.obj != NULL && hit.obj == g_hero.moby && actor_probe_hits_target(self, hit.obj, 1.5f) != 0) {
                if (self->next_seq != 2) {
                    anim_start_blended(self, 2, 0, 2);
                }
                PlayMobySound(1, 0, self);
                self->state = 5;
            } else if (timer_expired != 0) {
                if (self->next_seq != 1) {
                    anim_start_blended(self, 1, 0, 0xA);
                }
                vars->timer = func_001163B0() % 200 + 0x12C;
                vars->target_heading = math_random_angle();
                self->state = 2;
            }
            FastVecScale(vars->unk_C0, vars->unk_C0, 0.949999988f);
            actor_apply_fall_move(self, vars, 0.00416666688f, 0.013888889f, 0.13333334f);
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case 2:
            if ((self->anim_flags & 2) && self->next_seq != 1) {
                anim_start_blended(self, 1, 0, 0xA);
            }
            if (ray_hit != 0 && hit.obj != NULL && hit.obj == g_hero.moby) {
                if (group_is_member_in_state_range(self, 4, 6) == 0) {
                    if (self->next_seq != 1) {
                        anim_start_blended(self, 1, 0, 0xA);
                    }
                    self->state = 4;
                }
            } else {
                MobySpringTurn(self, vars->target_heading, (u8 *)vars + 0x110, 0.000484813732f, 0.00126051577f, 0.029088825f);
                self->rot[1] = math_turn_angle_toward_target((u8 *)vars + 0x114, self->rot[1], 0.0f, 0.000484813732f, 0.00126051577f, 0.029088825f);
                if (timer_expired != 0 && IsPointInCuboid(self->position, vars->cuboid_index) != 0) {
                    if (self->next_seq != 0) {
                        anim_start_blended(self, 0, 0, 0xA);
                    }
                    vars->timer = func_001163B0() % 120 + 0x3C;
                    self->state = 1;
                }
            }
            actor_choose_free_heading(self, vars);
            if (actor_adjust_speed_facing(self, vars, vars->target_heading, 0.209439531f, 0.00166666671f, 0.52359885f, 0.00111111114f, 0.116666675f, 0.0500000045f) != 0 && timer_expired != 0) {
                if (self->next_seq != 0) {
                    anim_start_blended(self, 0, 0, 0xA);
                }
                vars->timer = func_001163B0() % 120 + 0x3C;
                self->state = 1;
            }
            if (hit.obj != NULL && hit.obj == g_hero.moby && actor_probe_hits_target(self, hit.obj, 1.5f) != 0) {
                if (self->next_seq != 2) {
                    anim_start_blended(self, 2, 0, 2);
                }
                PlayMobySound(1, 0, self);
                self->state = 5;
            }
            actor_apply_fall_move(self, vars, 0.00416666688f, 0.013888889f, 0.13333334f);
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case 4:
            self_pos_b = self->position;
            close_enough = 1;
            float_c = fast_arc_tan(hit.pos.f[0] - self->position[0], hit.pos.f[1] - self->position[1]);
            MobySpringTurn(self, float_c, (u8 *)vars + 0x110, 0.00349065894f, 0.0f, 0.209439546f);
            { float t = -fast_arc_tan(vec_distance_xy(self_pos_b, &hit), hit.pos.f[2] - self->position[2]);
            self->rot[1] = math_turn_angle_toward_target((u8 *)vars + 0x114, self->rot[1], t, 0.00349065894f, 0.0f, 0.209439546f); }
            if (vec_distance_xy(self_pos_b, g_hero_position) < 3.0f) {
            } else {
                close_enough = 0;
            }
            if (close_enough != 0) {
                FastVecScale(vars->unk_C0, vars->unk_C0, 0.899999976f);
            }
            if (actor_adjust_speed_facing(self, vars, float_c, 0.209439531f, 0.00555555569f, 0.52359885f, 0.000833333354f, 0.333333343f, 0.0833333358f) != 0 && close_enough != 0 && (u32)(*(int *)((u8 *)g_hero_position + 0x221C) - 0x11) < 2) {
                if (self->next_seq != 2) {
                    anim_start_blended(self, 2, 0, 2);
                }
                PlayMobySound(1, 0, self);
                self->collision = 0;
                self->state = 5;
                vars->unk_13C = 0.0f;
                qcopy(vars->unk_F0, self_pos_b);
            }
            vars->unk_128 = hit.pos.f[2] - 0.25f;
            actor_apply_fall_move(self, vars, 0.010555556f, 0.0f, 0.633333385f);
            if (ray_hit == 0 || g_hero.frames_off_ground == 0) {
                if (self->next_seq != 1) {
                    anim_start_blended(self, 1, 0, 0xA);
                }
                self->state = 2;
            }
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case 5:
            self_pos_c = self->position;
            moby_transform_joint_to_world(self, 0, vec_head.f);
            FastVecSub(&vec_delta, vec_head.f, self_pos_c);
            float_b = fast_arc_tan(hit.pos.f[0] - vec_head.f[0], hit.pos.f[1] - vec_head.f[1]);
            MobySpringTurn(self, float_b, (u8 *)vars + 0x110, 0.00349065894f, 0.0f, 0.209439546f);
            self->rot[1] = self->rot[1] * 0.699999988f;
            vars->unk_13C = vars->unk_13C + 0.0280000009f;
            qcopy(&vec_prev_pos, self_pos_c);
            FastVecSub(&vec_tmp1, &hit, &vec_delta);
            FastVecSub(&vec_tmp2, &vec_tmp1, vars->unk_F0);
            FastVecScale(&vec_tmp2, &vec_tmp2, vars->unk_13C < 1.0f ? vars->unk_13C : 1.0f);
            FastVecAdd(&vec_target, &vec_tmp2, vars->unk_F0);
            moby_move_over_ground(self, self_pos_c, &vec_target, 0.75f, 0.75f, 40.0f, 6.28318596f, 3);
            FastVecSub(vars->unk_C0, self_pos_c, &vec_prev_pos);
            if (vars->unk_13C >= 1.0f) {
                g_hero.health.hp = 0;
                hero_l00_set_move_state(HERO_STATE_DYING, 1);
                g_hero.moby->ray_collision = -1;
                g_hero.hide_hero = 1;
                self->state = 6;
            } else {
                vars->target_heading = float_b;
            }
            break;
        case 6:
            actor_choose_free_heading(self, vars);
            actor_adjust_speed_facing(self, vars, vars->target_heading, 0.209439531f, 0.00166666671f, 0.52359885f, 0.00111111114f, 0.116666675f, 0.0500000045f);
            actor_apply_fall_move(self, vars, 0.00333333341f, 0.013888889f, 0.116666675f);
            MobySpringTurn(self, vars->target_heading, (u8 *)vars + 0x110, 0.000436332368f, 0.000872664736f, 0.0523598865f);
            self->rot[1] = math_turn_angle_toward_target((u8 *)vars + 0x114, self->rot[1], 0.0f, 0.000436332368f, 0.000872664736f, 0.0523598865f);
            if ((self->anim_flags & 2) && self->next_seq != 1) {
                anim_start_blended(self, 1, 0, 0xA);
            }
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case 7:
            if (ray_hit != 0) {
                if (self->next_seq != 4) {
                    anim_start_blended(self, 4, 0, 0xA);
                }
                self->state = 9;
            } else if (timer_expired != 0) {
                if (self->next_seq != 4) {
                    anim_start_blended(self, 4, 0, 0xA);
                }
                vars->timer = func_001163B0() % 200 + 0x12C;
                vars->target_heading = math_random_angle();
                self->state = 8;
            }
            vel_a = vars->unk_C0;
            FastVecScale(vel_a, vel_a, 0.949999988f);
            vars->unk_C0[2] = vars->unk_C0[2] - 0.163333341f;
            if (math_blend_scaled_count(self, vel_a, 0x400, 0x10, 1.0f, 0.0f) != 0) {
                FastVecScale(vel_a, vel_a, 0.5f);
            }
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case 8:
            if (ray_hit != 0) {
                if (self->next_seq != 4) {
                    anim_start_blended(self, 4, 0, 0xA);
                }
                self->state = 9;
            } else {
                MobySpringTurn(self, vars->target_heading, (u8 *)vars + 0x110, 0.000218166184f, 0.000436332368f, 0.0130899716f);
                self->rot[1] = math_turn_angle_toward_target((u8 *)vars + 0x114, self->rot[1], 0.0f, 0.000218166184f, 0.000436332368f, 0.0130899716f);
                if (timer_expired != 0 && IsPointInCuboid(self->position, vars->cuboid_index) != 0) {
                    if (self->next_seq != 3) {
                        anim_start_blended(self, 3, 0, 0xA);
                    }
                    vars->timer = func_001163B0() % 120 + 0x3C;
                    self->state = 7;
                }
            }
            actor_choose_free_heading(self, vars);
            if (actor_adjust_speed_facing(self, vars, vars->target_heading, 0.3490659f, 0.000833333354f, 1.0471977f, 0.00249999994f, 0.0166666675f, 0.0166666675f) != 0 && timer_expired != 0) {
                if (self->next_seq != 3) {
                    anim_start_blended(self, 3, 0, 0xA);
                }
                vars->timer = func_001163B0() % 120 + 0x3C;
                self->state = 7;
            }
            vel_b = vars->unk_C0;
            vars->unk_C0[2] = vars->unk_C0[2] - 0.163333341f;
            if (math_blend_scaled_count(self, vel_b, 0x400, 0x10, 1.0f, 0.0f) != 0) {
                FastVecScale(vel_b, vel_b, 0.5f);
            }
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case 9:
        case 10:
            float_a = fast_arc_tan(hit.pos.f[0] - self->position[0], hit.pos.f[1] - self->position[1]);
            MobySpringTurn(self, float_a, (u8 *)vars + 0x110, 0.000218166184f, 0.000436332368f, 0.0130899716f);
            if (actor_adjust_speed_facing(self, vars, float_a, 0.52359885f, 0.00111111114f, 1.57079649f, 0.00249999994f, 0.0250000022f, 0.0166666675f) != 0 && vec_distance_xy(self->position, &hit) < 1.89999998f && self->state != 0xA) {
                if (self->next_seq != 5) {
                    anim_start_blended(self, 5, 0, 2);
                }
                self->state = 0xA;
            }
            vel_c = vars->unk_C0;
            vars->unk_C0[2] = vars->unk_C0[2] - 0.163333341f;
            if (math_blend_scaled_count(self, vel_c, 0x400, 0x10, 1.0f, 0.0f) != 0) {
                FastVecScale(vel_c, vel_c, 0.5f);
            }
            vars->unk_48 = FloatToInt(8.0f);
            vars->unk_4A = FloatToInt(9.60000038f);
            if (ray_hit == 0) {
                if (self->next_seq != 4) {
                    anim_start_blended(self, 4, 0, 0xA);
                }
                self->state = 8;
            }
            actor_try_pickup_transition(self, vars, 0xA, 5, 17.0f, 20.0f, 1.0f, 1.0f, 1.0f, 4, 4, 0xB, hit.obj);
            if (self->anim_flags & 2) {
                if (self->next_seq != 4) {
                    anim_start_blended(self, 4, 0, 0xA);
                }
                vars->timer = func_001163B0() % 200 + 0x12C;
                self->state = 8;
            }
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case 11:
            if (self->anim_flags & 2) {
                self->state = 7;
            }
            break;
        case 12:
            if (mine_fall(self, (u8 *)vars + 0x60) & 1) {
                actor_start_size_anim(self, vars);
            }
            break;
        case 13:
            if (self->anim_flags & 2) {
                actor_start_size_anim(self, vars);
            }
            break;
        case 14:
            if (mine_fall(self, (u8 *)vars + 0x60) & (self->anim_flags & 2)) {
                SpawnExplosionEffects(self, vars->unk_C0, NULL, 0.0f, 0.0f, 3, 3, 5, 2.0f, 1.0f, 4.0f, 1.0f, -1, 7.0f, 0, 1, -1, 0, 0x810001);
                DeleteMoby(self);
                return;
            }
            break;
        case 16:
            vel_d = vars->unk_C0;
            FastVecScale(vel_d, vel_d, 0.949999988f);
            vars->unk_C0[2] = vars->unk_C0[2] - 0.163333341f;
            math_blend_scaled_count(self, vel_d, 0x400, 0x10, 1.0f, 0.0f);
            if (self->anim_flags & 2) {
                actor_start_size_anim(self, vars);
            }
            break;
        case 15:
            vel_e = vars->unk_C0;
            FastVecScale(vel_e, vel_e, 0.949999988f);
            vars->unk_C0[2] = vars->unk_C0[2] - 0.163333341f;
            math_blend_scaled_count(self, vel_e, 0x400, 0x10, 1.0f, 0.0f);
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case 17:
            FastVecScale(vars->unk_C0, vars->unk_C0, 0.949999988f);
            if (self->anim_flags & 2) {
                actor_start_size_anim(self, vars);
            }
            break;
        }
    check:
        if (self->position[0] < 2.0f || self->position[0] > 1021.0f || self->position[1] < 2.0f || self->position[1] > 1021.0f || self->position[2] < 2.0f || self->position[2] > 1021.0f) {
            DeleteMoby(self);
        }
    }
}
