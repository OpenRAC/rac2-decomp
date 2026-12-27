#include "common.h"
#include "structs/impact.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/game_mode.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/robot.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/enemies.h"

extern float FastDiffRots(float, float);
extern void euler_rotation_basis(void *, void *);
extern float math_step_value_toward_target(void *value, void *velocity, float target, float step, float acceleration,
    float maximum);

/* flying_enemy_update_pal, the PAL copy of flying_enemy_update: the same C, with rates per frame scaled by 6/5
 * (per frame squared by 36/25), tick counts rescaled, and math_random_int_range's timers through the 50 Hz
 * scale. */

extern int g_current_game_mode MACRO_ADDR;
extern Vec4 g_zero_vector __attribute__((sda));
extern char g_str_hovering_robot_debug[];

extern int robot_init_check_health_pal(char *);
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_update_hit_reaction_pal(char *, char *);
extern void *part_spawn_explosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void robot_spawn_death_debris_pal(void *);
extern void SetDeathBits_pal(char *, int, int);
extern int moby_step_at_own_position_pal(char *);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern void STUB_printf(const char *, ...);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern int moby_turn_toward_target_and_step_pal(char *, void *, float);
extern int moby_step_controller_pal(char *, void *, float);
extern void part_spawn_joint_hit_effects_pal(float, char *, void *, int);
extern void robot_update_timers_limbs_pal(char *);

