#include "common.h"
#include "kill_counts.h"
#include "missions.h"
#include "globals/scene_playback_state.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "pvars/maktar_beam_emitter.h"
#include "pvars/message_sequence.h"
#include "pvars/spark_pod.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/blade_ball.h"
#include "pvars/flamethrower_robot.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/camera.h"
#include "structs/checkpoint.h"
#include "structs/voice.h"

extern ScenePlaybackState g_scene_playback_state_l02;
extern void boss_draw_joint_glow_facing_cam(void *, int);
extern void boss_draw_joint_glow(void *, int);
extern void boss_draw_joint_four_glow(void *);
extern void boss_draw_joint_four_glow_facing_cam(void *);
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern void gfx_draw_two_layer_glow_sprite(void *, void *, float, int, int, int);
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);
extern void IncrementMaktarTypeCounter(void *, int);
extern int arena_take_enemy_quota(void *, int);
extern int weapon_select_aim_target(void *, u32, float, float, int, int);

extern CameraSystem g_camera_l02;
extern void flamethrower_robot_knock_out(Moby *);

/* Sets up the actor and refreshes its three effect tracks. In state 0 it points the sub-object's
   record at +0x100, draws two byte values and a turn rate (15 to 40 degrees, negated half of the
   time) for +0x2D8, may set bit 0x8000 of the halfword at +0x34, fills the sub-object's tuning
   floats and arms it (flamethrower_robot_knock_out). In every state it then, when the actor is shown (+0x31)
   and within 24.0 of g_camera_eye_l02, starts moby_update_ground_check, rebuilds the tracks at +0x290, +0x2A0
   and +0x2B0 from the matrix moby_transform_joint_point returns, and, from state 3 on, clears the carried
   record's word at +0x2C filtering by class, tests moby_apply_damage_to_object against 5 and refreshes the
   +0x2E0 handle. Retail passes the actor to moby_set_controller_speed_limits (a0 is reloaded before the call), which
   the four-float declaration at the top of the file leaves out: the second name carries the
   five-argument prototype. */
/* Common per-frame work for the flamethrower robot: sets its starting values on the first frame, makes it glow when the player is close and checks what hit it. */
void flamethrower_robot_update_common(Moby *moby) {
    FlamethrowerRobotVars *vars = moby->pvars;
    float matrix[16];
    float turnRate;
    u8 *glowPoint;
    Impact *hitRecord;
    Moby *hitOwner;
    short hitClass;

    if (moby->state == 0) {
        vars->blocks.move = &vars->move.radius;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(12.0f);
        turnRate = math_random_float_range(15.0f, 40.0f) * DEG(1);
        if (math_random_int_below(2) != 0)
            turnRate = -turnRate;
        vars->turn_direction = turnRate;
        if (math_random_int_below(2) == 1)
            moby->flags = moby->flags | MOBY_MIRRORED;
        vars->reaction.state = 8;
        vars->reaction.radius = 0.5f;
        vars->reaction.height = 0.5f;
        vars->reaction.bounce = 0.4f;
        vars->reaction.behavior = FLAMETHROWER_ROBOT_WAS_HIT;
        vars->move.radius = 0.8f;
        vars->move.clearance = 0.5f;
        vars->move.max_step_up = 0.4f;
        vars->move.max_step_down = 0.4f;
        vars->move.max_slope = DEG(90);
        vars->move.walk_angle = DEG(30);
        vars->move.gravity = PER_SEC_SQ(20);
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(16), PER_SEC(8),
                        DEG_PER_SEC(4), PER_SEC(DEG(360)));
        vars->info.weight = 3;
        flamethrower_robot_knock_out(moby);
    }
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_l02.pos) < 24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x16;
        }
    }
    moby_transform_joint_to_world(moby, 1, vars->joint1_pos);
    glowPoint = &vars->glow_size;
    moby_transform_joint_to_world(moby, 2, vars->joint2_pos);
    moby_transform_joint_point(moby, 3, matrix);
    vec_clear_128(glowPoint);
    vars->glow_size = 0.25f;
    vars->unk_2B8 = 0;
    transform_vector(glowPoint, glowPoint, matrix);
    FastVecAdd(glowPoint, glowPoint, matrix + 12);
    if (moby->in_view != 0 && moby->state >= FLAMETHROWER_ROBOT_ENTERS) {
        hitRecord = moby_get_hit(moby, 0x10000, 1);
        if (hitRecord != 0) {
            hitOwner = *(u8 **)(&hitRecord->source);
            if (hitOwner != 0 && moby->in_view == 0) {
                hitClass = hitOwner->oclass;
                if (hitClass == MOBY_CLASS_SND_EMITTER || hitClass == MOBY_CLASS_BEAM_HAZARD)
                    *(int *)(&hitRecord->damage) = 0;
            }
        }
        if (moby_apply_damage_to_object(moby, &vars->reaction.fade.timer, 0) == 5) {
            *(s32 *)vars->reaction.spin = 0;
            vars->reaction.spin[1] = PER_SEC(DEG(2880));
        }
        if (moby->state >= 2 && vars->info.morph == 2)
            flamethrower_robot_knock_out(moby);
        vars->sees_target = weapon_select_aim_target(moby, vars->aim_target, 100.0f, 100.0f, 0, 0);
        vars->target = vars->aim.moby;
    }
}

