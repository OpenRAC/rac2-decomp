#include "common.h"
#include "moby_classes.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/snapper.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/particles.h"

/* snapper_update_pal, the PAL copy of snapper_update: the same C at 50 Hz. Frame counts
 * become literals or (x * 5 + 2) / 6, rates per frame are multiplied by 6/5. It has a unit of its
 * own for the template's two flags (config/cflags.txt). The scaled limit at vars + 0x738 no longer
 * lets the jump thread past the second test, so the template's goto is gone here. */
extern void STUB_printf(const char *, ...);
extern void SetDeathBits_pal(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int coll_test_hit_at_bone(float, float, float, void *, int, int, int, int, int);
extern int moby_step_controller_pal(void *, void *, float);
extern int moby_turn_toward_target_l01_pal(void *, void *);
extern int coll_find_clear_side_point(void *, void *, void *, int, float, float);
extern void ride_platform_start(u8 *);
extern int ride_platform_can_start(u8 *);
extern void platform_set_path_index(u8 *, u8 *);
extern int ClaimNearestObjectSlot(u8 *);
extern void grulch_release_slot(u8 *);
extern int grulch_pick_random_path_point(u8 *);
extern int grulch_is_target_reachable(u8 *);
extern void snapper_init_state_check_hits_pal(void);
extern Moby *g_moby_pool_start_l17[] __attribute__((sda));
extern int g_snapper_joint_index[] __attribute__((sda));
extern u8 *g_moby_group_lists_l17[];
extern LevelPath *g_paths_l17[];
extern CameraSystem g_camera_l17;
extern CollisionHit g_collision_hit_l17;
extern char g_str_snapper_debug_a[], g_str_snapper_state_change[], g_str_snapper_debug_b[], g_str_snapper_debug_c[];
extern float g_snapper_min_value __attribute__((sda));
extern float g_snapper_chase_distance __attribute__((sda));
extern int g_snapper_turn_rate_a __attribute__((sda));
extern int g_snapper_turn_rate_b __attribute__((sda));
extern float g_snapper_speed_a __attribute__((sda));
extern float g_snapper_speed_b __attribute__((sda));
extern float g_snapper_attack_distance __attribute__((sda));
extern float g_snapper_attack_margin __attribute__((sda));
extern float g_snapper_turn_radius __attribute__((sda));
extern int g_snapper_int_param_a __attribute__((sda));
extern float g_snapper_side_point_dist __attribute__((sda));
extern int g_snapper_int_param_b __attribute__((sda));
extern int g_snapper_anim_blend_frames __attribute__((sda));
extern float g_snapper_arrive_distance __attribute__((sda));
extern int g_snapper_timer_limit __attribute__((sda));
extern float g_snapper_bite_end_progress __attribute__((sda));
extern float g_snapper_attack_hit_progress __attribute__((sda));
extern float g_snapper_attack_end_progress __attribute__((sda));
extern float g_snapper_chase_scale __attribute__((sda));
extern int g_snapper_damage_type_move __attribute__((sda));
extern int g_snapper_damage_type_bite __attribute__((sda));
extern float g_snapper_hit_radius __attribute__((sda));

/* Updates the two-headed Smolgian snapper (PAL: 50 Hz timings): it sets itself up, walks along its path, chases the player, bites when close, and is removed if it falls out of the level. */
void snapper_update_pal(Moby *self) {
    HitInfo hit_info;
    SnapperVars *vars = (self->pvars);
    float target_distance, target_heading, anim_frame, anim_speed, attack_anim_frame, chase_scale, bite_anim_frame, retreat_heading, height, idle_anim_frame;
    Vec4 target_point, probe_point, probe_end;
    float path_cost;
    int attached_index, damage_type, hit_flags, point_index;
    int leader_index, platform_index_now;
    Moby *leader;
    int attempts, move_flags, near_ground, retreat_move_flags;
    float fallback_distance;
    Moby *moby_pool;

    snapper_init_state_check_hits_pal();
    target_distance = vec_distance_xy(self->position, vars->aim.position);
    target_heading = fast_arc_tan(vars->aim.position[0] - self->position[0], vars->aim.position[1] - self->position[1]);
    attached_index = vars->platform_index;
    if (attached_index != -1) {
        if (((Moby *)(u8 *)g_moby_pool_start_l17[0])[attached_index].oclass != MOBY_CLASS_FALLING_OBJECT) {
            STUB_printf(g_str_snapper_debug_a);
        } else {
            platform_set_path_index((u8 *)&((Moby *)(u8 *)g_moby_pool_start_l17[0])[attached_index], self);
        }
    }
    switch (self->behavior) {
    case 5:
        moby_transform_point_and_rotation_by_parent(self, &g_moby_pool_start_l17[0][vars->platform_index], self->position, self->rot, self->position, self->rot);
        leader_index = vars->leader_index;
        if (leader_index == -1 || (leader = &g_moby_pool_start_l17[0][leader_index]) == self || leader == 0 || leader->state == MOBY_FREE || leader->state == MOBY_DELETED) {
            platform_index_now = vars->platform_index;
            if (platform_index_now != -1) {
                if (vars->sees_target == 1 && ride_platform_can_start(&g_moby_pool_start_l17[0][platform_index_now])) {
                    ride_platform_start(&g_moby_pool_start_l17[0][vars->platform_index]);
                    if (((Moby *)(u8 *)g_moby_pool_start_l17[0])[vars->platform_index].oclass == MOBY_CLASS_FALLING_OBJECT) {
                        if (self->state != SNAPPER_WAITS_FOR_SLOT) moby_set_state(self, SNAPPER_WAITS_FOR_SLOT, -1);
                        moby_pool = g_moby_pool_start_l17[0];
                        self->flags = self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                        self->collision = self->pclass->collision;
                        self->rot[2] = moby_pool[vars->platform_index].rot[2];
                    } else if (self->state != SNAPPER_WAITS_FOR_SLOT) {
                        moby_set_state(self, SNAPPER_WAITS_FOR_SLOT, -1);
                    }
                }
                break;
            }
            goto case0;
        }
        break;
    case 0:
    case0:
        if (vars->sees_target == 1) {
            if (vars->is_awake == 0 || g_moby_group_lists_l17[self->group] == 0 || ClaimNearestObjectSlot(self) != 0) {
                moby_set_state(self, SNAPPER_NOTICES, 2);
            } else {
                moby_set_state(self, 7, 6);
                if (self->next_seq != 1) anim_start_blended_pal(self, 1, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
            }
            moby_set_controller_speed_limits(self, (float)g_snapper_turn_rate_a * PAL_ACCEL(PER_SEC_SQ(1)), g_snapper_speed_a * PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(DEG(360))), PAL_SPEED(PER_SEC(DEG(360))));
            vars->alert_time = 0xA7;
            vars->move.flags = vars->move.flags | 0x10;
        }
        break;
    case 2:
        if (vars->sees_target == 1) vars->alert_time = 0xA7;
        if (FastDecTimer((short *)&vars->alert_time) != 0) {
            moby_set_state(self, SNAPPER_RIDES, 4);
            if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
            if (self->next_seq != 3) anim_start_blended_pal(self, 3, 0, 0x11);
            vars->alert_time = 0xB7;
        }
        break;
    case 4:
        if (vars->sees_target == 1) goto alert;
        goto b62;
    case 6:
        if (ClaimNearestObjectSlot(self) != 0) {
            if ((self->seq != 1 && self->next_seq != 1) || (self->anim_flags & MOBY_ANIM_ENDED)) {
alert:
                moby_set_state(self, SNAPPER_CHASES, 2);
                moby_set_controller_speed_limits(self, (float)g_snapper_turn_rate_a * PAL_ACCEL(PER_SEC_SQ(1)), g_snapper_speed_a * PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(DEG(360))), PAL_SPEED(PER_SEC(DEG(360))));
                vars->alert_time = 0xA7;
                vars->move.flags = vars->move.flags | 0x10;
            }
        } else {
            anim_frame = moby_get_anim_value(self);
            if (vars->sees_target == 1) vars->alert_time = 0xA7;
            if ((self->anim_flags & MOBY_ANIM_ENDED) && self->seq == 3 && self->next_seq != 0xE) anim_start_blended_pal(self, 0xE, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
            if (anim_frame >= 20.0f && self->seq == 0xE && self->next_seq != 3) anim_start_blended_pal(self, 3, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                if (self->seq == 1) {
                    if (self->next_seq != 0xE) anim_start_blended_pal(self, 0xE, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
                    goto b60;
                }
            } else {
b60:
                if (self->seq == 1) {
                    StepAngleTowardTarget(&self->rot[2], 0, fast_arc_tan(vars->aim.position[0] - self->position[0], vars->aim.position[1] - self->position[1]), PAL_SPEED(PER_SEC(DEG(360))));
                }
            }
b62:
            if (FastDecTimer((short *)&vars->alert_time) != 0) {
                if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
                if (self->next_seq != 2) anim_start_blended_pal(self, 2, 0, 0x11);
                moby_set_state(self, SNAPPER_STANDS, 0);
            }
        }
        break;
    case 3:
        if (moby_enters_behavior(self) != 0) {
            anim_speed = self->anim_speed;
            if (anim_speed <= 0.0f || anim_speed > 1.0f) self->anim_speed = 1.0f;
            moby_set_controller_speed_limits(self, (float)(g_snapper_turn_rate_a * 8) * PAL_ACCEL(PER_SEC_SQ(1)), g_snapper_speed_a * PAL_SPEED(PER_SEC(8)), PAL_SPEED(PER_SEC(DEG(360))), PAL_SPEED(PER_SEC(DEG(360))));
        }
        if (self->position[2] < g_snapper_min_value) goto b262;
        if (vars->reaction.velocity[2] > PAL_SPEED(PER_SEC(1))) {
            vars->reaction.velocity[2] = PAL_SPEED(PER_SEC(1));
            STUB_printf(g_str_snapper_debug_b);
        }
        hit_flags = moby_dispatch_action_by_kind(self, &vars->reaction.fade.timer);
        if (hit_flags & 1) {
            part_queue_moby_for_glow(self, 0, 0);
            SetDeathBits_pal(self, 0, 3);
        }
        attack_anim_frame = moby_get_anim_value(self);
        if (attack_anim_frame >= 13.0f && attack_anim_frame <= 14.0f && self->seq == self->next_seq
            && FastDiffRots(fast_arc_tan(vars->aim.position[0] - self->position[0], vars->aim.position[1] - self->position[1]), self->rot[2]) < DEG(110)
            && fast_vec_dist(self->position, vars->aim.position) < g_snapper_chase_distance) {
            if (self->seq == 4) {
                if (grulch_is_target_reachable(self) != 0) {
                    hit_info.source = self;
                    hit_info.flags = 0x10001;
                    hit_info.damage = vars->hit_damage;
                    hit_info.push.f[0] = FastCos(fast_arc_tan(vars->aim.position[0] - self->position[0], vars->aim.position[1] - self->position[1]));
                    hit_info.push.f[1] = FastSin(fast_arc_tan(vars->aim.position[0] - self->position[0], vars->aim.position[1] - self->position[1]));
                    hit_info.push.f[2] = 1.0f;
                    hit_info.push.f[3] = HIT_PUSH_MARK;
                    hit_info.strength = hit_info.has_push = 1;
                    hit_info.kind = 0;
                    hit_info.source_class = (u16)self->oclass;
                    damage_type = self->seq == 4 ? g_snapper_damage_type_bite : g_snapper_damage_type_move;
                    coll_test_hit_at_bone(g_snapper_hit_radius, vars->hit_damage, 1.0f, self, damage_type, 0x10001, 0, 1, 0);
                }
            }
        }
        if ((self->seq == 4 || self->next_seq == 4) && !(attack_anim_frame > 13.0f)) {
            moby_turn_toward_target_l01_pal(self, vars->aim.position);
        }
        if ((hit_flags & 2) && g_snapper_attack_hit_progress <= attack_anim_frame) moby_set_state(self, SNAPPER_BACKS_AWAY, 2);
        if (self->seq == 0xD && g_snapper_attack_end_progress <= attack_anim_frame) {
            if (self->next_seq != 4) anim_start_blended_pal(self, 4, 0, 8);
            g_hero.invulnerable_frames = 0;
        }
        break;
    }
    switch (self->state) {
    case SNAPPER_STANDS:
        if (moby_enters_state(self) != 0) {
            if (math_random_int_below(2) == 0) {
                if (self->next_seq != 2) anim_start_blended_pal(self, 2, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
            } else if (self->next_seq != 0xE) {
                anim_start_blended_pal(self, 0xE, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
            }
        }
        idle_anim_frame = moby_get_anim_value(self);
        if ((self->seq == 2 && (self->anim_flags & MOBY_ANIM_ENDED)) || (self->seq == 0xE && idle_anim_frame >= 20.0f)) {
            if (math_random_int_below(2) == 0) {
                if (self->next_seq != 2) anim_start_blended_pal(self, 2, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
            } else if (self->next_seq != 0xE) {
                anim_start_blended_pal(self, 0xE, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
            }
        }
        break;
    case SNAPPER_SWIMS:
        if (moby_enters_state(self) != 0) {
            attempts = 0;
            do {
                point_index = grulch_pick_random_path_point(self);
                qcopy(&target_point, self->position);
                qcopy(&probe_point, &g_paths_l17[vars->path]->points[point_index].x);
                target_point.f[2] = target_point.f[2] + 1.0f;
                probe_point.f[2] = target_point.f[2];
                if (CollLine(&target_point, &probe_point, 0, self, 0) != 0) {
                    if (!(vec_distance_xy(self->position, g_collision_hit_l17.point.i) < 2.0f)) {
                        qcopy(vars->goal, g_collision_hit_l17.point.i);
                        break;
                    }
                } else {
                    qcopy(vars->goal, &probe_point);
                    break;
                }
                attempts++;
            } while (attempts < 5);
            if (attempts != 5) {
                if (self->next_seq != 0xC) anim_start_blended_pal(self, 0xC, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
            } else {
                moby_set_state(self, SNAPPER_STANDS, -1);
                break;
            }
        }
        move_flags = moby_turn_toward_target_l01_pal(self, vars->goal);
        StepAngleTowardTarget(&self->rot[2], 0, fast_arc_tan(vars->goal[0] - self->position[0], vars->goal[1] - self->position[1]), PAL_SPEED(DEG_PER_SEC(150)));
        if (!(move_flags & 0x80) && vars->move.blocked_frames < 9 && !(move_flags & 0x10F)) {
        } else {
            moby_set_state(self, SNAPPER_STANDS, -1);
        }
        break;
    case SNAPPER_WAITS_FOR_SLOT:
        if (moby_enters_state(self) != 0) {
            if (((Moby *)(u8 *)g_moby_pool_start_l17[0])[vars->platform_index].oclass != MOBY_CLASS_FALLING_OBJECT) {
                if (self->next_seq != 1) anim_start_blended_pal(self, 1, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
                moby_set_controller_speed_limits(self, (float)g_snapper_turn_rate_a * PAL_ACCEL(PER_SEC_SQ(1)), g_snapper_speed_a * PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(DEG(360))), PAL_SPEED(PER_SEC(DEG(360))));
            } else {
                self->anim_speed = -1.0f;
                if (self->next_seq != 0xA) anim_start_blended_pal(self, 0xA, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
                moby_set_controller_speed_limits(self, (float)g_snapper_turn_rate_a * PAL_ACCEL(PER_SEC_SQ(1)), g_snapper_speed_a * PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(DEG(360))), PAL_SPEED(PER_SEC(DEG(360))));
            }
            self->position[2] = coll_probe_ground_height_below(self->position, 0, 3.0f);
            qcopy(vars->last_position, self->position);
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (self->seq == 1) {
                self->anim_speed = -1.0f;
                if (self->next_seq != 0xA) anim_start_blended_pal(self, 0xA, 0, 0x11);
                moby_turn_toward_target_l01_pal(self, self->position);
            } else {
                goto s6_159;
            }
        }
        if (self->seq == 1) {
            self->position[2] = coll_probe_ground_height_below(self->position, 0, 3.0f);
            break;
        }
s6_159:
        if (self->seq == 0xA) {
            (&target_point)->f[0] = FastCos(self->rot[2]) * 3.0f;
            (&target_point)->f[1] = FastSin(self->rot[2]) * 3.0f;
            (&target_point)->f[2] = 0.0f;
            FastVecAdd(&probe_point, self->position, (&target_point));
            self->position[2] = coll_probe_ground_height_below(self->position, 0, 0.5f);
            moby_turn_toward_target_l01_pal(self, &probe_point);
            if (!(vec_distance_xy(self->position, vars->last_position) > 4.9f)) {
            } else if (vars->is_awake == 0 || g_moby_group_lists_l17[self->group] == 0 || (self->anim_speed = 1.0f, ClaimNearestObjectSlot(self) != 0)) {
                moby_set_state(self, SNAPPER_CHASES, 2);
            } else {
                moby_set_state(self, 7, 6);
                if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
                if (self->next_seq != 3) anim_start_blended_pal(self, 3, 0, 0x11);
            }
        }
        break;
    case SNAPPER_CHASES:
        if (moby_enters_state(self) != 0) {
            if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
            if (self->next_seq != 0xA) anim_start_blended_pal(self, 0xA, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
            chase_scale = g_snapper_chase_scale;
            self->anim_speed = -chase_scale;
            moby_set_controller_speed_limits(self, (float)g_snapper_turn_rate_a * PAL_ACCEL(PER_SEC_SQ(1)), chase_scale * g_snapper_speed_a * PAL_SPEED(PER_SEC(1)), 0.06981318f, 0.06981318f);
        }
        if (self->seq == 0xA) {
            if (target_distance < g_snapper_attack_distance) {
                qcopy((&target_point), g_camera_l17.pos);
                if (vec_distance_xy((&target_point), self->position) < g_snapper_arrive_distance) {
                    if (vars->stuck_frames < PAL_FRAMES(g_snapper_timer_limit)) {
                        (&target_point)->f[2] = vars->aim.position[2];
                        FastVecSub((&target_point), vars->aim.position, (&target_point));
                        vec_scale_to_length((&target_point), (&target_point), 2.0f * g_snapper_arrive_distance);
                        FastVecAdd((&target_point), g_camera_l17.pos, (&target_point));
                        probe_point.q = *(VecQuad *)self->position;
                        path_clamp_move_to_area(&probe_point, (&target_point), (&target_point), vars->path, 3.0f);
                        fallback_distance = vec_distance_xy(self->position, (&target_point));
                        if (g_snapper_arrive_distance + 0.3f < fallback_distance) {
                            moby_turn_toward_target_l01_pal(self, (&target_point));
                            vars->stuck_frames = vars->stuck_frames + 1;
                            break;
                        }
                    }
                }
                if (vars->stuck_frames >= PAL_FRAMES(g_snapper_timer_limit)) {
                    STUB_printf(g_str_snapper_debug_c);
                }
                vars->stuck_frames = 0;
                moby_set_state(self, SNAPPER_BITES, -1);
                self->anim_speed = 1.0f;
                if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
                if (self->next_seq != math_random_int_below(2) + 4) anim_start_blended_pal(self, math_random_int_below(2) + 4, 2, 0x11);
            } else {
                ComputeRegionRouteHeading(self->position, vars->aim.position, &path_cost, vars->route_nodes, vars->route_start, &vars->route_node, &vars->route_next, 0.0f, 0.5f);
                moby_step_controller_pal(self, vars->aim.position, path_cost);
                StepAngleTowardTarget(&self->rot[2], 0, target_heading, 0.06981318f);
                if (vars->move.blocked_frames >= 0x33) {
                    vars->bite_delay = PAL_FRAMES(g_snapper_int_param_a);
                    moby_set_state(self, SNAPPER_PAUSES, -1);
                    self->anim_speed = 1.0f;
                    if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
                    if (self->next_seq != 2) anim_start_blended_pal(self, 2, 0, 0x11);
                }
            }
        }
        break;
    case SNAPPER_NOTICES:
        if (moby_enters_state(self) != 0 && self->next_seq != 1) anim_start_blended_pal(self, 1, 0, 0x11);
        StepAngleTowardTarget(&self->rot[2], 0, fast_arc_tan(vars->aim.position[0] - self->position[0], vars->aim.position[1] - self->position[1]), PAL_SPEED(PER_SEC(DEG(360))));
        if (self->anim_flags & MOBY_ANIM_ENDED) moby_set_state(self, SNAPPER_CHASES, -1);
        break;
    case SNAPPER_BITES:
        StepAngleTowardTarget(&self->rot[2], 0, target_heading, 0.06981318f);
        bite_anim_frame = moby_get_anim_value(self);
        if (bite_anim_frame >= 13.0f && bite_anim_frame <= 14.0f && self->seq == self->next_seq
            && FastDiffRots(fast_arc_tan(vars->aim.position[0] - self->position[0], vars->aim.position[1] - self->position[1]), self->rot[2]) < DEG(110)
            && fast_vec_dist(self->position, vars->aim.position) < g_snapper_chase_distance
            && grulch_is_target_reachable(self) != 0) {
            hit_info.source = self;
            hit_info.flags = 0x10001;
            hit_info.damage = vars->hit_damage;
            hit_info.push.f[0] = FastCos(fast_arc_tan(vars->aim.position[0] - self->position[0], vars->aim.position[1] - self->position[1]));
            hit_info.push.f[1] = FastSin(fast_arc_tan(vars->aim.position[0] - self->position[0], vars->aim.position[1] - self->position[1]));
            hit_info.push.f[2] = 1.0f;
            hit_info.push.f[3] = HIT_PUSH_MARK;
            hit_info.strength = hit_info.has_push = 1;
            hit_info.kind = 0;
            hit_info.source_class = (u16)self->oclass;
            damage_type = self->seq == 4 ? g_snapper_damage_type_bite : g_snapper_damage_type_move;
            coll_test_hit_at_bone(g_snapper_hit_radius, vars->hit_damage, 1.0f, self, damage_type, 0x10001, 0, 1, 0);
        }
        if ((u32)(self->seq - 4) < 2 && g_snapper_bite_end_progress <= bite_anim_frame) moby_set_state(self, SNAPPER_BACKS_AWAY, -1);
        break;
    case SNAPPER_PAUSES:
        if (fast_dec_word_timer(&vars->bite_delay) != 0) {
            moby_set_state(self, SNAPPER_BITES, -1);
            if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
            if (self->next_seq != math_random_int_below(2) + 4) anim_start_blended_pal(self, math_random_int_below(2) + 4, 0, 0x11);
        }
        break;
    case SNAPPER_BACKS_AWAY:
        if (moby_enters_state(self) != 0) {
            retreat_heading = FastAddRotations(self->rot[2], DEG(180));
            (&target_point)->f[0] = FastCos(retreat_heading) * g_snapper_turn_radius;
            (&target_point)->f[1] = FastSin(retreat_heading) * g_snapper_turn_radius;
            (&target_point)->f[2] = 0.0f;
            FastVecAdd((&target_point), (&target_point), self->position);
            probe_point.q = *(VecQuad *)self->position;
            path_clamp_move_to_area(&probe_point, (&target_point), (&target_point), vars->path, 3.0f);
            if (fast_vec_dist(self->position, (&target_point)) < g_snapper_turn_radius * 0.5f) {
                coll_find_clear_side_point(self->position, vars->aim.position, (&target_point), vars->path, g_snapper_side_point_dist, 1.0f);
            }
            qcopy(&probe_point, self->position);
            probe_point.f[2] += 0.5f;
            qcopy(&probe_end, (&target_point));
            probe_end.f[2] += 0.5f;
            if (CollLine(&probe_point, &probe_end, 2, 0, 0) != 0) qcopy((&target_point), g_collision_hit_l17.point.i);
            qcopy(vars->goal, (&target_point));
            if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
            if (self->next_seq != 0xA) anim_start_blended_pal(self, 0xA, 0, PAL_FRAMES(g_snapper_anim_blend_frames));
            moby_set_controller_speed_limits(self, (float)g_snapper_turn_rate_b * PAL_ACCEL(PER_SEC_SQ(1)), g_snapper_speed_b * PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(DEG(360))), PAL_SPEED(PER_SEC(DEG(360))));
            vars->attack_delay = PAL_FRAMES(g_snapper_int_param_b);
            grulch_release_slot(self);
            self->anim_speed = g_snapper_chase_scale;
        }
        near_ground = 0;
        retreat_move_flags = moby_turn_toward_target_l01_pal(self, vars->goal);
        moby_transform_joint_to_world(self, 3, (&target_point));
        if (coll_probe_ground_height_below((&target_point), 0, 0.5f) < 10.0f) near_ground = 1;
        if (!(retreat_move_flags & 0x80) && vars->move.blocked_frames < 8 && !(retreat_move_flags & 0xF) && near_ground != 1) {
        } else {
            self->anim_speed = 1.0f;
            if (target_distance < g_snapper_attack_distance + g_snapper_attack_margin) {
                moby_set_state(self, SNAPPER_BITES, -1);
                if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
                if (self->next_seq != math_random_int_below(2) + 4) anim_start_blended_pal(self, math_random_int_below(2) + 4, 0, 0x11);
            } else {
                moby_set_state(self, 7, 6);
                if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
                if (self->next_seq != 3) anim_start_blended_pal(self, 3, 0, 0x11);
            }
        }
        if (fast_dec_word_timer(&vars->attack_delay) != 0 && target_distance < g_snapper_attack_distance) {
            moby_set_state(self, SNAPPER_BITES, -1);
            self->anim_speed = 1.0f;
            if (self->next_seq != self->seq) STUB_printf(g_str_snapper_state_change, self->seq, self->uid);
            if (self->next_seq != math_random_int_below(2) + 4) anim_start_blended_pal(self, math_random_int_below(2) + 4, 0, 0x11);
        }
        StepAngleTowardTarget(&self->rot[2], 0, target_heading, 0.06981318f);
        break;
    case SNAPPER_FALLS:
        if (moby_enters_state(self) != 0 && self->next_seq != 7) anim_start_blended_pal(self, 7, 0, 0x11);
        qcopy((&target_point), self->position);
        height = self->position[2] - 0.060000002f;
        (&target_point)->f[2] = 70.0f;
        self->position[2] = height;
        if (height < 70.0f) {
b262:
            SetDeathBits_pal(self, 0, 3);
            DeleteMoby(self);
            return;
        }
        break;
    }
    moby_transform_joint_to_world(self, g_snapper_joint_index[0], (&target_point));
    if (coll_probe_ground_height_below((&target_point), 0, 1.0f) < 20.0f && self->behavior != 3 && self->state != SNAPPER_FALLS) {
        if (self->state == SNAPPER_BACKS_AWAY || self->state == SNAPPER_CHASES) moby_set_state(self, SNAPPER_FALLS, 7);
    }
}
