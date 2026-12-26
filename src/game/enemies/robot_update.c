#include "names.h"
/* func_00322CC0: boot + 6 levels (00, 02, 07, 11, 14, 26).
 * D_001A8BB0 is reached through the assembler's address macro (MACRO_ADDR): the entry read
 * at the join expands to lui/lw in flow, and reorg's copy of it in the state-2 branch's delay
 * slot is the $gp form.  func_0032C700 returns a pointer (void *).
 */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/robot.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern int g_current_game_mode MACRO_ADDR;
extern SoundVoices g_sound_state;
extern u32 g_path_table[];
extern char g_str_robot_debug[];

extern int group_enemy_init_update(char *);
extern void DeleteMoby(void *);
extern int moby_step_at_own_position_factor(char *object, float factor);
extern int flag_set_second_pending(char *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int fast_dec_word_timer(void *);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float vec_distance_xy(void *, void *);
extern void *moby_get_hit(void *, u32, s32);
extern int moby_dispatch_action_by_kind(char *, char *);
extern int PlayMobySound(int, int, char *);
extern void group_destroy_attached_parts(char *, char *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void vec_scale_to_length(void *, void *, float);
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);
extern void SetDeathBits(char *, int, int);
extern int coll_sweep_from_object(char *, char *, int, int, int, int, float, float, float);
extern void part_spawn_explosion_with_sparks(char *, char *, float, float, int);
extern int moby_step_at_own_position(char *);
extern float ApproachValue(void *, float, float);
extern void moby_wander_around_home_point(char *, char *, float, float);
extern void moby_scale_owner_words_by_angles(char *, char *, char *, float, float, float);
extern float moby_turn_toward_position(char *, char *, char *, float, float, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern void snd_stop_voice(s32);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void STUB_printf(const char *, ...);
extern void euler_rotation_basis(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float vec_length_xy(void *);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern float fast_vec_dist(void *, void *);
extern int path_follow_nodes(char *, u32);
extern float FastDiffRots(float, float);
extern int moby_turn_toward_target_and_step(char *, void *, float);
extern int moby_step_controller(char *, void *, float);
extern float moby_get_anim_value(char *);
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

    if (g_current_game_mode == 2) {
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
            moby_set_controller_speed_limits(self, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
        if (vars->target_near == 1 && vars->may_fight != 0 && g_current_game_mode != 2) {
            if (fast_dec_word_timer((u8 *)vars + 0x2D0) != 0) {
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
        char *hit;
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
        self->collision = 0;
        if (vars->target_near == 1 && vars->may_fight != 0 && vars->falling == 0) {
            if (fast_dec_word_timer((u8 *)vars + 0x2D0) != 0) {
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
        if (hit != 0 && vars->info.hit_timer <= 0) {
            vars->info.health -= *(float *)(hit + 0x2C);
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
            moby_set_controller_speed_limits(self, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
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
            moby_set_controller_speed_limits(self, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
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
            SpawnExplosion(v, 0, 5, 5, 5, 0, 0, 0, 0.5f, 20.0f, 1, 0, 0, 0);




            vec_scale_to_length(w, vars->reaction.velocity, 0.050000004f);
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
            coll_sweep_from_object(self, self->position, 0x10000, 0, 1, 0, 0.9f, 0.1f, 1.0f);
        break;
    }
    case ROBOT_FALLS_AWAY:
        moby_dispatch_action_by_kind(self, &vars->reaction);
        if ((self->anim_flags & MOBY_ANIM_ENDED) || self->position[2] < 100.0f) {
            group_destroy_attached_parts(self, vars->blades);
            part_spawn_explosion_with_sparks(self, self->position, 0.5f, 13.0f, -1);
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
            ApproachValue(&vars->wander.speed, 0.050000004f, 0.00083333335f);
        else
            ApproachValue(&vars->wander.speed, 0.0f, 0.00083333335f);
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
        moby_scale_owner_words_by_angles(self, vars->sway_phase, &vars->sway_phase[1], 0.06981318f, 0.052359886f, 0.013089972f);
        break;
    case ROBOT_STARTS_FALL: {
        VoicePoolRow *slot = VOICE_ROW(vars->fall_sound);
        float height;
        float y;
        if ((char *)slot->voice.moby != self || slot->voice.state == VOICE_FREE)
            vars->fall_sound = PlayMobySound(0xB, 4, self);
        vars->fall_frames += 1;
        moby_turn_toward_position(self, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&self->rot[1], 0.0f, &vars->level_velocity, 0.016666668f, 0.0f, 0.06666667f);
        math_spring_float_to_goal(self->rot, 0.0f, &vars->level_velocity, 0.016666668f, 0.0f, 0.06666667f);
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
        math_spring_float_to_goal(&self->rot[1], 0.0f, &vars->level_velocity, 0.016666668f, 0.0f, 0.06666667f);
        math_spring_float_to_goal(self->rot, 0.0f, &vars->level_velocity, 0.016666668f, 0.0f, 0.06666667f);
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        above = self->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&self->position[2], &vars->fall_velocity, height, 0.016666668f, 0.16333334f, 0.16666667f);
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
        math_spring_float_to_goal(&self->rot[1], 0.0f, &vars->level_velocity, 0.016666668f, 0.0f, 0.06666667f);
        euler_rotation_basis(self->rot_rows, self->rot);
        moby_turn_toward_position(self, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        above = self->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&self->position[2], &vars->fall_velocity, height, 0.025000002f, 0.16333334f, 0.25f);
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
            ApproachValue(&vars->wander.speed, 0.10000001f, 0.0016666667f);
        else
            ApproachValue(&vars->wander.speed, 0.0f, 0.0016666667f);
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
        vec_spring_to_target(self->position, v, &vars->fall_velocity, 0.016666668f, 0.0f, 0.33333334f);
        if (fast_vec_dist(self->position, v) < 0.4f) {
            if (self->next_seq != 0xE)
                anim_start_blended(self, 0xE, 0, 0xA);
            moby_set_state(self, ROBOT_SLOWS, -1);
        }
        break;
    case ROBOT_NOTICES:
        moby_step_at_own_position(self);
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(self, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            moby_set_state(self, ROBOT_CHASES, -1);
            if (self->next_seq != 0xB)
                anim_start_blended(self, 0xB, 0, 0xF);
        }
        break;
    case ROBOT_CHASES:
        if (vars->path != -1) {
            if (path_follow_nodes(self, g_path_table[vars->path]) != 0
                || vec_distance_xy(self->position, vars->aim.moby->position) <= 3.4f)
                vars->path = -1;
        } else if (vec_distance_xy(self->position, vars->aim.moby->position) < 2.8f
                   && FastDiffRots(self->rot[2],
                                    fast_arc_tan(vars->aim.position[0] - self->position[0],
                                                  vars->aim.position[1] - self->position[1])) < 0.20943953f) {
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
            char *target = vars->aim.moby;
            moby_step_controller(self, self->position,
                          fast_arc_tan(*(float *)(target + 0x10) - self->position[0],
                                        *(float *)(target + 0x14) - self->position[1]));
        }
        if (vec_distance_xy(self->position, vars->aim.moby->position) > 5.0f && self->seq == 8) {
            if (self->next_seq != 0xB)
                anim_start_blended(self, 0xB, 0, 4);
            moby_set_controller_speed_limits(self, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
        }
        break;
    case ROBOT_ATTACKS: {
        float frame;
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            *(float *)((u8 *)vars + 0x2E8) = 8.0f;
            if (g_hero.damage_source_moby == self) {
                moby_set_state(self, ROBOT_ENDS_ATTACK, -1);
                if (self->next_seq != 0x11)
                    anim_start_blended(self, 0x11, 0, 7);
            } else if (vec_distance_xy(self->position, vars->aim.moby->position) > 4.0f) {
                moby_set_controller_speed_limits(self, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 0xB)
                    anim_start_blended(self, 0xB, 0, 0xA);
            } else {
                moby_set_controller_speed_limits(self, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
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
                moby_set_controller_speed_limits(self, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 0xB)
                    anim_start_blended(self, 0xB, 0, 0xA);
            } else {
                moby_set_controller_speed_limits(self, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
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