/* arms one actor: raises its counter, then two setup calls */
/* Counts up the robot's frame timer and updates its damage and hit effects. */
void flamethrower_robot_update_hit_effects(Moby *moby) {
    FlamethrowerRobotVars *vars = moby->pvars;

    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
    joint_turn_set_cheat_scale(moby, &vars->joint5_turn, 5, 1, 2.5f);
    coll_sweep_from_object(moby, moby->position, 1.3f, 0x4000000, 1.0f, 1.0f, 0, 1, 0);
}

/* starts the three effect tracks of the actor */
/* Draws the three glowing trails on the robot once it is awake. */
void flamethrower_robot_draw_glow_trails(Moby *moby) {
    u8 *vars = moby->pvars;

    if (moby->behavior != 0) {
        gfx_draw_two_layer_glow_sprite(moby, vars + 0x290, 0.125f, 0x36F6, 0x20000000, 0x20000000);
        gfx_draw_two_layer_glow_sprite(moby, vars + 0x2A0, 0.15f, 0x1050B0, 0x30000000, 0x20000000);
        gfx_draw_two_layer_glow_sprite(moby, vars + 0x2B0, 0.15f, 0x1050B0, 0x10000000, 0x30000000);
    }
}

/* brings the actor into its armed state */
/* Wakes the robot up: restores its health and puts it in its active state. */
void flamethrower_robot_wake(Moby *moby, int alertDelay) {
    FlamethrowerRobotVars *vars = moby->pvars;
    int one = 1;
    u32 flags;

    vars->info.health = (float)vars->info.max_health;
    vars->was_hit = one;
    moby_set_controller_speed_limits(moby, PER_SEC_SQ(16), PER_SEC(8),
                  DEG_PER_SEC(4), PER_SEC(DEG(360)));
    moby_set_state(moby, FLAMETHROWER_ROBOT_ENTERS, 1);
    if (moby->next_seq != 2)
        anim_start_blended(moby, 2, 0, 0);
    moby->collision = moby->pclass->collision;
    vars->reaction.phase = 0;
    vars->info.morph = one;
    moby->in_view = one;
    flags = moby->flags;
    moby->unk_7F = 0;
    moby->flags = (flags | 0x1000) & 0xFFB8;
    vars->alert_delay = alertDelay;
    vars->reaction.flags = 0;
    if (vars->reaction.fade.timer != 0) {
        vars->reaction.fade.timer = 0;
        set_moby_color(moby, vars->reaction.fade.normal[0], vars->reaction.fade.normal[1], vars->reaction.fade.normal[2]);
        vars->reaction.fade.goes_back = one;
    }
}

