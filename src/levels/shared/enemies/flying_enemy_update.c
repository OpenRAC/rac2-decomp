#include "common.h"
#include "structs/impact.h"
#include "structs/vector.h"
#include "units.h"
#include "enums/game_mode.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"

extern float FastDiffRots(float, float);
extern void euler_rotation_basis(void *, void *);
extern float math_step_value_toward_target(void *value, void *velocity, float target, float step, float acceleration,
    float maximum);
/* flying_l00_enemy_update (levels 00 and 07; 4,424 bytes): family F28, the same body as hovering_robot_update (boot),
 * written from robot_update (src/game/enemies/robot_update.c).
 * g_current_game_mode_l00 (the mode word) is reached through the address macro (MACRO_ADDR): lui/lw in flow,
 * $gp in delay slots.  The part_spawn_joint_hit_effects table is an sda incomplete array.
 * SpawnExplosion returns a pointer: a value-returning call sets $v0, which gives sched2
 * retail's `li.s $f12; li $v0,1; li.s $f13` before it.
 */
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/robot.h"

extern int g_current_game_mode_l00 MACRO_ADDR;
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern char g_str_flying_enemy_debug[];

extern int robot_init_check_health(char *);
extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void robot_spawn_death_debris(void *);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern void STUB_printf(const char *, ...);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern void part_spawn_joint_hit_effects(char *, void *, int, float);
extern void robot_draw_joint_flash(char *);
extern void robot_update_timers_limbs(char *);
extern void robot_draw_glow_effects(char *);

/* Per-frame update of a flying enemy. It idles, hovers and chases the player, takes hits, and crashes and explodes when its health runs out. */
void flying_l00_enemy_update(Moby *self)
{
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    HoveringRobotVars *vars = self->pvars;

    if (robot_init_check_health(self) != 0) {
        DeleteMoby(self);
        return;
    }

    if (g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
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
            moby_set_controller_speed_limits(self, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if (vars->target_near == 1 && vars->may_fight != 0
            && math_fabs(self->position[2] - vars->aim.position[2]) < 2.0f && g_current_game_mode_l00 != GAME_MODE_CUTSCENE) {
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
        Impact *hit;
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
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
            moby_set_controller_speed_limits(self, PER_SEC_SQ(16), PER_SEC(8), DEG_PER_SEC(4), PER_SEC(DEG(360)));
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
            SpawnExplosion(v, 0.5f, 0, 5, 5, 5, 0, 0, 0, 1, 0, 0, 0, 20.0f);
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
        moby_wobble(self, vars->sway_phase, &vars->sway_phase[1], DEG(4), PER_SEC(DEG(180)), PER_SEC(DEG(45)));
        break;
    case ROBOT_STARTS_FALL: {
        VoicePoolRow *slot = VOICE_ROW(vars->fall_sound);
        float height;
        float y;
        vars->fall_frames += 1;
        if ((char *)slot->voice.moby != self || slot->voice.state == VOICE_FREE)
            vars->fall_sound = PlayMobySound(0xD, 4, self);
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
        math_spring_float_to_goal(&self->rot[1], 0.0f, &vars->level_velocity, PER_SEC(1), 0.0f, PER_SEC(4));
        math_spring_float_to_goal(self->rot, 0.0f, &vars->level_velocity, PER_SEC(1), 0.0f, PER_SEC(4));
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        above = self->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&self->position[2], &vars->fall_velocity, height, PER_SEC(1), PER_SEC(9.8f), PER_SEC(10));
        } else {
            int index;
            Moby *child;
            STUB_printf(g_str_flying_enemy_debug, vars->fall_frames);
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
        vec_spring_to_target(self->position, v, &vars->fall_velocity, PER_SEC(1), 0.0f, PER_SEC(20));
        if (fast_vec_dist(self->position, v) < 0.4f) {
            if (self->next_seq != 0xD)
                anim_start_blended(self, 0xD, 0, 0xA);
            moby_set_state(self, ROBOT_SLOWS, -1);
        }
        break;
    case ROBOT_NOTICES:
        moby_step_at_own_position(self);
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(self, PER_SEC_SQ(4), PER_SEC(2), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            moby_set_state(self, ROBOT_CHASES, -1);
            if (self->next_seq != 0x1C)
                anim_start_blended(self, 0x1C, 0, 0xF);
        }
        break;
    case ROBOT_CHASES:
        moby_set_controller_speed_limits(self, PER_SEC_SQ(4), PER_SEC(2), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if (vec_distance_xy(self->position, vars->aim.moby->position) < 2.8f
            && FastDiffRots(self->rot[2],
                             fast_arc_tan(vars->aim.position[0] - self->position[0],
                                           vars->aim.position[1] - self->position[1])) < DEG(22)) {
        } else if (vec_distance_xy(self->position, vars->aim.moby->position) > 2.8f) {
            moby_turn_toward_target_and_step(self, vars->aim.position, vars->approach_angle);
        } else {
            Moby *target = vars->aim.moby;
            moby_step_controller(self, self->position,
                          fast_arc_tan(target->position[0] - self->position[0],
                                        target->position[1] - self->position[1]));
        }
        if (self->seq == 0x1C)
            part_spawn_joint_hit_effects(self, &g_zero_vector_l00, 4, vars->flame_damage);
        break;
    case ROBOT_ATTACKS: {
        Moby *target;
        if (self->seq == 0xF)
            gfx_register_overlay_draw_callback(robot_draw_joint_flash, self);
        target = vars->aim.moby;
        moby_step_controller(self, self->position,
                      fast_arc_tan(target->position[0] - self->position[0],
                                    target->position[1] - self->position[1]));
        break;
    }
    case ROBOT_ENDS_ATTACK:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(self->position, vars->aim.moby->position) > 4.0f) {
                moby_set_controller_speed_limits(self, PER_SEC_SQ(16), PER_SEC(8), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                moby_set_state(self, ROBOT_CHASES, -1);
                if (self->next_seq != 0x1C)
                    anim_start_blended(self, 0x1C, 0, 0xA);
            } else {
                moby_set_controller_speed_limits(self, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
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