/* Updates a hovering robot enemy each frame: picks a behaviour from its state, chases and attacks the player, and blows up when destroyed (PAL: 50 Hz timings). */
void flying_enemy_update_pal(Moby *self)
{
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    HoveringRobotVars *vars = self->pvars;

    if (robot_init_check_health_pal(self) != 0) {
        DeleteMoby(self);
        return;
    }

    if (g_current_game_mode == GAME_MODE_CUTSCENE) {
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
        if (moby_enters_behavior(self) != 0)
            moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (vars->target_near == 1 && vars->may_fight != 0
            && math_fabs(self->position[2] - vars->aim.position[2]) < 2.0f && g_current_game_mode != GAME_MODE_CUTSCENE) {
            moby_set_state(self, ROBOT_NOTICES, ROBOT_FIGHTS);
            if (self->next_seq != 1)
                anim_start_blended_pal(self, 1, 0, 3);
            if (vars->drop_point != -1) {
                moby_set_state(self, ROBOT_FLIES_TO_POINT, ROBOT_COMES);
                if (self->next_seq != 0x1A)
                    anim_start_blended_pal(self, 0x1A, 0, 3);
            }
        } else if (vars->alarmed != 0) {
            moby_set_state(self, ROBOT_SEARCHES, ROBOT_IS_ALERT);
            vars->alarmed = 0;
            if (vars->alert_timer < 250)
                vars->alert_timer = PAL_FRAMES(math_random_int_range(480, 600));
        }
        break;
    case ROBOT_WAITS_TO_DROP: {
        Impact *hit;
        if (moby_enters_behavior(self) != 0)
            moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (vars->target_near == 1 && vars->may_fight != 0 && vars->falling == 0) {
            moby_set_state(self, ROBOT_STARTS_FALL, -1);
            if (self->next_seq != 0x19)
                anim_start_blended_pal(self, 0x19, 0, 3);
            vars->falling = 1;
        } else if (vars->alarmed != 0 && vars->may_fight != 0 && vars->falling == 0) {
            vars->alarmed = 0;
            moby_set_state(self, ROBOT_STARTS_FALL, -1);
            if (self->next_seq != 0x19)
                anim_start_blended_pal(self, 0x19, 0, 3);
            vars->falling = 1;
        }
        hit = moby_get_hit(vars->hit_box, 0x10000, 0);
        if ((Moby *)hit != 0 && vars->info.hit_timer <= 0) {
            vars->info.health -= hit->damage;
            vars->hit_box->hit_slot = 0xFF;
            vars->info.hit_timer = 0xC;
            if (vars->falling == 0) {
                moby_set_state(self, ROBOT_STARTS_FALL, -1);
                if (self->next_seq != 0x19)
                    anim_start_blended_pal(self, 0x19, 0, 3);
                vars->falling = 1;
            }
            if (vars->info.health <= 0.0f)
                moby_set_state(self, ROBOT_KNOCKED, ROBOT_IS_HIT);
        }
        qcopy(vars->hit_box->position, self->position);
        break;
    }
    case ROBOT_IS_ALERT:
        if (moby_enters_behavior(self) != 0)
            moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if ((vars->target_near == 1 || vars->target_far == 1) && vars->may_fight != 0) {
            moby_set_state(self, ROBOT_NOTICES, ROBOT_FIGHTS);
            if (self->next_seq != 1)
                anim_start_blended_pal(self, 1, 0, 3);
        } else if (vars->alert_timer == 0) {
            moby_set_state(self, ROBOT_STROLLS, ROBOT_IS_CALM);
            if (self->next_seq != 3)
                anim_start_blended_pal(self, 3, 0, 8);
        }
        break;
    case ROBOT_FIGHTS:
        if (moby_enters_behavior(self) != 0)
            moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (vars->target_near != 1 && vars->target_far != 1) {
            if (self->state != ROBOT_STARTS_FALL) if (self->state != ROBOT_FALLS) {
                moby_set_state(self, ROBOT_SEARCHES, ROBOT_IS_ALERT);
                if (self->next_seq != 6)
                    anim_start_blended_pal(self, 6, 0, 8);
                vars->alert_timer = PAL_FRAMES(math_random_int_range(580, 600));
            }
        }
        break;
    case ROBOT_IS_HIT: {
        int flags = moby_update_hit_reaction_pal(self, &vars->reaction);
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
            if (child != 0 && child->oclass == MOBY_CLASS_HIT_BOX)
                DeleteMoby(child);
            *(VecQuad *)v = 0;
            v[2] = 0.75f;
            self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            self->flags &= ~MOBY_IS_TARGET;
            self->collision = 0;
            matrix_mul_vec3(v, v, self->rot_rows);
            FastVecAdd(v, v, self->position);
            part_spawn_explosion_pal(v, 0, 5, 5, 5, 0, 0, 0, 0.5f, 20.0f, 1, 0, 0, 0);
            robot_spawn_death_debris_pal(self);
            SetDeathBits_pal(self, 0, 3);
            DeleteMoby(self);
            return;
        }
        if (flags & 2) {
            if (vars->target_near == 1 || vars->target_far == 1) {
                moby_set_state(self, ROBOT_CHASES, ROBOT_FIGHTS);
                if (self->next_seq != 0x1C)
                    anim_start_blended_pal(self, 0x1C, 0, 8);
            } else {
                moby_set_state(self, ROBOT_SEARCHES, ROBOT_IS_ALERT);
                if (self->next_seq != 6)
                    anim_start_blended_pal(self, 6, 0, 8);
                vars->alert_timer = PAL_FRAMES(math_random_int_range(580, 600));
            }
        }
        break;
    }
    }

    switch (self->state) {
    case ROBOT_STANDS:
        if (vars->stands_still == 0)
            moby_step_at_own_position_pal(self);
        break;
    case ROBOT_HANGS:
        moby_wobble(self, vars->sway_phase, &vars->sway_phase[1], DEG(4), PAL_SPEED(PER_SEC(DEG(180))), PAL_SPEED(PER_SEC(DEG(45))));
        break;
    case ROBOT_STARTS_FALL: {
        VoicePoolRow *slot = VOICE_ROW(vars->fall_sound);
        float height;
        float y;
        vars->fall_frames += 1;
        if ((char *)slot->voice.moby != self || slot->voice.state == VOICE_FREE)
            vars->fall_sound = PlayMobySound(0xD, 4, self);
        moby_turn_toward_position(self, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&self->rot[1], PAL_SPEED(0.0f), &vars->level_velocity, PAL_SPEED(PER_SEC(1)), PAL_SPEED(0.0f), PAL_SPEED(PER_SEC(4)));
        math_spring_float_to_goal(self->rot, PAL_SPEED(0.0f), &vars->level_velocity, PAL_SPEED(PER_SEC(1)), PAL_SPEED(0.0f), PAL_SPEED(PER_SEC(4)));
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
                anim_start_blended_pal(self, 0xE, 0, 2);
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, ROBOT_FALLS, -1);
            if (self->next_seq != 0x1A)
                anim_start_blended_pal(self, 0x1A, 0, 0xC);
        }
        break;
    }
    case ROBOT_FALLS: {
        float height;
        float above;
        vars->fall_frames += 1;
        moby_turn_toward_position(self, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&self->rot[1], PAL_SPEED(0.0f), &vars->level_velocity, PAL_SPEED(PER_SEC(1)), PAL_SPEED(0.0f), PAL_SPEED(PER_SEC(4)));
        math_spring_float_to_goal(self->rot, PAL_SPEED(0.0f), &vars->level_velocity, PAL_SPEED(PER_SEC(1)), PAL_SPEED(0.0f), PAL_SPEED(PER_SEC(4)));
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        above = self->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&self->position[2], &vars->fall_velocity, height, PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(9.8f)), PAL_SPEED(PER_SEC(10)));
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
                anim_start_blended_pal(self, 0xE, 0, 2);
            self->collision = self->pclass->collision;
            child = vars->hit_box;
            if (child->oclass == MOBY_CLASS_HIT_BOX)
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
                anim_start_blended_pal(self, 0xD, 0, 0xC);
        }
        break;
    case ROBOT_SLOWS: {
        float height;
        float above;
        math_spring_float_to_goal(&self->rot[1], PAL_SPEED(0.0f), &vars->level_velocity, PAL_SPEED(PER_SEC(1)), PAL_SPEED(0.0f), PAL_SPEED(PER_SEC(4)));
        euler_rotation_basis(self->rot_rows, self->rot);
        moby_turn_toward_position(self, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        above = self->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&self->position[2], &vars->fall_velocity, height, 0.030000001f, PAL_SPEED(PER_SEC(9.8f)), PAL_SPEED(0.25f));
        } else {
            moby_set_state(self, ROBOT_LANDS, -1);
            if (self->next_seq != 0xE)
                anim_start_blended_pal(self, 0xE, 0, 2);
        }
        break;
    }
    case ROBOT_LANDS:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, ROBOT_CHASES, ROBOT_FIGHTS);
            if (self->next_seq != 0x1C)
                anim_start_blended_pal(self, 0x1C, 0, 0xC);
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
        vec_spring_to_target(self->position, v, &vars->fall_velocity, PAL_SPEED(PER_SEC(1)), PAL_SPEED(0.0f), PAL_SPEED(PER_SEC(20)));
        if (fast_vec_dist(self->position, v) < 0.4f) {
            if (self->next_seq != 0xD)
                anim_start_blended_pal(self, 0xD, 0, 8);
            moby_set_state(self, ROBOT_SLOWS, -1);
        }
        break;
    case ROBOT_NOTICES:
        moby_step_at_own_position_pal(self);
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(4)), PAL_SPEED(PER_SEC(2)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby_set_state(self, ROBOT_CHASES, -1);
            if (self->next_seq != 0x1C)
                anim_start_blended_pal(self, 0x1C, 0, 0xC);
        }
        break;
    case ROBOT_CHASES:
        moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(4)), PAL_SPEED(PER_SEC(2)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (vec_distance_xy(self->position, vars->aim.moby->position) < 2.8f
            && FastDiffRots(self->rot[2],
                             fast_arc_tan(vars->aim.position[0] - self->position[0],
                                           vars->aim.position[1] - self->position[1])) < DEG(22)) {
        } else if (vec_distance_xy(self->position, vars->aim.moby->position) > 2.8f) {
            moby_turn_toward_target_and_step_pal(self, vars->aim.position, vars->approach_angle);
        } else {
            Moby *target = vars->aim.moby;
            moby_step_controller_pal(self, self->position,
                          fast_arc_tan(target->position[0] - self->position[0],
                                        target->position[1] - self->position[1]));
        }
        if (self->seq == 0x1C)
            part_spawn_joint_hit_effects_pal(vars->flame_damage, self, &g_zero_vector, 4);
        break;
    case ROBOT_ATTACKS: {
        Moby *target;
        if (self->seq == 0xF)
            gfx_register_overlay_draw_callback(robot_draw_joint_flash, self);
        target = vars->aim.moby;
        moby_step_controller_pal(self, self->position,
                      fast_arc_tan(target->position[0] - self->position[0],
                                    target->position[1] - self->position[1]));
        break;
    }
    case ROBOT_ENDS_ATTACK:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(self->position, vars->aim.moby->position) > 4.0f) {
                moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 0x1C)
                    anim_start_blended_pal(self, 0x1C, 0, 8);
            } else {
                moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 7)
                    anim_start_blended_pal(self, 7, 0, 8);
            }
        }
        break;
    }
    robot_update_timers_limbs_pal(self);
    gfx_register_overlay_draw_callback(robot_draw_glow_effects, self);
}