/* arms the actor: its two effect tracks, then the shared state resets */
/* Knocks the robot out: plays the blast effect and sound, then puts it back in its idle state. */
void flamethrower_robot_knock_out(Moby *moby) {
    FlamethrowerRobotVars *vars = moby->pvars;
    float burstVelocity[3];

    vars->was_hit = 0;
    vars->target = 0;
    if (moby->in_view) {
        SpawnExplosion(moby->position, 0.5f, 0, 5, 5, 0x19, 0x14, 0xA, 1, 1, 0, 0, 0, 0.0f);
        snd_play_from_class_bank(0, 0, moby, 0xC3E);
        vec_random_direction(burstVelocity, PER_SEC(5), PER_SEC(7));
        FastVecAdd(burstVelocity, burstVelocity, vars->reaction.velocity);
        part_spawn_masked_debris(moby, 0xFF, burstVelocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    anim_start_blended(moby, 0, 0, 3);
    MobyAnimAdvance(moby);
    moby_set_state(moby, FLAMETHROWER_ROBOT_IS_OFF, 0);
    moby->in_view = 0;
    moby->collision = 0;
    moby->flags = (moby->flags & ~MOBY_IS_TARGET) | 0x47;
}

/* sweeps the two effect tracks of the actor relative to a head position */
/* records the actor's two shot counters, then arms it */
/* Remembers what the robot was doing, then makes it turn around. */
void flamethrower_robot_save_state_turn(Moby *moby) {
    FlamethrowerRobotVars *vars = moby->pvars;

    vars->previous_state = moby->state;
    vars->previous_behavior = moby->behavior;
    moby_set_state(moby, 6, FLAMETHROWER_ROBOT_FIGHTS);
}

/* steps the actor's state machine, then raises its counter */
/* Updates the blade ball's hit reaction and counts up its frame timer. */
void blade_ball_update_hit_reaction(Moby *moby) {
    BladeBallVars *vars = moby->pvars;

    gfx_update_color_fade(moby, &vars->flash);
    if (vars->flash == 0) {
        if (vars->is_awake == 0) {
            set_moby_color(moby, vars->color, vars->color_2,
                          vars->unk_1A8);
            vars->is_awake = 1;
        }
    } else {
        vars->is_awake = 0;
    }
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
}

/* Updates the actor's halfword at +0x1B8: below kind 4 it only clears it and the word at +0x184;
   while it is 1, or when the flag at +0x31 is set and arena_take_enemy_quota agrees, it keeps it at 1
   and calls weapon_select_aim_target on the slot at +0x1B0; otherwise it clears it and, for kinds 8 and 0xB,
   picks one of two states by the word at +0x180. */
/* Checks whether the blade ball may chase its target. If not, it goes back to patrolling. */
void blade_ball_update_targeting(Moby *moby) {
    BladeBallVars *vars = moby->pvars;

    if (moby->state < BLADE_BALL_STARTS_FIGHT) {
        vars->was_hit = 0;
        vars->target = 0;
    } else {
        if ((s16)vars->was_hit == 1) {
            vars->sees_target = weapon_select_aim_target(moby, vars->aim_target, 100.0f, 100.0f, 0, 0);
            vars->target = vars->aim.moby;
        } else {
            if (moby->in_view != 0 && arena_take_enemy_quota(moby->parent, moby->oclass) != MOBY_CLASS_RATCHET) {
                vars->was_hit = 1;
                vars->sees_target = weapon_select_aim_target(moby, vars->aim_target, 100.0f, 100.0f, 0, 0);
                vars->target = vars->aim.moby;
            } else {
                vars->was_hit = 0;
                if (moby->state == BLADE_BALL_ROLLS_AT_PLAYER || moby->state == BLADE_BALL_COMES_CLOSER) {
                    if (vars->area != -1)
                        moby_set_state(moby, BLADE_BALL_WANDERS, 3);
                    else
                        moby_set_state(moby, 5, 2);
                }
            }
        }
    }
}

/* resets the actor's aim: three records and the two shared limits */
/* Wakes the blade ball up: restores its health and puts it in its active state. */
void blade_ball_wake(Moby *moby, int alertDelay) {
    BladeBallVars *vars = moby->pvars;

    vars->was_hit = 0;
    vars->info.health = (float)vars->info.max_health;
    moby_set_state(moby, BLADE_BALL_STANDS, 1);
    if (moby->next_seq != 0)
        anim_start_blended(moby, 0, 0, 10);
    moby->collision = moby->pclass->collision;
    vars->info.morph = 1;
    moby->unk_7F = 0;
    moby->in_view = 1;
    moby->flags = (moby->flags | 0x1000) & 0xFFB8;
    vars->phase = math_random_float_range(0.0f, 90.0f) * DEG(1);
    vars->alert_delay = alertDelay;
    vars->info.attack_time = 0;
    vars->info.attacker = 0;
    if (vars->flash != 0) {
        vars->flash = 0;
        set_moby_color(moby, vars->color, vars->color_2,
                      vars->unk_1A8);
        vars->unk_52 = 1;
    }
}

/* Lets go of the slot the actor holds (+0x19C) when that slot's record still names it and is live,
   ends the state at +0x1B8 when it is 1 (IncrementMaktarTypeCounter), starts the effect pair when the actor
   is shown (+0x31), then clears the state and the shared fields as flamethrower_robot_knock_out does. */
/* Blows up the blade ball: stops its sound, plays the blast effect and puts it back in its idle state. */
void blade_ball_explode(Moby *moby) {
    BladeBallVars *vars = moby->pvars;
    s32 slot = vars->slot;

    if (slot != -1) {

        if (g_sound_state.voices[slot].moby == moby && g_sound_state.voices[slot].state != 0)
            snd_stop_voice(slot);
    }
    vars->slot = -1;
    if ((s16)vars->was_hit == 1) {
        vars->was_hit = 0;
        IncrementMaktarTypeCounter(moby->parent, moby->oclass);
    }
    if (moby->in_view != 0) {
        SpawnExplosion(moby->position, 0.3f, 0, 0xA, 0x1E, 0, 0xA, 0x2D, 1, 0, 0, 0, 0, 0.0f);
        snd_play_from_class_bank(0, 0, moby, 0xC3E);
    }
    vars->was_hit = 0;
    vars->target = 0;
    anim_start_blended(moby, 0, 0, 3);
    MobyAnimAdvance(moby);
    moby_set_state(moby, 1, 0);
    moby->in_view = 0;
    moby->collision = 0;
    moby->flags = (moby->flags & ~MOBY_IS_TARGET) | 0x47;
}

/* sda in this -G0 unit gives retail's bare-symbol load (`lui $r` / `lbu $r,%lo($r)`, one register);
   a plain declaration splits it into two registers. */
extern u8 g_visited_endako __attribute__((sda));
extern u8 g_message_sequence_flags[];
extern RequestQueue g_request_queue_l02;

/* Steps the actor by its kind byte (+0x20). Kind 0 hands it to DeleteMoby when it holds no
   record at +0x68 and calls moby_set_state with 1 otherwise. Kind 1 waits for g_visited_endako and the
   byte g_message_sequence_flags[4] to be clear and IsPointInCuboid to accept the index at +0xC of the
   record, then queues the messages 0x2D, 3 and 0x2E on g_request_queue_l02, sets the byte and calls
   moby_set_state with 2. Kind 2 runs moby_mark_flag_and_append_to_list and snd_play_indexed with 3 and calls
   moby_set_state with 3, unless game_is_either_mode_two answers yes. */
/* Waits for the player to reach a certain point, then plays a short series of messages once. */
void message_sequence_update(Moby *moby) {
    MessageSequenceVars *state = moby->pvars;

    switch (moby->state) {
    case 0:
        if (state == 0)
            DeleteMoby(moby);
        else
            moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (g_visited_endako == 0 && g_message_sequence_flags[4] == 0 &&
            IsPointInCuboid(g_hero.motion.pos, state->cuboid_index) != 0 &&
            req_push_queue(&g_request_queue_l02, 0x2D) != 0) {
            req_push_queue(&g_request_queue_l02, 3);
            req_push_queue(&g_request_queue_l02, 0x2E);
            req_launch_queued(&g_request_queue_l02);
            g_message_sequence_flags[4] = 1;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (game_is_either_mode_two() == 0) {
            moby_mark_flag_and_append_to_list(3);
            snd_play_indexed(3);
            moby_set_state(moby, 3, -1);
        }
        break;
    }
}

extern s32 g_current_map_index __attribute__((sda));
extern u8 g_saved_mission_flags[];
extern u16 g_beam_emitter_id;
extern void part_throw_front_sparks(Moby *);
extern void DrawWavyBeamToTarget(u8 *);

/* Steps the actor by its kind byte (+0x20). Kind 0 releases it (DeleteMoby) when the table byte
   of its owner (g_saved_mission_flags, indexed by the byte at +0xB0 and g_current_map_index) has bit 7 set; otherwise
   it takes twice the size at +0x24 of its type record, sets or clears bit 15 of its flags at +0x34
   by math_random_int_below(2), starts state 1 and draws the block's two phases (+4 and +0x14) with
   math_random_angle. Kind 1 keeps its slot record (the index at +0x18 of the block) alive, eases the
   block's float at +0xC to 0 or 1 by whether vec_distance_xy puts the actor farther than 64.0 from
   g_camera_eye_l02, registers DrawWavyBeamToTarget while it is nonzero, and when the entity found by
   moby_get_hit (a record whose halfword at +0xAA is 0x9C8) is within 5.0 starts state 2 and gives
   the slot up. Kind 2 only runs the common tail, which steps the two phases (FastAddRotations), puts
   0.5 * sin(phase) + the base at +8 into the actor's float at +0x18 and runs the counter at +0x10
   down by 1/15, wrapping it into [-1, 1]. The first slot lookup is a separate block-local pointer
   from the one in the state-2 arm (retail keeps them in different registers). */
/* A floating object that bobs up and down and draws a wavy beam to another object. It stops when something of a certain kind touches it. */
void beam_emitter_update(Moby *moby) {
    MaktarBeamEmitterVars *vars = moby->pvars;
    Impact *hitRecord;
    Moby *hitOwner;
    s32 slot;
    float value;

    switch (moby->state) {
    case 0:
        if (MISSION_IS_DONE(moby->mission)) {
            DeleteMoby(moby);
            return;
        }
        moby->scale = moby->pclass->scale * 2.0f;
        if (math_random_int_below(2))
            moby->flags |= MOBY_MIRRORED;
        else
            moby->flags &= 0x7FFF;
        moby_set_state(moby, 1, -1);
        vars->base_z = moby->position[2];
        vars->angle = math_random_angle();
        vars->angle_2 = math_random_angle();
        break;
    case 1:
        if (moby->in_view != 0)
            part_throw_front_sparks(moby);
        {

            if (g_sound_state.voices[vars->sound].moby != moby || g_sound_state.voices[vars->sound].state == 0)
                vars->sound = PlayMobySound(0, 4, moby);
        }
        value = vec_distance_xy(moby->position, g_camera_l02.pos);
        if (value > 64.0f)
            ApproachValue(&vars->power, 0.0f, PER_SEC(1));
        else
            ApproachValue(&vars->power, 1.0f, PER_SEC(1));
        if (vars->power != 0.0f)
            gfx_add_draw_callback_first(DrawWavyBeamToTarget, moby);
        hitRecord = moby_get_hit(moby, 0x10000, 0);
        if (hitRecord != 0) {
            hitOwner = hitRecord->source;
            if (hitOwner != 0 && hitOwner->oclass == MOBY_CLASS_COUNTDOWN_EXPLOSIVE &&
                fast_vec_dist(moby->position, hitOwner->position) < 5.0f) {
                g_beam_emitter_id = 0xFFFF;
                moby_set_state(moby, 2, -1);
                moby->flags = (moby->flags | 0x41) & 0xEFFF;
                moby->collision = 0;
                slot = vars->sound;
                if (slot != -1) {

                    if (g_sound_state.voices[slot].moby == moby && g_sound_state.voices[slot].state != 0)
                        snd_stop_voice(slot);
                }
                vars->sound = -1;
            }
        }
        moby->hit_slot = 0xFF;
        break;
    case 2:
        break;
    }
    vars->angle = FastAddRotations(vars->angle, DEG_PER_SEC(200));
    vars->angle_2 = FastAddRotations(vars->angle_2, -PER_SEC(DEG(360)));
    moby->position[2] = FastSin(vars->angle) * 0.5f + vars->base_z;
    value = vars->fall + -PER_SEC(4);
    vars->fall = value;
    if (value > 1.0f)
        vars->fall = value - 1.0f;
    else if (value < -1.0f)
        vars->fall = value + 1.0f;
}

/* The effect's tuning, four resident tables copied onto the stack: the spread and fall speed of
   the sparks, the two sizes, the two colours and the two byte ranges of the kind. */
typedef struct { float f[4]; } SparkRange;
typedef struct { float f[2]; } SparkSizes;
typedef struct { int i[2]; } SparkColours;
typedef struct { u8 b[4]; } SparkKinds;
extern SparkRange g_spark_range_2_l02;
extern SparkSizes g_spark_sizes;
extern SparkColours g_spark_colours;
extern SparkKinds g_spark_kinds;
extern void *part_spawn_hero_relative(void *, void *, int, float, int, int, int);

/* Throws two sparks from a point 1.5 in front of the actor (carried by the matrix at +0xC0, then
   moved to the position at +0x10): the first with a velocity drawn between the first two range
   words per frame (no spread in this level's table), the second from a random point within 1.5
   of the first, falling at a speed drawn between the last two. */
/* Throws two small sparks from a point in front of the object. */
void part_throw_front_sparks(Moby *moby) {
    SparkRange range = g_spark_range_2_l02;
    SparkSizes sizes = g_spark_sizes;
    SparkColours colours = g_spark_colours;
    SparkKinds kinds = g_spark_kinds;
    float velocity[4];
    float front[4];
    float spot[4];

    *(VecQuad *)front = 0;
    front[2] = 1.5f;
    matrix_mul_vec3(front, front, moby->rot_rows);
    FastVecAdd(front, front, moby->position);
    vec_random_direction(velocity, range.f[0] * PER_SEC(1), range.f[1] * PER_SEC(1));
    part_spawn_hero_relative(front, velocity, colours.i[0], sizes.f[0], (u8)math_random_int_range(kinds.b[0], kinds.b[1]), (u8)math_random_int_below(0xFF), 0);
    vec_clear_128(velocity);
    vec_random_direction(spot, 0.0f, 1.5f);
    FastVecAdd(spot, spot, front);
    velocity[2] = -(math_random_float_range(range.f[2], range.f[3]) * PER_SEC(1));
    part_spawn_hero_relative(spot, velocity, colours.i[1], sizes.f[1], (u8)math_random_int_range(kinds.b[2], kinds.b[3]), (u8)math_random_int_below(0xFF), 0);
}

extern int g_spark_burst_colors_a[2] __attribute__((sda));
extern int g_spark_burst_colors_b[2] __attribute__((sda));

/* Throws twenty sparks from a point built from the actor's transform (+0x10) and its vectors at
   +0xC0 and +0xE0. Each one flies along a random mix of the vectors at +0xC0, +0xD0 and +0xE0 at
   a speed drawn between lo and hi, with a random size, two colours blended from the level's two
   colour pairs and a small downward pull. Retail negates its constant at run time neg.s, so k
   stays a variable. */
/* Throws a burst of twenty sparks from behind the object, each with its own speed, size and colour. */
void part_throw_spark_burst(Moby *moby, float lo, float hi) {
    float offset[4];
    float origin[4];
    float upSpread[4];
    float sideSpread[4];
    float velocity[4];
    float pull[4];
    int i;
    float scale;
    int partA, partB, partC;
    int colorA, colorB;
    float k = PER_SEC_SQ(5);

    FastVecScale(offset, moby->rot_rows[2], 1.75f);
    FastVecAdd(origin, offset, moby->position);
    FastVecScale(offset, moby->rot_rows, -0.5f);
    FastVecAdd(origin, offset, origin);
    i = 19;
    do {
        vec_scale_to_length(sideSpread, moby->rot_rows[1], math_random_float_range(-1.0f, 1.0f));
        vec_scale_to_length(upSpread, moby->rot_rows[2], math_random_float_range(-0.15f, 1.0f));
        FastVecAdd(velocity, moby->rot_rows, sideSpread);
        FastVecAdd(velocity, velocity, upSpread);
        vec_scale_to_length(velocity, velocity, math_random_float_range(lo, hi));
        scale = math_random_float_range(0.5f, 1.5f);
        partA = FloatToInt(scale * 10.0f);
        partB = FloatToInt(scale * 30.0f);
        partC = FloatToInt(scale * 7.0f);
        velocity[3] = math_random_float_range(0.2f, 0.6f);
        vec_clear_128(pull);
        pull[2] = -k * (float)(partA + partB + partC);
        FastVecAdd(pull, pull, velocity);
        pull[3] = 0.01f;
        colorA = FastTweenColor(g_spark_burst_colors_a[0], g_spark_burst_colors_a[1], math_random_float_range(0.0f, 1.0f));
        colorB = FastTweenColor(g_spark_burst_colors_b[0], g_spark_burst_colors_b[1], math_random_float_range(0.0f, 1.0f));
        part_spawn_trail(origin, velocity, pull, colorA, colorB, partA, partB, partC, 0x1003C);
    } while (--i >= 0);
}

typedef struct SparkPodPair {
    float a;
    float b;
} SparkPodPair;

extern const SparkPodPair g_spark_pod_sizes_a;
extern const SparkPodPair g_spark_pod_sizes_b;
extern const VecQuad g_spark_pod_colors[2];
extern s32 g_hovering_object_count __attribute__((sda));
extern void *part_spawn_object_following_effect(void *, void *, int, float, int, int, float, int, int, int);
extern void SpawnTintedEffects(void *, void *, float, int, int, void *, float, float, u32, float, void *);
extern void part_throw_spark_fan(u8 *, float, float);

/* A small object that waits to be hit. When it is hit it bursts with a flash and sparks, and then goes away. */
void spark_pod_update(Moby *moby) {
    SparkPodVars *state = moby->pvars;
    SparkPodPair sizesA = g_spark_pod_sizes_a;
    SparkPodPair sizesB = g_spark_pod_sizes_b;
    VecQuad colors[2];
    float localOffset[4] __attribute__((aligned(16)));
    float flashPoint[4] __attribute__((aligned(16)));
    float flashStep[4] __attribute__((aligned(16)));

    colors[0] = g_spark_pod_colors[0];
    colors[1] = g_spark_pod_colors[1];
    switch (moby->state) {
    case 0:
        *(VecQuad *)localOffset = 0;
        localOffset[2] = 4.0f;
        part_spawn_object_following_effect(localOffset, moby, 0x28208080, 409500.0f, -1, 0, 0.0f, -1, 0, 0x60);
        part_spawn_object_following_effect(localOffset, moby, 0x20208080, 367500.0f, -1, 1, 0.75f, -1, 0, 0x60);
        if (state->unbreakable != 0)
            g_hovering_object_count = g_hovering_object_count - 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0 && state->unbreakable == 0) {
            g_hovering_object_count = g_hovering_object_count - 1;
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = 0xFF;
        break;
    case 2:
        part_explode_object_into_pieces(moby, colors, &sizesB, &sizesA, 0xB, 0, 1, 5, 0xFFFF, 0xFF, 0);
        part_spawn_scaled_bolts(moby, 1, 4.0f);
        *(VecQuad *)localOffset = 0;
        localOffset[1] = -PER_SEC(6);
        localOffset[2] = PER_SEC(3);
        matrix_mul_vec3(localOffset, localOffset, moby->rot_rows);
        cam_moby_create(moby, 1, moby->oclass, 1, moby->position, moby->rot, localOffset, 0xFF, 0.0f, 15.0f);
        *(VecQuad *)flashPoint = 0;
        flashPoint[1] = 0.2f;
        flashPoint[2] = 4.3f;
        matrix_mul_vec3(flashPoint, flashPoint, moby->rot_rows);
        FastVecAdd(flashPoint, flashPoint, moby->position);
        *(VecQuad *)flashStep = 0;
        flashStep[1] = PER_SEC(3);
        flashStep[2] = PER_SEC(1.5f);
        matrix_mul_vec3(flashStep, flashStep, moby->rot_rows);
        SpawnTintedEffects(moby, flashPoint, 0.25f, 4, 1, flashStep, 5.0f, 0.5f, 0x50404040, 1.0f, 0);
        part_throw_spark_fan(moby, PER_SEC(1), PER_SEC(14));
        DeleteMoby(moby);
        break;
    }
}

/* restarts the shared effect object the level keeps at 0x1BE200 */
/* Resets and re-arms the level's shared effect object so its effect starts again. */
void level_reset_effect_object(void) {
    ScenePlaybackState *p = &g_scene_playback_state_l02;

    boss_draw_joint_glow_facing_cam(p->objects[3], 0);
    boss_draw_joint_glow_facing_cam(p->objects[3], 1);
    boss_draw_joint_glow(p->objects[3], 5);
    boss_draw_joint_glow(p->objects[3], 6);
    boss_draw_joint_four_glow(p->objects[3]);
    boss_draw_joint_four_glow_facing_cam(p->objects[3]);
}

extern void path_draw_nearest_record_quad(u8 *);
extern void DrawRadialQuadEffect(u8 *);
extern int g_current_game_mode_l02 __attribute__((sda));
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern char g_stage_draw_callback[];
extern int g_stage_controller_data[];

typedef struct { u8 pad00[0x78]; int w78; u8 pad7C[0xB8 - 0x7C]; int wB8; } L02_Part;
typedef struct { u8 pad00[4]; int ent; int armed; int ent2; } L02_CtlState;
typedef struct { u8 pad00[0x6C]; float f6C; } L02_EntVars;
typedef struct {
    u8 pad00[0x10];
    float pos[4];
    u8 pad20[0x34 - 0x20];
    u16 flags;
    u8 pad36[0x43 - 0x36];
    u8 b43;
    u8 pad44[0x48 - 0x44];
    int w48;
    u8 pad4C[0x68 - 0x4C];
    L02_EntVars *vars;
    u8 pad6C[0xD0 - 0x6C];
    float dir[4];
    u8 padE0[0x100 - 0xE0];
} L02_Ent;

/* Controller of the level's moving entity (state byte at +0x20; the words at +0x4 and +0xC of
   its state name two entities of the table g_moby_pool_start_l02). State 0 shows it (byte +0x30 = 0xFF),
   clears the armed word at +0x8 and goes to state 1. State 1 follows g_current_game_mode_l02: when it is 2
   the mode of the level block g_scene_playback_state_l02 decides. Mode 0 hands DrawRadialQuadEffect and the
   handler at g_stage_draw_callback to the second entity and path_draw_nearest_record_quad to itself, and once
   (anim_start_blended resets the entity's mode first) pushes the first entity by -2 along its +0xD0
   axis. Mode 1 hands the two handlers to the second entity. Mode 6 does that too, then sets that
   entity's float at +0x6C to 100.0 and its flag 2, writes the colour 0x40FF00EA to three words of
   g_stage_controller_data and to the part at +0x198 of the block, and hands level_reset_effect_object to itself.
   With g_current_game_mode_l02 not 2 it undoes the push (+2 along the axis) and clears the armed word. */
/* Controller that switches a moving object and a nearby effect on or off depending on the current stage of the level. */
void stage_controller_update(Moby *moby) {
    L02_CtlState *vars = moby->pvars;
    ScenePlaybackState *level;
    Moby *target;
    float push[4];
    int color;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby->state = 1;
        vars->armed = 0;
        break;
    case 1:
        if (g_current_game_mode_l02 != 2) {
            if (vars->armed != 0) {
                target = &g_moby_pool_start_l02[vars->ent];
                vars->armed = 0;
                if (target->next_seq != 0) {
                    anim_start_blended(target, 0, 0, 0);
                    *(int *)&target->anim_speed = 0;
                }
                vec_scale_to_length(push, target->rot_rows[1], 2.0f);
                FastVecAdd(target->position, target->position, push);
            }
        } else {
            level = &g_scene_playback_state_l02;
            if (level->selected == 0) {
                gfx_add_draw_callback_first(DrawRadialQuadEffect, &g_moby_pool_start_l02[vars->ent2]);
                gfx_add_draw_callback_first(g_stage_draw_callback, &g_moby_pool_start_l02[vars->ent2]);
                gfx_add_draw_callback_first(path_draw_nearest_record_quad, moby);
                if (vars->armed == 0) {
                    target = &g_moby_pool_start_l02[vars->ent];
                    vars->armed = 1;
                    if (target->next_seq != 1) {
                        anim_start_blended(target, 1, 7, 0);
                        *(int *)&target->anim_speed = 0;
                    }
                    vec_scale_to_length(push, target->rot_rows[1], -2.0f);
                    FastVecAdd(target->position, target->position, push);
                }
            } else if (level->selected == 1) {
                gfx_add_draw_callback_first(DrawRadialQuadEffect, &g_moby_pool_start_l02[vars->ent2]);
                gfx_add_draw_callback_first(g_stage_draw_callback, &g_moby_pool_start_l02[vars->ent2]);
            } else if (level->selected == 6) {
                color = 0x40FF00EA;
                gfx_add_draw_callback_first(DrawRadialQuadEffect, &g_moby_pool_start_l02[vars->ent2]);
                gfx_add_draw_callback_first(g_stage_draw_callback, &g_moby_pool_start_l02[vars->ent2]);
                /* indexed, not `base + (n << 8)`: retail adds the shifted index first */
                ((L02_Ent *)g_moby_pool_start_l02)[vars->ent2].vars->f6C = 100.0f;
                ((L02_Ent *)g_moby_pool_start_l02)[vars->ent2].flags |= 2;
                g_stage_controller_data[0x250 / 4] = color;
                g_stage_controller_data[0x258 / 4] = color;
                g_stage_controller_data[0x254 / 4] = color;
                ((L02_Part *)level->objects[3])->wB8 = level->objects[4];
                gfx_add_draw_callback_first(level_reset_effect_object, moby);
                ((L02_Part *)level->objects[3])->w78 = color;
            }
        }
        break;
    }
}

extern CheckpointState g_level_checkpoint_l02;
extern u8 g_moby_kill_counts[];
extern int g_current_map_index __attribute__((sda));
/* sda in this -G0 unit keeps the address of the ring table one `la`, retail's adjacent `lui`/`addiu`
   in the last call's setup (a plain declaration splits it and the scheduler lifts the `lui`). */
extern Vec4 g_zero_vector_l02 __attribute__((sda));

/* A breakable placed in the world, numbered by the halfword at +0xB2. Whether it was broken before
   is kept in g_moby_kill_counts (one 1 KB table per planet, a 3-bit count in each nibble, the low bit of
   the number picking the nibble) and in a flag byte of its own. State 0 releases it when either
   says so, otherwise it goes to state 1. State 1 asks moby_get_hit what touches it: an actor of
   kind 0x9C8 breaks it (effect object 0xE43 started on it, the burst and the 0x3FFF ring, the
   count raised up to 7, the object released); with nothing there it only sets byte +0xA8 to 0xFF. */
/* A breakable object. A player attack destroys it, and the game remembers how many times it has been broken. */
void breakable_update_l02(Moby *moby) {
    Impact *hitRecord;
    Moby *hitOwner;
    Moby *breakEffect;
    int id;
    int id2;    /* state 1 reads the number again into a register of its own, as retail does */
    int count;

    switch (moby->state) {
    case 0:
        id = (u16)moby->uid;
        if (g_level_checkpoint_l02.mobys.gone[(s16)id] == 0) {
            count = KILL_COUNT_BYTE(id);
            if (id & 1)
                count = (count >> 4) & 7;
            else
                count = count & 7;
            if (count == 0) {
                moby_set_state(moby, 1, -1);
                break;
            }
        }
        DeleteMoby(moby);
        break;
    case 1:
        hitRecord = moby_get_hit(moby, 0x10000, 0);
        if (hitRecord != 0 && (hitOwner = hitRecord->source) != 0 && hitOwner->oclass == MOBY_CLASS_COUNTDOWN_EXPLOSIVE) {
            breakEffect = CreateMoby(0xE43 /* moby class 3651 */);
            if (breakEffect != 0)
                moby_init_child_from_parent(breakEffect, moby);
            part_spawn_masked_debris(moby, 0x3FFF, &g_zero_vector_l02, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
            PlayMobySound(0, 0, moby);
            id2 = (u16)moby->uid;
            if (id2 & 1) {
                if (((KILL_COUNT_BYTE(id2) >> 4) & 7) != 7)
                    KILL_COUNT_BYTE(id2) += 0x10;
            } else {
                if ((KILL_COUNT_BYTE(id2) & 7) != 7)
                    KILL_COUNT_BYTE(id2) += 1;
            }
            DeleteMoby(moby);
        } else {
            moby->hit_slot = 0xFF;
        }
        break;
    }
}

/* rac1-decomp src/core/00118A40.c: func_00119100 */
/* Takes an argument its callers pass (e.g. _close_r) and ignores
   it; an unused parameter costs no codegen. */
/* Always returns -1, whatever it is given. */
int return_minus_one(int unusedArg) {
    return -1;
}

/* Runs one engine routine (object_reset_type_and_free) and does nothing else. */
void engine_call_wrapper(void) {
    object_reset_type_and_free();
}
