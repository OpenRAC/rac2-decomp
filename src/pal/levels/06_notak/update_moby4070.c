#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/particles.h"

#include "pvars/moby4070.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

#define NULL (0)
typedef struct { Vec4 pos, v30, v40, v50; void *obj; int kind; } Moby4070Hit;
extern char g_hero_position[];
extern int g_level_frame_count_l06[] __attribute__((sda));
extern int g_ripple_surface_count_l06[] __attribute__((sda));
extern CollisionHit g_collision_hit_l06;
extern char g_str_actor_debug_a[], g_str_actor_debug_b[];
extern u8 *g_moby_pool_start_l06 __attribute__((sda));
extern int g_ripple_surfaces_l06 __attribute__((sda));
extern u8 g_next_state_table[9] __attribute__((sda));
extern u8 g_next_anim_table[9] __attribute__((sda));
extern void STUB_printf(const char *, ...);
extern void anim_start_blended_pal(void *, int, int, int);
extern float MobySpringTurn(void *, float, void *, float, float, float);
extern void gfx_update_color_fade_pal(void *, void *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern s32 hero_set_move_state_l00_pal(int, int);
extern void moby_update_empty_alt(void *, void *, void *);
extern int mine_fall_pal(void *, void *);
extern int moby_find_nearest_target(void *, void *, float);
extern void part_update_attached_scale(void *, int, void *, float);
extern int actor_classify_headroom(void *, void *);
extern void actor_start_size_anim(void *, void *);
extern int spawn_record_resolve_links(void *, void *);
extern void actor_choose_free_heading(void *, void *);
extern void actor_apply_fall_move_pal(void *, void *, float, float, float);
extern int actor_adjust_speed_facing(void *, void *, float, float, float, float, float, float, float);
extern void actor_try_pickup_transition_pal(void *, void *, int, int, float, float, float, float, float, int, int, int, void *);
extern int actor_probe_hits_target(void *, void *, float);
extern int group_is_member_in_state_range(void *, int, int);

void UpdateMoby4070_pal(Moby *self) {
    Moby4070Hit hit;
    Vec4 vec_head, vec_delta, vec_tmp1, vec_tmp2, vec_prev_pos, vec_target;
    Moby4070Vars *vars;
    u8 *path_data;
    u8 *self_pos_a, *self_pos_b, *self_pos_c, *vel_a, *vel_b, *vel_c, *vel_d, *vel_e;
    int ray_hit, timer_expired, close_enough, table_idx;
    u8 next_anim, next_state;
    u8 old_mode;
    int cur_index;
    int new_mode;
    float float_a, float_b, float_c;

    if (self != NULL && (vars = self->pvars) != NULL) {
        part_update_attached_scale(self, 0, vars->node, 2.2f);
        if (self->state == 0) {
            if (spawn_record_resolve_links(self, vars) != 0) {
                STUB_printf(g_str_actor_debug_a, self->uid);
                DeleteMoby(self);
                return;
            }
            goto check;
        }
        moby_find_nearest_target(self, &hit, 30.0f);
        moby_update_empty_alt(self, vars, &vars->info.health);
        gfx_update_color_fade_pal(self, &vars->fade);
        timer_expired = fast_dec_word_timer(&vars->timer) != 0;
        if (vars->path_idx_a != 0 && self->state >= MOBY4070_STANDS) {
            path_data = vars->path_b;
            ray_hit = point_in_path_xy(&hit, path_data + 0x10, *(int *)path_data) != 0;
        } else {
            path_data = vars->path_b;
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
        if (vars->path_idx_a != 0) {
            path_data = vars->path;
            point_in_path_xy(self->position, path_data + 0x10, *(int *)path_data);
        }
        old_mode = self->command;
        next_state = 0xFF;
        new_mode = actor_classify_headroom(self, vars);
        next_anim = 0xFF;
        self->command = new_mode;
        if (old_mode != (u8)new_mode) {
            table_idx = (u8)new_mode + old_mode * 3;
            next_state = g_next_state_table[table_idx];
            next_anim = g_next_anim_table[table_idx];
        }
        moby_transform_joint_to_world(self, 0, vec_head.f);
        if (coll_test_point(vec_head.f, 1, self, 0.8f) != 0 && GetCollHitMaterial() == 0) {
            float_a = *((float *)vars->ceiling);
            float_a -= vars->height;
            float_a *= 0.5f;
            if (float_a < math_fabs(self->position[2] - vec_head.f[2])) {
                float_a = (*((float *)vars->ceiling) - vars->height) * 0.5f;
            } else {
                float_a = math_fabs(self->position[2] - vec_head.f[2]);
            }
            if (vars->drift[2] < 0.0f) {
                float_a = -float_a;
            }
            if (self->state == MOBY4070_DIES || self->state == MOBY4070_IS_KNOCKED_BACK) {
                float_a *= 2.0f;
            }
            self_pos_a = self->position;
            if (vec_distance_xy(self_pos_a, g_collision_hit_l06.point.i) > 0.5f) {
                float_b = vec_distance_xy(self_pos_a, g_collision_hit_l06.point.i) * 2.0f;
            } else {
                float_b = 1.0f;
            }
            if (g_level_frame_count_l06[0] % 45 == self->uid && math_random_int_below(2) == 0) {
                RippleDisturb(g_ripple_surfaces_l06, g_ripple_surface_count_l06[0], 1, self->position[0], self->position[1], float_b, float_a);
            }
            if (g_level_frame_count_l06[0] % ((rand() & 7) + 0x14) == 0) {
                float_c = math_random_float_range(1.5f, 2.4f);
                vec_head.f[0] += math_random_float_range(-0.15f, 0.15f);
                vec_head.f[1] += math_random_float_range(-0.15f, 0.15f);
                vec_head.f[2] = coll_get_ground_height_at_position(g_collision_hit_l06.point.i, NULL);
                part_spawn_ripple(vec_head.f, NULL, -1, float_c, 5250.0f);
            }
        }
        if (vars->speed_scale >= 1.0f) {
            vec_copy(g_hero_position, self->position);
        }
        cur_index = vars->anchor_idx;
        if (cur_index != -1 && *(u8 *)((u8 *)((Moby *)(g_moby_pool_start_l06 + (cur_index << 8)))->pvars + 0x14) != 0) {
            if (self->next_seq != 0xD) {
                anim_start_blended_pal(self, 0xD, 0, 0xA);
            }
            self->state = MOBY4070_IS_HELD;
        }
        switch (self->state) {
        case 0:
            STUB_printf(g_str_actor_debug_b);
            break;
        case MOBY4070_IS_HELD:
            cur_index = vars->anchor_idx;
            if (cur_index != -1 && *(u8 *)((u8 *)((Moby *)(g_moby_pool_start_l06 + (cur_index << 8)))->pvars + 0x14) == 0) {
                self->state = MOBY4070_IS_LET_GO;
            }
            break;
        case MOBY4070_IS_LET_GO:
            if (self->state_time >= 0x168) {
                if (self->next_seq != 0) {
                    anim_start_blended_pal(self, 0, 0, 0xA);
                }
                self->state_time = 0;
                self->state = MOBY4070_FLOATS;
            } else {
                actor_apply_fall_move_pal(self, vars, 0.006f, PAL_ACCEL(PER_SEC_SQ(50)), PAL_SPEED(PER_SEC(8)));
                self->state_time = self->state_time + 1;
            }
            break;
        case MOBY4070_FLOATS:
            if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 0) {
                anim_start_blended_pal(self, 0, 0, 0xA);
            }
            if (ray_hit != 0 && hit.obj != NULL && hit.obj == g_hero.moby && group_is_member_in_state_range(self, 4, 6) == 0) {
                if (self->next_seq != 1) {
                    anim_start_blended_pal(self, 1, 0, 0xA);
                }
                self->state = MOBY4070_CHASES;
            }
            if (hit.obj != NULL && hit.obj == g_hero.moby && actor_probe_hits_target(self, hit.obj, 1.5f) != 0) {
                if (self->next_seq != 2) {
                    anim_start_blended_pal(self, 2, 0, 2);
                }
                PlayMobySound(1, 0, self);
                self->state = MOBY4070_EATS_HERO;
            } else if (timer_expired != 0) {
                if (self->next_seq != 1) {
                    anim_start_blended_pal(self, 1, 0, 0xA);
                }
                vars->timer = rand() % 200 + 0x12C;
                vars->target_heading = math_random_angle();
                self->state = MOBY4070_SWIMS;
            }
            FastVecScale(vars->drift, vars->drift, 0.94f);
            actor_apply_fall_move_pal(self, vars, 0.006f, PAL_ACCEL(PER_SEC_SQ(50)), PAL_SPEED(PER_SEC(8)));
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended_pal(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case MOBY4070_SWIMS:
            if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 1) {
                anim_start_blended_pal(self, 1, 0, 0xA);
            }
            if (ray_hit != 0 && hit.obj != NULL && hit.obj == g_hero.moby) {
                if (group_is_member_in_state_range(self, 4, 6) == 0) {
                    if (self->next_seq != 1) {
                        anim_start_blended_pal(self, 1, 0, 0xA);
                    }
                    self->state = MOBY4070_CHASES;
                }
            } else {
                MobySpringTurn(self, vars->target_heading, &vars->turn_velocity, PAL_ACCEL(DEG_PER_SEC_SQ(100)), 0.0018151427f, 0.03490659f);
                self->rot[1] = math_turn_angle_toward_target(&vars->pitch_velocity, self->rot[1], 0.0f, PAL_ACCEL(DEG_PER_SEC_SQ(100)), 0.0018151427f, 0.03490659f);
                if (timer_expired != 0 && IsPointInCuboid(self->position, vars->cuboid_index) != 0) {
                    if (self->next_seq != 0) {
                        anim_start_blended_pal(self, 0, 0, 0xA);
                    }
                    vars->timer = rand() % 120 + 0x3C;
                    self->state = MOBY4070_FLOATS;
                }
            }
            actor_choose_free_heading(self, vars);
            if (actor_adjust_speed_facing(self, vars, vars->target_heading, DEG(12), PAL_ACCEL(PER_SEC_SQ(6)), DEG(30), PAL_ACCEL(PER_SEC_SQ(4)), PAL_SPEED(PER_SEC(7)), 0.060000002f) != 0 && timer_expired != 0) {
                if (self->next_seq != 0) {
                    anim_start_blended_pal(self, 0, 0, 0xA);
                }
                vars->timer = rand() % 120 + 0x3C;
                self->state = MOBY4070_FLOATS;
            }
            if (hit.obj != NULL && hit.obj == g_hero.moby && actor_probe_hits_target(self, hit.obj, 1.5f) != 0) {
                if (self->next_seq != 2) {
                    anim_start_blended_pal(self, 2, 0, 2);
                }
                PlayMobySound(1, 0, self);
                self->state = MOBY4070_EATS_HERO;
            }
            actor_apply_fall_move_pal(self, vars, 0.006f, PAL_ACCEL(PER_SEC_SQ(50)), PAL_SPEED(PER_SEC(8)));
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended_pal(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case MOBY4070_CHASES:
            self_pos_b = self->position;
            close_enough = 1;
            float_c = fast_arc_tan(hit.pos.f[0] - self->position[0], hit.pos.f[1] - self->position[1]);
            MobySpringTurn(self, float_c, &vars->turn_velocity, PAL_ACCEL(DEG(0.2f)), 0.0f, PAL_SPEED(PER_SEC(DEG(720))));
            { float t = -fast_arc_tan(vec_distance_xy(self_pos_b, &hit), hit.pos.f[2] - self->position[2]);
            self->rot[1] = math_turn_angle_toward_target(&vars->pitch_velocity, self->rot[1], t, PAL_ACCEL(DEG(0.2f)), 0.0f, PAL_SPEED(PER_SEC(DEG(720)))); }
            if (vec_distance_xy(self_pos_b, g_hero_position) < 3.0f) {
            } else {
                close_enough = 0;
            }
            if (close_enough != 0) {
                FastVecScale(vars->drift, vars->drift, 0.88f);
            }
            if (actor_adjust_speed_facing(self, vars, float_c, DEG(12), PAL_ACCEL(PER_SEC_SQ(20)), DEG(30), PAL_ACCEL(PER_SEC_SQ(3)), PAL_SPEED(PER_SEC(20)), PAL_SPEED(PER_SEC(5))) != 0 && close_enough != 0 && (u32)(*(int *)((u8 *)g_hero_position + 0x221C) - 0x11) < 2) {
                if (self->next_seq != 2) {
                    anim_start_blended_pal(self, 2, 0, 2);
                }
                PlayMobySound(1, 0, self);
                self->collision = 0;
                self->state = MOBY4070_EATS_HERO;
                vars->speed_scale = 0.0f;
                qcopy(vars->target_position, self_pos_b);
            }
            vars->hover_z = hit.pos.f[2] - 0.25f;
            actor_apply_fall_move_pal(self, vars, 0.0152f, 0.0f, 0.76000005f);
            if (ray_hit == 0 || g_hero.frames_off_ground == 0) {
                if (self->next_seq != 1) {
                    anim_start_blended_pal(self, 1, 0, 0xA);
                }
                self->state = MOBY4070_SWIMS;
            }
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended_pal(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case MOBY4070_EATS_HERO:
            self_pos_c = self->position;
            moby_transform_joint_to_world(self, 0, vec_head.f);
            FastVecSub(&vec_delta, vec_head.f, self_pos_c);
            float_b = fast_arc_tan(hit.pos.f[0] - vec_head.f[0], hit.pos.f[1] - vec_head.f[1]);
            MobySpringTurn(self, float_b, &vars->turn_velocity, PAL_ACCEL(DEG(0.2f)), 0.0f, PAL_SPEED(PER_SEC(DEG(720))));
            self->rot[1] = self->rot[1] * PAL_SPEED(0.7f);
            vars->speed_scale = vars->speed_scale + 0.028f;
            qcopy(&vec_prev_pos, self_pos_c);
            FastVecSub(&vec_tmp1, &hit, &vec_delta);
            FastVecSub(&vec_tmp2, &vec_tmp1, vars->target_position);
            FastVecScale(&vec_tmp2, &vec_tmp2, vars->speed_scale < 1.0f ? vars->speed_scale : 1.0f);
            FastVecAdd(&vec_target, &vec_tmp2, vars->target_position);
            moby_move_over_ground(self, self_pos_c, &vec_target, 0.75f, 0.75f, 40.0f, DEG(360), 3);
            FastVecSub(vars->drift, self_pos_c, &vec_prev_pos);
            if (vars->speed_scale >= 1.0f) {
                g_hero.health.hp = 0;
                hero_set_move_state_l00_pal(HERO_STATE_DYING, 1);
                g_hero.moby->ray_collision = -1;
                g_hero.hide_hero = 1;
                self->state = MOBY4070_SWIMS_AWAY;
            } else {
                vars->target_heading = float_b;
            }
            break;
        case MOBY4070_SWIMS_AWAY:
            actor_choose_free_heading(self, vars);
            actor_adjust_speed_facing(self, vars, vars->target_heading, DEG(12), PAL_ACCEL(PER_SEC_SQ(6)), DEG(30), PAL_ACCEL(PER_SEC_SQ(4)), PAL_SPEED(PER_SEC(7)), 0.060000002f);
            actor_apply_fall_move_pal(self, vars, PAL_ACCEL(0.0033333334f), PAL_ACCEL(PER_SEC_SQ(50)), PAL_SPEED(PER_SEC(7)));
            MobySpringTurn(self, vars->target_heading, &vars->turn_velocity, PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_ACCEL(DEG_PER_SEC(3)), PAL_SPEED(PER_SEC(DEG(180))));
            self->rot[1] = math_turn_angle_toward_target(&vars->pitch_velocity, self->rot[1], 0.0f, PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_ACCEL(DEG_PER_SEC(3)), PAL_SPEED(PER_SEC(DEG(180))));
            if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 1) {
                anim_start_blended_pal(self, 1, 0, 0xA);
            }
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended_pal(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case MOBY4070_STANDS:
            if (ray_hit != 0) {
                if (self->next_seq != 4) {
                    anim_start_blended_pal(self, 4, 0, 0xA);
                }
                self->state = MOBY4070_CHASES_ON_LAND;
            } else if (timer_expired != 0) {
                if (self->next_seq != 4) {
                    anim_start_blended_pal(self, 4, 0, 0xA);
                }
                vars->timer = rand() % 200 + 0x12C;
                vars->target_heading = math_random_angle();
                self->state = MOBY4070_WALKS;
            }
            vel_a = vars->drift;
            FastVecScale(vel_a, vel_a, 0.94f);
            vars->drift[2] = vars->drift[2] - PAL_SPEED(PER_SEC(9.8f));
            if (math_blend_scaled_count(self, vel_a, 0x400, 0x10, 1.0f, 0.0f) != 0) {
                FastVecScale(vel_a, vel_a, 0.5f);
            }
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended_pal(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case MOBY4070_WALKS:
            if (ray_hit != 0) {
                if (self->next_seq != 4) {
                    anim_start_blended_pal(self, 4, 0, 0xA);
                }
                self->state = MOBY4070_CHASES_ON_LAND;
            } else {
                MobySpringTurn(self, vars->target_heading, &vars->turn_velocity, PAL_ACCEL(DEG_PER_SEC_SQ(45)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(PER_SEC(DEG(45))));
                self->rot[1] = math_turn_angle_toward_target(&vars->pitch_velocity, self->rot[1], 0.0f, PAL_ACCEL(DEG_PER_SEC_SQ(45)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(PER_SEC(DEG(45))));
                if (timer_expired != 0 && IsPointInCuboid(self->position, vars->cuboid_index) != 0) {
                    if (self->next_seq != 3) {
                        anim_start_blended_pal(self, 3, 0, 0xA);
                    }
                    vars->timer = rand() % 120 + 0x3C;
                    self->state = MOBY4070_STANDS;
                }
            }
            actor_choose_free_heading(self, vars);
            if (actor_adjust_speed_facing(self, vars, vars->target_heading, DEG(20), PAL_ACCEL(PER_SEC_SQ(3)), DEG(60), PAL_ACCEL(0.0025f), PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(1))) != 0 && timer_expired != 0) {
                if (self->next_seq != 3) {
                    anim_start_blended_pal(self, 3, 0, 0xA);
                }
                vars->timer = rand() % 120 + 0x3C;
                self->state = MOBY4070_STANDS;
            }
            vel_b = vars->drift;
            vars->drift[2] = vars->drift[2] - PAL_SPEED(PER_SEC(9.8f));
            if (math_blend_scaled_count(self, vel_b, 0x400, 0x10, 1.0f, 0.0f) != 0) {
                FastVecScale(vel_b, vel_b, 0.5f);
            }
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended_pal(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case MOBY4070_CHASES_ON_LAND:
        case MOBY4070_ATTACKS_ON_LAND:
            float_a = fast_arc_tan(hit.pos.f[0] - self->position[0], hit.pos.f[1] - self->position[1]);
            MobySpringTurn(self, float_a, &vars->turn_velocity, PAL_ACCEL(DEG_PER_SEC_SQ(45)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(PER_SEC(DEG(45))));
            if (actor_adjust_speed_facing(self, vars, float_a, DEG(30), PAL_ACCEL(PER_SEC_SQ(4)), DEG(90), PAL_ACCEL(0.0025f), 0.030000001f, PAL_SPEED(PER_SEC(1))) != 0 && vec_distance_xy(self->position, &hit) < 1.9f && self->state != MOBY4070_ATTACKS_ON_LAND) {
                if (self->next_seq != 5) {
                    anim_start_blended_pal(self, 5, 0, 2);
                }
                self->state = MOBY4070_ATTACKS_ON_LAND;
            }
            vel_c = vars->drift;
            vars->drift[2] = vars->drift[2] - PAL_SPEED(PER_SEC(9.8f));
            if (math_blend_scaled_count(self, vel_c, 0x400, 0x10, 1.0f, 0.0f) != 0) {
                FastVecScale(vel_c, vel_c, 0.5f);
            }
            vars->info.look_range = FloatToInt(8.0f);
            vars->info.look_height = FloatToInt(9.6f);
            if (ray_hit == 0) {
                if (self->next_seq != 4) {
                    anim_start_blended_pal(self, 4, 0, 0xA);
                }
                self->state = MOBY4070_WALKS;
            }
            actor_try_pickup_transition_pal(self, vars, 0xA, 5, 17.0f, 20.0f, 1.0f, 1.0f, 1.0f, 4, 4, 0xB, hit.obj);
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                if (self->next_seq != 4) {
                    anim_start_blended_pal(self, 4, 0, 0xA);
                }
                vars->timer = rand() % 200 + 0x12C;
                self->state = MOBY4070_WALKS;
            }
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended_pal(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case MOBY4070_ENDS_ATTACK:
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                self->state = MOBY4070_STANDS;
            }
            break;
        case MOBY4070_IS_KNOCKED_BACK:
            if (mine_fall_pal(self, &vars->knock) & 1) {
                actor_start_size_anim(self, vars);
            }
            break;
        case MOBY4070_IS_HIT:
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                actor_start_size_anim(self, vars);
            }
            break;
        case MOBY4070_DIES:
            if (mine_fall_pal(self, &vars->knock) & (self->anim_flags & MOBY_ANIM_ENDED)) {
                SpawnExplosionEffects_pal(self, vars->drift, NULL, 0.0f, 0.0f, 3, 3, 5, 2.0f, 1.0f, 4.0f, 1.0f, -1, 7.0f, 0, 1, -1, 0, 0x810001);
                DeleteMoby(self);
                return;
            }
            break;
        case 16:
            vel_d = vars->drift;
            FastVecScale(vel_d, vel_d, 0.94f);
            vars->drift[2] = vars->drift[2] - PAL_SPEED(PER_SEC(9.8f));
            math_blend_scaled_count(self, vel_d, 0x400, 0x10, 1.0f, 0.0f);
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                actor_start_size_anim(self, vars);
            }
            break;
        case 15:
            vel_e = vars->drift;
            FastVecScale(vel_e, vel_e, 0.94f);
            vars->drift[2] = vars->drift[2] - PAL_SPEED(PER_SEC(9.8f));
            math_blend_scaled_count(self, vel_e, 0x400, 0x10, 1.0f, 0.0f);
            if (next_state != 0xFF) {
                if (self->next_seq != next_anim) {
                    anim_start_blended_pal(self, next_anim, 0, 6);
                }
                self->state = next_state;
            }
            break;
        case 17:
            FastVecScale(vars->drift, vars->drift, 0.94f);
            if (self->anim_flags & MOBY_ANIM_ENDED) {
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
