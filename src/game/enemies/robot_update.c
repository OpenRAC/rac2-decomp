#include "common.h"
#include "structs/impact.h"
#include "structs/path.h"
#include "units.h"
#include "enums/game_mode.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/moby.h"

extern f32 ApproachValue(void *value, float target, float step);
extern float FastDiffRots(float, float);
extern void euler_rotation_basis(void *, void *);
extern int fast_dec_word_timer(void *);
extern float math_step_value_toward_target(void *value, void *velocity, float target, float step, float acceleration,
    float maximum);
/* robot_update: boot + 6 levels (00, 02, 07, 11, 14, 26).
 * g_current_game_mode is reached through the assembler's address macro (MACRO_ADDR): the entry read
 * at the join expands to lui/lw in flow, and reorg's copy of it in the state-2 branch's delay
 * slot is the $gp form.  SpawnExplosion returns a pointer (void *).
 */
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/robot.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_current_game_mode MACRO_ADDR;
extern LevelPath *g_paths[];
extern char g_str_robot_debug[];

extern int group_enemy_init_update(char *);
extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);
extern int coll_sweep_from_object(char *, char *, float, int, float, float, int, int, int);
extern void part_spawn_explosion_with_sparks(char *, char *, int, float, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern void STUB_printf(const char *, ...);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern void gfx_register_world_draw_callback(void (*)(char *), char *);
extern void enemy_record_position_trail(char *);
extern void robot_draw_trails(char *);
extern void group_enemy_update_turn_joints(char *);

/* Updates a robot enemy of moby class 2827: chooses what it does from its state, chases and attacks the player, and blows up when destroyed. */
void robot_update(Moby *self)
{
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    RobotVars *vars = self->pvars;

    if (group_enemy_init_update(self) != 0) {
        DeleteMoby(self);
        return;
    }

    if (self->state != ROBOT_CHASES && self->behavior != ROBOT_WAITS_TO_DROP)
        moby_step_at_own_position_factor(self, self->rot[2]);

    if (g_current_game_mode == GAME_MODE_CUTSCENE) {
        self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        self->flags &= ~MOBY_IS_TARGET;
        self->collision = 0;
        if (vars->blades[0] != 0 && vars->blades[1] != 0) {
            vars->blades[1]->flags |= 0x41;
            vars->blades[1]->flags &= ~0x1000;
            vars->blades[1]->collision = 0;
            vars->blades[0]->flags |= 0x41;
            vars->blades[0]->flags &= ~0x1000;
            vars->blades[0]->collision = 0;
        }
        return;
    }

    self->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    self->flags |= MOBY_IS_TARGET;
    self->collision = self->pclass->collision;
    if (vars->blades[0] != 0 && vars->blades[1] != 0) {
        vars->blades[1]->flags &= ~0x41;
        vars->blades[1]->flags |= 0x1000;
        vars->blades[1]->collision = vars->blades[1]->pclass->collision;
        vars->blades[0]->flags &= ~0x41;
        vars->blades[0]->flags |= 0x1000;
        vars->blades[0]->collision = vars->blades[0]->pclass->collision;
    }

    switch (self->behavior) {
    case ROBOT_IS_CALM:
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if (vars->target_near == 1 && vars->may_fight != 0 && g_current_game_mode != GAME_MODE_CUTSCENE) {
            if (fast_dec_word_timer(&vars->start_delay) != 0) {
                moby_set_state(self, ROBOT_NOTICES, ROBOT_FIGHTS);
                if (self->seq == 0) {
                    if (self->next_seq != 1)
                        anim_start_blended(self, 1, 0, 4);
                } else if (self->next_seq != 5) {
                    int a = math_random_int_below(2);
                    anim_start_blended(self, 5, a, math_random_int_range(10, 20));
                }
                if (vars->drop_point != -1) {
                    moby_set_state(self, ROBOT_FLIES_TO_POINT, ROBOT_COMES);
                    if (self->next_seq != 0x1A)
                        anim_start_blended(self, 0x1A, 0, 4);
                }
            }
        } else if (vec_distance_xy(self->position, vars->aim.moby->position) <= 3.4f) {
            moby_set_state(self, ROBOT_NOTICES, ROBOT_FIGHTS);
            if (self->seq == 0) {
                if (self->next_seq != 1)
                    anim_start_blended(self, 1, 0, 4);
            } else if (self->next_seq != 5) {
                int a = math_random_int_below(2);
                anim_start_blended(self, 5, a, math_random_int_range(10, 20));
            }
            vars->may_fight = 1;
        } else if (vars->alarmed != 0 && vars->may_fight != 0) {
            moby_set_state(self, ROBOT_SEARCHES, ROBOT_IS_ALERT);
            vars->alarmed = 0;
            if (vars->alert_timer < 300)
                vars->alert_timer = math_random_int_range(480, 600);
        }
        break;
    case ROBOT_WAITS_TO_DROP: {
        Impact *hit;
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        self->collision = 0;
        if (vars->target_near == 1 && vars->may_fight != 0 && vars->falling == 0) {
            if (fast_dec_word_timer(&vars->start_delay) != 0) {
                moby_set_state(self, ROBOT_STARTS_FALL, -1);
                if (self->next_seq != 0x19)
                    anim_start_blended(self, 0x19, 0, 4);
                vars->falling = 1;
            }
        } else if (vars->alarmed != 0 && vars->may_fight != 0 && vars->falling == 0) {
            vars->alarmed = 0;
            moby_set_state(self, ROBOT_STARTS_FALL, -1);
            if (self->next_seq != 0x19)
                anim_start_blended(self, 0x19, 0, 4);
            vars->falling = 1;
        }
        hit = moby_get_hit(vars->hit_box, 0x10000, 0);
        if ((Moby *)hit != 0 && vars->info.hit_timer <= 0) {
            vars->info.health -= hit->damage;
            vars->hit_box->hit_slot = 0xFF;
            vars->info.hit_timer = 0xF;
            if (vars->falling == 0) {
                moby_set_state(self, ROBOT_STARTS_FALL, -1);
                if (self->next_seq != 0x19)
                    anim_start_blended(self, 0x19, 0, 4);
                vars->falling = 1;
            }
            if (vars->info.health <= 0.0f)
                moby_set_state(self, ROBOT_KNOCKED, ROBOT_IS_HIT);
        }
        qcopy(vars->hit_box->position, self->position);
        break;
    }
    case ROBOT_IS_ALERT:
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if ((vars->target_near == 1 || vars->target_far == 1) && vars->may_fight != 0
            && g_hero.motion.pos[2] - self->position[2] < 3.25f) {
            moby_set_state(self, ROBOT_NOTICES, ROBOT_FIGHTS);
            if (self->seq == 0) {
                if (self->next_seq != 1)
                    anim_start_blended(self, 1, 0, 4);
            } else if (self->next_seq != 5) {
                int a = math_random_int_below(2);
                anim_start_blended(self, 5, a, math_random_int_range(10, 20));
            }
        } else if (vars->alert_timer == 0) {
            moby_set_state(self, ROBOT_STROLLS, ROBOT_IS_CALM);
            if (self->next_seq != 4)
                anim_start_blended(self, 4, 0, 0xA);
        }
        break;
    case ROBOT_FIGHTS:
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if ((vars->target_near != 1 && vars->target_far != 1)
            || vars->aim.position[2] - self->position[2] >= 3.25f) {
            if (self->state != ROBOT_STARTS_FALL) if (self->state != ROBOT_FALLS) {
                moby_set_state(self, ROBOT_SEARCHES, ROBOT_IS_ALERT);
                if (self->next_seq != 7) {
                    int a = math_random_int_below(2);
                    anim_start_blended(self, 7, a, math_random_int_range(10, 20));
                }
                vars->alert_timer = math_random_int_range(580, 600);
            }
        }
        break;
    case ROBOT_IS_HIT: {
        int flags = moby_dispatch_action_by_kind(self, &vars->reaction);
        if ((flags & 1) || (vars->info.health <= 0.0f && vars->falls_away == 0)) {
            Moby *child;
            PlayMobySound(0xD, 0, self);
            group_destroy_attached_parts(self, vars->blades);
            child = vars->hit_box;
            if (child != 0 && child->oclass == 0xAB7 /* moby class 2743 */)
                DeleteMoby(child);
            *(VecQuad *)v = 0;
            v[2] = 0.75f;
            matrix_mul_vec3(v, v, self->rot_rows);
            FastVecAdd(v, v, self->position);
            SpawnExplosion(v, 0.5f, 0, 5, 5, 5, 0, 0, 0, 1, 0, 0, 0, 20.0f);


            vec_scale_to_length(w, vars->reaction.velocity, PER_SEC(3));
            part_spawn_masked_debris(self, 0x3F8, w, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);

            SetDeathBits(self, 0, 3);
            DeleteMoby(self);
            return;
        }
        if (flags & 2) {
            if (vars->target_near == 1 || vars->target_far == 1) {
                moby_set_state(self, ROBOT_CHASES, ROBOT_FIGHTS);
                if (self->next_seq != 0xB)
                    anim_start_blended(self, 0xB, 0, 0xA);
            } else {
                moby_set_state(self, ROBOT_SEARCHES, ROBOT_IS_ALERT);
                if (self->next_seq != 7)
                    anim_start_blended(self, 7, 0, 0xA);
                vars->alert_timer = math_random_int_range(580, 600);
            }
            if (vars->may_fight != 1)
                vars->may_fight = 1;
        }
        if (vars->falls_away != 0)
            coll_sweep_from_object(self, self->position, 0.9f, 0x10000, 0.1f, 1.0f, 0, 1, 0);
        break;
    }
    case ROBOT_FALLS_AWAY:
        moby_dispatch_action_by_kind(self, &vars->reaction);
        if ((self->anim_flags & MOBY_ANIM_ENDED) || self->position[2] < 100.0f) {
            group_destroy_attached_parts(self, vars->blades);
            part_spawn_explosion_with_sparks(self, self->position, -1, 0.5f, 13.0f);
            SetDeathBits(self, 0, 3);
            DeleteMoby(self);
            return;
        }
        v[0] = 0.0f;
        v[1] = -0.4f;
        v[2] = 0.0f;
        FastVecAdd(self->position, self->position, v);
        break;
    }

    switch (self->state) {
    case ROBOT_STANDS:
        if (vars->walks_in_place != 0)
            moby_step_at_own_position(self);
        break;
    case ROBOT_STROLLS: {
        int anim;
        fast_dec_word_timer(&vars->stroll_timer);
        anim = self->next_seq;
        if (anim != 8 && anim != 2 && anim != 4 && anim != 8)
            anim_start_blended(self, 8, 0, 0xE);
        if (vars->stroll_timer > 20)
            ApproachValue(&vars->wander.speed, PER_SEC(3), PER_SEC_SQ(3));
        else
            ApproachValue(&vars->wander.speed, 0.0f, PER_SEC_SQ(3));
        anim = self->next_seq;
        if (anim == 8) {
            if (vars->stroll_timer == 0) {
                anim_start_blended(self, 4, 0, 0xC);
                if (math_random_int_below(3) == 1 && self->next_seq != 2)
                    anim_start_blended(self, 2, 0, 0xC);
            }
            moby_wander_around_home_point(self, &vars->wander, 0.35f, 0.25f);
        } else if (anim == 2 || anim == 4) {
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                vars->stroll_timer = math_random_int_range(120, 700);
                if (self->next_seq != 8)
                    anim_start_blended(self, 8, 0, 0xC);
            }
        }
        break;
    }
    case ROBOT_HANGS:
        moby_wobble(self, vars->sway_phase, &vars->sway_phase[1], DEG(4), PER_SEC(DEG(180)), PER_SEC(DEG(45)));
        break;
    case ROBOT_STARTS_FALL: {
        VoicePoolRow *slot = VOICE_ROW(vars->fall_sound);
        float height;
        float y;
        if ((char *)slot->voice.moby != self || slot->voice.state == VOICE_FREE)
            vars->fall_sound = PlayMobySound(0xB, 4, self);
        vars->fall_frames += 1;
        moby_turn_toward_position(self, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&self->rot[1], 0.0f, &vars->level_velocity, PER_SEC(1), 0.0f, PER_SEC(4));
        math_spring_float_to_goal(self->rot, 0.0f, &vars->level_velocity, PER_SEC(1), 0.0f, PER_SEC(4));
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        y = self->position[2];
        if (y - height > 0.05f) {
            self->position[2] = y - height * 0.00025f;
        } else {
            int index = vars->fall_sound;
            if (index != -1) {
                VoicePoolRow *other = VOICE_ROW(index);
                if ((char *)other->voice.moby == self && other->voice.state != VOICE_FREE)
                    snd_stop_voice(index);
            }
            vars->fall_sound = -1;
            moby_set_state(self, ROBOT_LANDS, -1);
            if (self->next_seq != 0xF)
                anim_start_blended(self, 0xF, 0, 3);
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, ROBOT_FALLS, -1);
            if (self->next_seq != 0x1A)
                anim_start_blended(self, 0x1A, 0, 0xF);
        }
        break;
    }
    case ROBOT_FALLS: {
        float height;
        float above;
        vars->fall_frames += 1;
        moby_turn_toward_position(self, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&self->rot[1], 0.0f, &vars->level_velocity, PER_SEC(1), 0.0f, PER_SEC(4));
        math_spring_float_to_goal(self->rot, 0.0f, &vars->level_velocity, PER_SEC(1), 0.0f, PER_SEC(4));
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        above = self->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&self->position[2], &vars->fall_velocity, height, PER_SEC(1), PER_SEC(9.8f), PER_SEC(10));
        } else {
            int index = vars->fall_sound;
            Moby *child;
            if (index != -1) {
                VoicePoolRow *slot = VOICE_ROW(index);
                if ((char *)slot->voice.moby == self && slot->voice.state != VOICE_FREE)
                    snd_stop_voice(index);
            }
            vars->fall_sound = -1;
            STUB_printf(g_str_robot_debug, vars->fall_frames);
            moby_set_state(self, ROBOT_LANDS, -1);
            if (self->next_seq != 0xF)
                anim_start_blended(self, 0xF, 0, 3);
            self->collision = self->pclass->collision;
            child = vars->hit_box;
            if (child->oclass == 0xAB7 /* moby class 2743 */)
                DeleteMoby(child);
            vars->info.aim_height = 0.5f;
            self->flags |= MOBY_IS_TARGET;
        }
        break;
    }
    case 6:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, ROBOT_SLOWS, -1);
            if (self->next_seq != 0xE)
                anim_start_blended(self, 0xE, 0, 0xF);
        }
        break;
    case ROBOT_SLOWS: {
        float height;
        float above;
        math_spring_float_to_goal(&self->rot[1], 0.0f, &vars->level_velocity, PER_SEC(1), 0.0f, PER_SEC(4));
        euler_rotation_basis(self->rot_rows, self->rot);
        moby_turn_toward_position(self, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        above = self->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&self->position[2], &vars->fall_velocity, height, PER_SEC(1.5f), PER_SEC(9.8f), 0.25f);
        } else {
            moby_set_state(self, ROBOT_LANDS, -1);
            if (self->next_seq != 0xF)
                anim_start_blended(self, 0xF, 0, 3);
        }
        break;
    }
    case ROBOT_LANDS:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, ROBOT_CHASES, ROBOT_FIGHTS);
            if (self->next_seq != 8)
                anim_start_blended(self, 8, 0, 0xF);
            self->collision = self->pclass->collision;
            self->position[2] = coll_probe_ground_height_below(self->position, 0, 0.5f);
        }
        break;
    case ROBOT_SEARCHES: {
        u8 anim;
        fast_dec_word_timer(&vars->stroll_timer);
        anim = self->next_seq;
        if (anim != 0xB && anim != 6 && anim != 7 && anim != 0xB)
            anim_start_blended(self, 0xB, 0, 0xE);
        if (vars->stroll_timer > 20)
            ApproachValue(&vars->wander.speed, PER_SEC(6), PER_SEC_SQ(6));
        else
            ApproachValue(&vars->wander.speed, 0.0f, PER_SEC_SQ(6));
        if (self->next_seq == 0xB) {
            if (vars->stroll_timer == 0) {
                anim_start_blended(self, 6, 0, 0xC);
                if (math_random_int_below(3) == 1 && self->next_seq != 7)
                    anim_start_blended(self, 7, 0, 0xC);
            }
            moby_wander_around_home_point(self, &vars->wander, 0.35f, 0.25f);
        } else if (self->next_seq == 6 || self->next_seq == 7) {
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                vars->stroll_timer = math_random_int_range(120, 200);
                if (self->next_seq != 0xB)
                    anim_start_blended(self, 0xB, 0, 0xC);
            }
        }
        break;
    }
    case ROBOT_FLIES_TO_POINT:
        qcopy(v, vars->drop_position);
        v[2] -= 3.0f;
        FastVecSub(w, v, self->position);
        self->rot[2] = fast_arc_tan(w[0], w[1]);
        self->rot[1] = fast_arc_tan(vec_length_xy(w), w[2]);
        euler_rotation_basis(self->rot_rows, self->rot);
        vec_spring_to_target(self->position, v, &vars->fall_velocity, PER_SEC(1), 0.0f, PER_SEC(20));
        if (fast_vec_dist(self->position, v) < 0.4f) {
            if (self->next_seq != 0xE)
                anim_start_blended(self, 0xE, 0, 0xA);
            moby_set_state(self, ROBOT_SLOWS, -1);
        }
        break;
    case ROBOT_NOTICES:
        moby_step_at_own_position(self);
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(self, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            moby_set_state(self, ROBOT_CHASES, -1);
            if (self->next_seq != 0xB)
                anim_start_blended(self, 0xB, 0, 0xF);
        }
        break;
    case ROBOT_CHASES:
        if (vars->path != -1) {
            if (path_follow_nodes(self, (u32)g_paths[vars->path]) != 0
                || vec_distance_xy(self->position, vars->aim.moby->position) <= 3.4f)
                vars->path = -1;
        } else if (vec_distance_xy(self->position, vars->aim.moby->position) < 2.8f
                   && FastDiffRots(self->rot[2],
                                    fast_arc_tan(vars->aim.position[0] - self->position[0],
                                                  vars->aim.position[1] - self->position[1])) < DEG(12)) {
            moby_set_state(self, ROBOT_ATTACKS, -1);
            if (self->next_seq != 0x1B)
                anim_start_blended(self, 0x1B, 0, 6);
            if (math_random_int_below(2) == 1) {
                if (self->next_seq != 0x10)
                    anim_start_blended(self, 0x10, 0, 6);
            }
            vars->trail_count = 0;
        } else if (vec_distance_xy(self->position, vars->aim.moby->position) > 2.8f) {
            moby_turn_toward_target_and_step(self, vars->aim.position, vars->approach_angle);
        } else {
            Moby *target = vars->aim.moby;
            moby_step_controller(self, self->position,
                          fast_arc_tan(target->position[0] - self->position[0],
                                        target->position[1] - self->position[1]));
        }
        if (vec_distance_xy(self->position, vars->aim.moby->position) > 5.0f && self->seq == 8) {
            if (self->next_seq != 0xB)
                anim_start_blended(self, 0xB, 0, 4);
            moby_set_controller_speed_limits(self, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        }
        break;
    case ROBOT_ATTACKS: {
        float frame;
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            vars->blade_speed = 8.0f;
            if (g_hero.damage_source_moby == self) {
                moby_set_state(self, ROBOT_ENDS_ATTACK, -1);
                if (self->next_seq != 0x11)
                    anim_start_blended(self, 0x11, 0, 7);
            } else if (vec_distance_xy(self->position, vars->aim.moby->position) > 4.0f) {
                moby_set_controller_speed_limits(self, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 0xB)
                    anim_start_blended(self, 0xB, 0, 0xA);
            } else {
                moby_set_controller_speed_limits(self, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 8)
                    anim_start_blended(self, 8, 0, 0xA);
            }
        }
        moby_step_at_own_position(self);
        frame = moby_get_anim_value(self);
        if (self->seq == 0x1B || self->seq == 0x10) {
            if (frame >= 19.0f && frame <= 25.0f) {
                coll_test_hit_at_bone(self, 0, 0.35f, vars->blade_damage, 1, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(self, 1, 0.15f, vars->blade_damage, 1, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(self, 2, 0.15f, vars->blade_damage, 1, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(self, 9, 0.35f, vars->blade_damage, 1, 1.0f, 0, 1, 0);
            }
        }
        if ((self->seq == 0x1B || self->seq == 0x10) && frame >= 17.0f && frame <= 25.0f) {
            gfx_register_world_draw_callback(robot_draw_trails, self);
            enemy_record_position_trail(self);
            vars->blade_speed = 25.0f;
        }
        break;
    }
    case ROBOT_ENDS_ATTACK: {
        float frame;
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(self->position, vars->aim.moby->position) > 4.0f) {
                moby_set_controller_speed_limits(self, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 0xB)
                    anim_start_blended(self, 0xB, 0, 0xA);
            } else {
                moby_set_controller_speed_limits(self, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 8)
                    anim_start_blended(self, 8, 0, 0xA);
            }
        }
        moby_step_at_own_position(self);
        frame = moby_get_anim_value(self);
        if (self->seq == 0x11 && (frame <= 5.0f || (frame >= 12.0f && frame <= 15.0f)))
            vars->blades_stop = 1;
        else
            vars->blades_stop = 0;
        break;
    }
    }
    group_enemy_update_turn_joints(self);
}
