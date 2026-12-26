#include "names.h"
/* func_00320550 (boot; 4,424 bytes, entry 0x3205A0): family F28, the same body as func_L00_003D54B0 (L00, L07),
 * written from func_00322CC0 (src/game/enemies/robot_update.c).
 * D_001A8BB0's slot is reached through the address macro (MACRO_ADDR): lui/lw in flow,
 * $gp in delay slots.  The func_00322690 table is an sda incomplete array.
 * func_0032C700 returns a pointer: a value-returning call sets $v0, which gives sched2
 * retail's `li.s $f12; li $v0,1; li.s $f13` before it.
 */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/robot.h"
#include "structs/vector.h"


extern int g_current_game_mode MACRO_ADDR;
extern SoundVoices g_sound_state;
extern char g_default_effect_vector[] __attribute__((sda));
extern char g_str_hovering_robot_debug[];

extern int robot_init_check_health(char *);
extern void DeleteMoby(void *);
extern int flag_set_second_pending(char *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern float math_fabs(float);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern int math_random_int_range(int, int);
extern float vec_distance_xy(void *, void *);
extern void *moby_get_hit(void *, u32, s32);
extern int moby_dispatch_action_by_kind(char *, char *);
extern int PlayMobySound(int, int, char *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void robot_spawn_death_debris(void *);
extern void SetDeathBits(char *, int, int);
extern int moby_step_at_own_position(char *);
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
extern float FastDiffRots(float, float);
extern int moby_turn_toward_target_and_step(char *, void *, float);
extern int moby_step_controller(char *, void *, float);
extern void part_spawn_joint_hit_effects(float, char *, void *, int);
extern void gfx_register_overlay_draw_callback(void (*)(char *), char *);
extern void robot_draw_joint_flash(char *);
extern void robot_update_timers_limbs(char *);
extern void robot_draw_glow_effects(char *);

/* Updates a hovering robot enemy each frame: picks a behaviour from its state, chases and attacks the player, and blows up when destroyed. */
void hovering_robot_update(Moby *self)
{
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    HoveringRobotVars *vars = self->pvars;

    if (robot_init_check_health(self) != 0) {
        DeleteMoby(self);
        return;
    }

    if (g_current_game_mode == 2) {
        self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        self->flags &= ~MOBY_IS_TARGET;
        self->collision = 0;
        return;
    }

    self->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    self->flags |= MOBY_IS_TARGET;
    self->collision = self->pclass->collision;

    switch (self->behavior) {
    case ROBOT_IS_CALM:
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
        if (vars->target_near == 1 && vars->may_fight != 0
            && math_fabs(self->position[2] - vars->aim.position[2]) < 2.0f && g_current_game_mode != 2) {
            moby_set_state(self, ROBOT_NOTICES, ROBOT_FIGHTS);
            if (self->next_seq != 1)
                anim_start_blended(self, 1, 0, 4);
            if (vars->drop_point != -1) {
                moby_set_state(self, ROBOT_FLIES_TO_POINT, ROBOT_COMES);
                if (self->next_seq != 0x1A)
                    anim_start_blended(self, 0x1A, 0, 4);
            }
        } else if (vars->alarmed != 0) {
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
        if (vars->target_near == 1 && vars->may_fight != 0 && vars->falling == 0) {
            moby_set_state(self, ROBOT_STARTS_FALL, -1);
            if (self->next_seq != 0x19)
                anim_start_blended(self, 0x19, 0, 4);
            vars->falling = 1;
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
        if ((vars->target_near == 1 || vars->target_far == 1) && vars->may_fight != 0) {
            moby_set_state(self, ROBOT_NOTICES, ROBOT_FIGHTS);
            if (self->next_seq != 1)
                anim_start_blended(self, 1, 0, 4);
        } else if (vars->alert_timer == 0) {
            moby_set_state(self, ROBOT_STROLLS, ROBOT_IS_CALM);
            if (self->next_seq != 3)
                anim_start_blended(self, 3, 0, 0xA);
        }
        break;
    case ROBOT_FIGHTS:
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0044444446f, 0.13333334f, 0.001163553f, 0.10471977f);
        if (vars->target_near != 1 && vars->target_far != 1) {
            if (self->state != ROBOT_STARTS_FALL) if (self->state != ROBOT_FALLS) {
                moby_set_state(self, ROBOT_SEARCHES, ROBOT_IS_ALERT);
                if (self->next_seq != 6)
                    anim_start_blended(self, 6, 0, 0xA);
                vars->alert_timer = math_random_int_range(580, 600);
            }
        }
        break;
    case ROBOT_IS_HIT: {
        int flags = moby_dispatch_action_by_kind(self, &vars->reaction);
        int index = vars->fall_sound;
        if (index != -1) {
            VoicePoolRow *slot = VOICE_ROW(index);
            if ((char *)slot->voice.moby == self && slot->voice.state != VOICE_FREE)
                snd_stop_voice(index);
        }
        vars->fall_sound = -1;
        if ((flags & 1) || vars->info.health <= 0.0f) {
            Moby *child;
            PlayMobySound(0xC, 0, self);
            child = vars->hit_box;
            if (child != 0 && child->oclass == 0xAB7 /* moby class 2743 */)
                DeleteMoby(child);
            *(VecQuad *)v = 0;
            v[2] = 0.75f;
            self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            self->flags &= ~MOBY_IS_TARGET;
            self->collision = 0;
            matrix_mul_vec3(v, v, self->rot_rows);
            FastVecAdd(v, v, self->position);
            SpawnExplosion(v, 0, 5, 5, 5, 0, 0, 0, 0.5f, 20.0f, 1, 0, 0, 0);
            robot_spawn_death_debris(self);
            SetDeathBits(self, 0, 3);
            DeleteMoby(self);
            return;
        }
        if (flags & 2) {
            if (vars->target_near == 1 || vars->target_far == 1) {
                moby_set_state(self, ROBOT_CHASES, ROBOT_FIGHTS);
                if (self->next_seq != 0x1C)
                    anim_start_blended(self, 0x1C, 0, 0xA);
            } else {
                moby_set_state(self, ROBOT_SEARCHES, ROBOT_IS_ALERT);
                if (self->next_seq != 6)
                    anim_start_blended(self, 6, 0, 0xA);
                vars->alert_timer = math_random_int_range(580, 600);
            }
        }
        break;
    }
    }

    switch (self->state) {
    case ROBOT_STANDS:
        if (vars->stands_still == 0)
            moby_step_at_own_position(self);
        break;
    case ROBOT_HANGS:
        moby_scale_owner_words_by_angles(self, vars->sway_phase, &vars->sway_phase[1], 0.06981318f, 0.052359886f, 0.013089972f);
        break;
    case ROBOT_STARTS_FALL: {
        VoicePoolRow *slot = VOICE_ROW(vars->fall_sound);
        float height;
        float y;
        vars->fall_frames += 1;
        if ((char *)slot->voice.moby != self || slot->voice.state == VOICE_FREE)
            vars->fall_sound = PlayMobySound(0xD, 4, self);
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
            if (self->next_seq != 0xE)
                anim_start_blended(self, 0xE, 0, 3);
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
            int index;
            Moby *child;
            STUB_printf(g_str_hovering_robot_debug, vars->fall_frames);
            index = vars->fall_sound;
            if (index != -1) {
                VoicePoolRow *slot = VOICE_ROW(index);
                if ((char *)slot->voice.moby == self && slot->voice.state != VOICE_FREE)
                    snd_stop_voice(index);
            }
            vars->fall_sound = -1;
            moby_set_state(self, ROBOT_LANDS, -1);
            if (self->next_seq != 0xE)
                anim_start_blended(self, 0xE, 0, 3);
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
            if (self->next_seq != 0xD)
                anim_start_blended(self, 0xD, 0, 0xF);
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
            if (self->next_seq != 0xE)
                anim_start_blended(self, 0xE, 0, 3);
        }
        break;
    }
    case ROBOT_LANDS:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, ROBOT_CHASES, ROBOT_FIGHTS);
            if (self->next_seq != 0x1C)
                anim_start_blended(self, 0x1C, 0, 0xF);
            self->position[2] = coll_probe_ground_height_below(self->position, 0, 0.5f);
        }
        break;
    case ROBOT_FLIES_TO_POINT:
        qcopy(v, vars->drop_position);
        v[2] -= 3.0f;
        FastVecSub(w, v, self->position);
        self->rot[2] = fast_arc_tan(w[0], w[1]);
        self->rot[1] = fast_arc_tan(vec_length_xy(w), w[2]);
        euler_rotation_basis(self->rot_rows, self->rot);
        vec_spring_to_target(self->position, v, &vars->fall_velocity, 0.016666668f, 0.0f, 0.33333334f);
        if (fast_vec_dist(self->position, v) < 0.4f) {
            if (self->next_seq != 0xD)
                anim_start_blended(self, 0xD, 0, 0xA);
            moby_set_state(self, ROBOT_SLOWS, -1);
        }
        break;
    case ROBOT_NOTICES:
        moby_step_at_own_position(self);
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(self, 0.0011111111f, 0.033333335f, 0.001163553f, 0.10471977f);
            moby_set_state(self, ROBOT_CHASES, -1);
            if (self->next_seq != 0x1C)
                anim_start_blended(self, 0x1C, 0, 0xF);
        }
        break;
    case ROBOT_CHASES:
        moby_set_controller_speed_limits(self, 0.0011111111f, 0.033333335f, 0.001163553f, 0.10471977f);
        if (vec_distance_xy(self->position, vars->aim.moby->position) < 2.8f
            && FastDiffRots(self->rot[2],
                             fast_arc_tan(vars->aim.position[0] - self->position[0],
                                           vars->aim.position[1] - self->position[1])) < 0.38397247f) {
        } else if (vec_distance_xy(self->position, vars->aim.moby->position) > 2.8f) {
            moby_turn_toward_target_and_step(self, vars->aim.position, vars->approach_angle);
        } else {
            char *target = vars->aim.moby;
            moby_step_controller(self, self->position,
                          fast_arc_tan(*(float *)(target + 0x10) - self->position[0],
                                        *(float *)(target + 0x14) - self->position[1]));
        }
        if (self->seq == 0x1C)
            part_spawn_joint_hit_effects(vars->flame_damage, self, g_default_effect_vector, 4);
        break;
    case ROBOT_ATTACKS: {
        char *target;
        if (self->seq == 0xF)
            gfx_register_overlay_draw_callback(robot_draw_joint_flash, self);
        target = vars->aim.moby;
        moby_step_controller(self, self->position,
                      fast_arc_tan(*(float *)(target + 0x10) - self->position[0],
                                    *(float *)(target + 0x14) - self->position[1]));
        break;
    }
    case ROBOT_ENDS_ATTACK:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(self->position, vars->aim.moby->position) > 4.0f) {
                moby_set_controller_speed_limits(self, 0.0044444446f, 0.13333334f, 0.001163553f, 0.10471977f);
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 0x1C)
                    anim_start_blended(self, 0x1C, 0, 0xA);
            } else {
                moby_set_controller_speed_limits(self, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 7)
                    anim_start_blended(self, 7, 0, 0xA);
            }
        }
        break;
    }
    robot_update_timers_limbs(self);
    gfx_register_overlay_draw_callback(robot_draw_glow_effects, self);
}
