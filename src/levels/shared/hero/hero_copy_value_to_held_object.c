#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/hero_state.h"
#include "structs/particle.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "pvars/bot.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/timed_effect.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/render.h"
#include "structs/camera.h"

extern f32 ApproachValue(void *value, float target, float step);
extern float FastDiffRots(float, float);
extern int fast_dec_word_timer(void *);
extern float fast_subtract_rotations(float, float);

typedef union { int quad __attribute__((mode(TI))); struct { float x, y, z, w; } f; } HopVector;
/* Player (Ratchet) state block in the level's data, reached through g_hero_l03. */
extern int g_spherical_world_l03[] __attribute__((sda));
extern float g_hero_camera_speed_params[] __attribute__((sda));
extern CameraSystem g_camera_l03;
extern void hero_build_move_impulse(float, float);
extern void hero_approach_speed(float, float);
extern void cam_set_view_space_vector_length(void *, void *, float);
extern void cam_offset_point_by_side_direction(void *, void *, float);
extern void hero_steer_heading(int, float, float, float);
extern void hero_approach_velocity(float);
extern void cam_set_view_space_height(void *, void *, float);
extern float math_approach_with_velocity(float *, float, float *, float, float, float, int);
extern void hero_start_pose_offset(float, float, float);
extern float cam_get_view_space_vector_length(void *);

/* Object (moby) header: its state pointer and class id. */

/* Particle record returned by SpawnSpinningSparkParticle; its payload follows at 0x20. */
typedef struct {
    unsigned char pad_0[4];
    int mode;
    unsigned char pad_8[2];
    unsigned char alpha;
    unsigned char alpha_copy;
} ParticlePayload;

/* Particle emitter inputs; the two register banks retain their EE argument order. */
extern Vec4 g_zero_vector_l03 __attribute__((sda));
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, unsigned int, int);

#define MACRO_ADDR __attribute__((section(".sdata")))

extern int level_camera_callback_count MACRO_ADDR;

extern int level_camera_callbacks[];

extern void SetHeroMode(int, int, void *);

extern int route_query_graph_heading(void *, void *, int, void *, void *, void *, float, float);

/* hero_place_held_object_in_front is in its dedicated zero-vector profile unit. */

/* Copies a value from the hero into the object the hero is holding, when the hero has one. */
void hero_copy_value_to_held_object(void) {
    Hero *hero = &g_hero;

    if (hero->grind_rolls != 0 && hero->rail_switching == 0)
        *(float *)(*(unsigned char **)((char *)hero + 0x2290) + 0xF4) = hero->grind_roll;
}

extern float math_spring_float_to_goal(float *, float *, float, float, float, float);

/* Picks target values for the hero's camera settings from the hero's state, then eases the current values toward them. */
void cam_update_hero_targets(void) {
    switch (g_hero.vehicle_mode) {
    case 0:
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
        break;
    case 1:
        g_hero.capsule_top_target = 0.59999996f;
        g_hero.capsule_bottom_target = 0.45000002f;
        g_hero.capsule_radius_target = 0.3f;
        break;
    }
    {
        Hero *hero = &g_hero;
        if (hero->state.control_mode == HERO_MODE_JUMP) {
            if (hero->takeoff_frame < hero->state_timer && !hero->past_jump_apex)
                hero->capsule_bottom_target = hero->jump_capsule_bottom;
        } else if (hero->state.current == HERO_STATE_FALL) {
            hero->capsule_bottom_target = 0.5f;
        } else if (hero->state.current == HERO_STATE_CROUCH) {
            hero->capsule_top_target = PER_SEC(21);
        } else if (hero->state.current == HERO_STATE_FREEZE_IN_WATER) {
            hero->capsule_radius_target = 0.8f;
        }
    }
    if (!g_hero.wall_hit || g_hero.state.prev_control_mode == 0x12 ||
        g_hero.state.prev2_control_mode == 0x12 ||
        (!g_hero.vehicle_mode && g_hero.capsule_bottom < 0.53f) ||
        g_hero.state.control_mode == 0x11 || g_hero.in_water ||
        vec_distance_xy(g_hero.wall_contact_point, g_hero.motion.pos) > g_hero.capsule_radius * 0.5f) {
        float *values = &g_hero.capsule_top;
        Hero *hero = &g_hero;
        ApproachValue(values, hero->capsule_top_target, 0.02f);
        ApproachValue(values + 1, hero->capsule_bottom_target, 0.02f);
        math_spring_float_to_goal(values + 5, values + 6, hero->capsule_radius_target, 0.02f, 0.3f, PER_SEC(4));
    }
}

/* Per-state airborne steering of the player: velocity, facing and speed targets. */
void HeroUpdateHopVelocity(void) {
    HopVector temp;
    float step, scale;

    if (g_hero.state.current == 10) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(g_hero.motion.momentum, g_hero.move_impulse);
        g_hero.ground_speed = g_hero.motion.flat_speed;
        return;
    }

    if (g_hero.state.current == 0x10) {
        if (g_hero.state_timer > 0x36)
            ApproachValue(&g_hero.jump_gravity, PER_SEC_SQ(25), PER_SEC_SQ(7));
        if (g_hero.state_timer <= 0x36)
            g_hero.target_speed = g_hero.long_jump_speed;
        else
            g_hero.target_speed = PER_SEC(3.5f);
        hero_approach_speed(PER_SEC_SQ(44), 0.0125f);
        cam_set_view_space_vector_length(g_hero.motion.velocity, g_hero.motion.velocity, 0.0f);
        cam_offset_point_by_side_direction(g_hero.motion.velocity, g_hero.motion.velocity, g_hero.ground_speed);
        return;
    }

    if (g_hero.state.current == 0x1B) {
        if (g_hero.state_timer > 0x28) {
            hero_steer_heading(0, 0.04f, 0.2f, PER_SEC(DEG(860)));
            hero_approach_velocity(PER_SEC_SQ(20));
        }
        if (g_hero.anim_frame >= 13.0f && g_hero.anim_frame <= 30.0f) {
            if (g_hero.anim_frame > 27.0f)
                ApproachValue(&g_hero.ledge_jump_speed, 0.0f, PER_SEC_SQ(8));
            else
                ApproachValue(&g_hero.ledge_jump_speed, PER_SEC(2), PER_SEC_SQ(8));
        }
        temp.f.x = g_hero.ledge_jump_speed;
        temp.f.y = 0.0f;
        temp.f.z = FastVecDot(g_hero.motion.velocity, &g_hero.rot_matrix[8]);
        matrix_mul_vec3(g_hero.motion.velocity, &temp, &g_hero);
        return;
    }

    if (g_hero.state.current == 0x48) {
        if (g_hero.anim_frame >= 5.0f && g_hero.anim_frame <= 18.0f) {
            if (g_hero.anim_frame > 15.0f)
                ApproachValue(&g_hero.ledge_jump_speed, 0.0f, PER_SEC_SQ(8));
            else
                ApproachValue(&g_hero.ledge_jump_speed, PER_SEC_SQ(75), PER_SEC_SQ(8));
        }
        temp.f.x = g_hero.ledge_jump_speed;
        temp.f.y = 0.0f;
        temp.f.z = FastVecDot(g_hero.motion.velocity, &g_hero.rot_matrix[8]);
        matrix_mul_vec3(g_hero.motion.velocity, &temp, &g_hero);
        return;
    }

    if (g_hero.state.current == 0xB) {
        g_hero.motion.move_yaw = g_hero.takeoff_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.takeoff_forward);
        hero_steer_heading(0, 0.04f, 0.2f, DEG_PER_SEC(400));
        if (g_hero.high_jump_dir != 3)
            g_hero.ground_speed = g_hero.air_target_speed;
        else
            g_hero.ground_speed = 0.0f;
        if (g_hero.high_jump_strafes) {
            step = g_hero.stick_magnitude * PER_SEC(5);
            if (step < PER_SEC(2))
                step = PER_SEC(2);
            ApproachValue(&g_hero.high_jump_drift_speed, step, PER_SEC_SQ(37));
            g_hero.ground_speed = g_hero.motion.flat_speed;
        } else {
            if (g_hero.past_jump_apex && g_hero.past_apex_frames <= 11)
                ApproachValue(&g_hero.high_jump_drift_speed, 0.0f, PER_SEC_SQ(8));
            else
                ApproachValue(&g_hero.high_jump_drift_speed, 0.07f, PER_SEC_SQ(8));
        }
        if (!g_hero.gravity_mode) {
            g_hero.motion.velocity[0] = FastCos(g_hero.high_jump_drift_yaw);
            g_hero.motion.velocity[0] *= g_hero.high_jump_drift_speed;
            g_hero.motion.velocity[1] = FastSin(g_hero.high_jump_drift_yaw);
            g_hero.motion.velocity[1] *= g_hero.high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(&temp, g_hero.high_jump_dir_vec, g_hero.high_jump_drift_speed);
            cam_set_view_space_height(&temp, &temp, 0.0f);
            cam_set_view_space_vector_length(g_hero.motion.velocity, g_hero.motion.velocity, 0.0f);
            FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &temp);
        }
        if (!g_hero.gravity_mode && !g_hero.high_jump_strafes) {
            scale = g_hero.air_target_speed * FastSin(FastDiffRots(g_hero.takeoff_yaw, g_hero.high_jump_drift_yaw));
            g_hero.motion.velocity[0] += FastCos(g_hero.takeoff_yaw) * scale;
            g_hero.motion.velocity[1] += FastSin(g_hero.takeoff_yaw) * scale;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(g_hero.motion.momentum, g_hero.move_impulse);
        return;
    }

    if (g_hero.state.current == 0x11) {
        g_hero.motion.move_yaw = g_hero.wall_jump_plane[3];
        qcopy(g_hero.motion.move_dir, g_hero.wall_jump_plane);
        if (g_hero.state_timer > 9)
            hero_steer_heading(-1, 0.042f, 0.2f, PER_SEC(DEG(680)));
        if (g_hero.state_timer > 8) {
            if (!g_hero.magnet_mode) {
                g_hero.motion.velocity[0] = FastCos(g_hero.motion.move_yaw) * PER_SEC(4.9f);
                g_hero.motion.velocity[1] = FastSin(g_hero.motion.move_yaw) * PER_SEC(4.9f);
            } else {
                cam_set_view_space_vector_length(g_hero.motion.velocity, g_hero.motion.velocity, 0.0f);
                vec_scale_to_length(&temp, g_hero.motion.move_dir, PER_SEC(4.9f));
                FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &temp);
            }
        }
        g_hero.ground_speed = g_hero.motion.flat_speed;
        return;
    }

    if (g_hero.state.current == 0x81 && !g_spherical_world_l03[0]) {
        hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
        g_hero.ground_speed = 0.0f;
        return;
    }

    if (g_hero.state.current == 0x2C) {
        float angle = g_hero.motion.rot[2];
        float delta;

        g_hero.motion.yaw_error = math_approach_with_velocity(&angle, g_hero.motion.move_yaw, &g_hero.motion.yaw_rate, 0.018f, 0.2f, PER_SEC(DEG(420)), 0);
        delta = fast_subtract_rotations(angle, g_hero.motion.rot[2]);
        hero_start_pose_offset(0.0f, 0.0f, delta);
    } else {
        float oldAngle = g_hero.motion.move_yaw;

        qcopy(&temp, g_hero.motion.move_dir);
        if (g_hero.locked_on) {
            g_hero.motion.move_yaw = g_camera_l03.rot[2];
            qcopy(g_hero.motion.move_dir, g_camera_l03.matrix[0]);
        }
        hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
        if (g_hero.locked_on) {
            g_hero.lock_yaw = oldAngle;
            qcopy(g_hero.lock_dir, &temp);
            g_hero.motion.move_yaw = oldAngle;
            qcopy(g_hero.motion.move_dir, g_hero.lock_dir);
        }
    }

    hero_build_move_impulse(0.7f, 0.0f);
    qcopy(g_hero.motion.momentum, g_hero.move_impulse);

    step = PER_SEC_SQ(20);
    if (g_hero.target_speed < g_hero_camera_speed_params[0] * 0.0033333336f) {
        if (g_hero.state.control_mode == 2) {
            float brake = g_hero.stickless_decel;
            float angle = cam_get_view_space_vector_length(g_hero.motion.velocity);

            ApproachValue(&angle, 0.0f, brake);
            cam_set_view_space_vector_length(g_hero.motion.velocity, g_hero.motion.velocity, angle);
            return;
        }
        if (g_hero.on_no_walk_moby)
            step = PER_SEC_SQ(11);
        else
            step = g_hero.jump_blocked_ahead ? PER_SEC_SQ(2) : PER_SEC_SQ(8);
    }

    hero_approach_velocity(step);
}

/* rac1-decomp src/overlays/shared/camera_001FC308.c: func_L02_001FC308 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay/camera/001fc008.c, FUN_L02_001fc008. */
/* Remembers an id in a list of up to 16, unless it is already there. */
void register_camera_update_callback(int id) {
    int i;

    if (level_camera_callback_count < 16) {
        for (i = 0; i < level_camera_callback_count; i++) {
            if (id == level_camera_callbacks[i]) {
                return;
            }
        }
        level_camera_callbacks[level_camera_callback_count++] = id;
    }
}

ASM_FUNC("asm/levels", scale_matrix_rows);

/* Emits two particle groups scaled by the object's transformed basis length. */
void EmitScaledObjectParticles(Moby *object)
{
    float matrix[16], point[4], velocity[4];
    float weight, radius, energy;
    short type = object->oclass;

    if ((type != 0x2EE /* moby class 750 */ && type != 0xCE0 /* moby class 3296 */) || object == 0)
        return;

    moby_transform_joint_point(object, 0, matrix);
    weight = FastVecLength(matrix) * 0.97465885f;
    if (weight > 1.0f)
        weight = 1.0f;
    energy = weight * 44000.0f + 6000.0f;
    radius = weight * 0.02f + 0.01f;
    vec_scale_to_length(velocity, matrix + 8, weight * -0.025f + -0.025f);

    /* Larger smoke puffs with random spin. */
    {
        int i;
        short duration;
        int mode;
        unsigned char alpha;

        duration = 6;
        mode = 2;
        alpha = 0x50;
        FastVecAdd(point, matrix + 12, velocity);
        i = 1;
        do {
            Particle *particle;
            int spin;

            spin = math_random_int_below(16);
            if (math_random_int_below(2))
                spin = -spin;
            particle = SpawnSpinningSparkParticle(point, radius, 1.0f, 0.75f, spin, &g_zero_vector_l03, energy, 0x503030FF, 0);
            if (particle != 0) {
                ParticlePayload *payload = &particle->data;

                particle->timer = duration;
                payload->mode = mode;
                payload->alpha = alpha;
                payload->alpha_copy = (*(unsigned char *)(&particle->timer));
            }
            i--;
        } while (i >= 0);
    }

    energy = weight * 25000.0f + 5000.0f;
    radius = weight * PER_SEC(0.9f) + 0.01f;
    vec_scale_to_length(velocity, matrix + 8, weight * -PER_SEC(0.9f) + -0.01f);

    /* Smaller, short-lived sparks. */
    {
        short duration;
        int mode;
        unsigned char alpha;

        duration = 2;
        mode = 2;
        alpha = 0x7F;
        FastVecAdd(point, matrix + 12, velocity);
        {
            int j;

            j = 4;
            do {
                Particle *particle;

                particle = SpawnSpinningSparkParticle(point, radius, 1.0f, 1.0f, 16, &g_zero_vector_l03, energy, 0x7FFFFFFF, 0);
                if (particle != 0) {
                    ParticlePayload *payload = &particle->data;

                    particle->timer = duration;
                    particle->spin = math_random_int_below(255);
                    payload->mode = mode;
                    payload->alpha = alpha;
                    payload->alpha_copy = (*(unsigned char *)(&particle->timer));
                }
                j--;
            } while (j >= 0);
        }
    }
}

/* Starts an effect only when the entry is in use and the check on it passes. */
/* rac1-decomp src/overlays/shared/effect_particle_updates.c: update_number_particle() */
void part_start_effect_if_active(Particle *part) {
    if (part->timer != -1) {
        if (FastDecTimer(&part->timer) != 0) {
            part_kill(part);
        }
    }
}

/* Sets up an effect record with the same value in its first four slots and default scales. */
void part_l03_init_effect_record(unsigned char *effect, int param_a, int param_b, int fill_value) {
    WorldQuad *record = effect;
    int value = fill_value;

    gfx_init_quad_packet_state(effect, param_a, param_b, 0x80);
    record->colors[3] = value;
    record->colors[2] = value;
    record->colors[1] = value;
    record->colors[0] = value;
    *(int *)((char *)record + 0x50) = 0;
    *(int *)((char *)record + 0x54) = 0;
    *(int *)((char *)record + 0x58) = 0;
    record->uv[1][1] = 1.0f;
    record->uv[2][0] = 1.0f;
    *(int *)((char *)record + 0x64) = 0;
    record->uv[3][0] = 1.0f;
    record->uv[3][1] = 1.0f;
    record->clamp = GS_CLAMP_EDGE;
}

extern void vec_average_list(void *, void *, int);
extern float (*g_paths_l03[])[4];

/* Adjusts each vertex of the object's groups relative to a computed centre, then offsets it by the state vector. */
void moby_recenter_group_vertices(Moby *object)
{
    float center[4];
    TimedEffectVars *state = object->pvars;
    float (**table)[4] = g_paths_l03;
    float (*vertices)[4];
    int i, j;

    for (i = 0; i < 4; i++) {
        vertices = table[state->groups[i]];
        if (vertices != 0) {
            vec_average_list(center, vertices, state->count);
            for (j = 0; j < state->count; j++) {
                FastVecSub(vertices + j + 1, vertices + j + 1, center);
                FastVecAdd(vertices + j + 1, vertices + j + 1, state->origin);
            }
        }
    }
}

/* Fires a trigger on the object when the hero is standing close to it. */
void moby_trigger_when_hero_near(unsigned char *object) {
    Hero *hero = &g_hero;

    if (hero->vehicle_mode == HERO_AS_RATCHET)
        if (fast_vec_dist(&hero->motion, object + 0x10) < 1.7f)
            SetHeroMode(1, 0x3F, object);
}

/* Returns true when the object is in state 1. */
int moby_l03_is_state_one(unsigned char *object) { return object[0x20] == 1; }

float bot_compute_speed_from_turn(unsigned char *);

/* Asks where a bot should go next and moves it that way, returning the result of the check. */
int bot_move_toward_waypoint(Moby *object, int index, int use_extra) {
    BotVars *state = object->pvars;
    float extra = 0.0f;
    float out;
    int result;

    if (use_extra != 0)
        extra = bot_compute_speed_from_turn(object);
    result = route_query_graph_heading((void *)state->route, object->position, index, &out, &state->route_start, &state->route_end, extra,
                    state->move.radius);
    moby_step_controller(object, index, out);
    return result;
}

/* The level's own copy of the object's tilt routine (moby_aim_body_toward_point), at another address
   in every level that has it. */
extern void ref_L03_003C4BD8_00(unsigned char *, void *);

/* The position the tilt is measured from: a four-float vector in the boot's resident data. */

/* Every so often picks a new random head tilt for the bot, or makes it look toward a fixed point. */
void bot_update_head_tilt(Moby *object) {
    BotVars *state = object->pvars;
    float tilt_yaw;
    float tilt_pitch;
    int look_at_point;

    if (fast_dec_word_timer(state->unk_384) != 0) {
        if (object->behavior == 2) {
            *(float *)&state->unk_384[4] = math_random_signed_float_range(5.0f, 60.0f) * 0.017453294f;
            *(float *)&state->unk_384[8] = math_random_float_range(-20.0f, 0.0f) * 0.017453294f;
            *(int *)state->unk_384 = math_random_int_range(30, 45);
            *(int *)&state->unk_384[12] = 0;
        } else {
            *(float *)&state->unk_384[4] = math_random_signed_float_range(5.0f, 20.0f) * 0.017453294f;
            *(float *)&state->unk_384[8] = math_random_float_range(-15.0f, 5.0f) * 0.017453294f;
            look_at_point = (math_random_int_below(4) == 0);
            *(int *)&state->unk_384[12] = look_at_point;
            if (look_at_point) {
                *(int *)state->unk_384 = math_random_int_range(180, 300);
            } else {
                *(int *)state->unk_384 = math_random_int_range(60, 120);
            }
        }
    }

    if (*(int *)&state->unk_384[12] != 0) {
        ref_L03_003C4BD8_00(object, g_hero.motion.body_center);
    } else {
        tilt_yaw = *(float *)&state->unk_384[8];
        tilt_pitch = *(float *)&state->unk_384[4];
        /* This cc1 emits the two pairs of stores in the opposite order to the source, so the
           pair at 0x324 comes first here to land them at 0x2A4 as the retail has them. */
        state->body_turn.goal[1] = tilt_yaw;
        state->body_turn.goal[2] = tilt_pitch;
        state->head_turn.goal[1] = tilt_yaw;
        state->head_turn.goal[2] = tilt_pitch;
    }
}

/* The level's entity table base, the group count and the table of group id lists (in the
   resident image: the list of group g ends after its first entry with bit 15 set). */
extern Moby *g_moby_pool_start_l03 __attribute__((sda));

extern int g_moby_group_count_l03[] __attribute__((sda));

extern unsigned short *g_moby_group_lists_l03[];

/* Returns the entity nearest to the object, within 15.0, among its eight groups, that has bit 12
   of its flags at 0x34 set, a value of 5 at 0x46 of the record at 0x24, a height (at 0x18)
   within 1.5 of the object's and that route_check_points accepts, or 0. */
unsigned char *moby_find_nearest_tilt_target(Moby *object) {
    BotVars *vars = object->pvars;
    unsigned short *id_list;
    Moby *entity;
    Moby *best = 0;
    float best_distance = 15.0f;
    float distance;
    int i;

    for (i = 0; i < 8; i++) {
        for (id_list = g_moby_group_lists_l03[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_moby_group_count_l03[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == g_moby_group_lists_l03[vars->ids[i]]);
             id_list++) {
            entity = &g_moby_pool_start_l03[*id_list & 0x7FFF];
            if (entity == 0)
                break;
            if (entity->state == MOBY_FREE)
                continue;
            if (entity->state == MOBY_DELETED)
                continue;
            if (entity->flags & 0x1000) {
                if (entity->pclass->type == 5) {
                    if (math_fabs(object->position[2] - entity->position[2]) < 1.5f) {
                        if (route_check_points(vars->route, object->position, entity->position)) {
                            distance = vec_distance_xy(object->position, entity->position);
                            if (distance < best_distance) {
                                best_distance = distance;
                                best = entity;
                            }
                        }
                    }
                }
            }
        }
    }
    return best;
}

/* Returns the entity of class 0xEF9 nearest to the object, within 15.0, among its eight groups
   (moby_get_count_in_state_two and route_check_points must both accept it), or 0. */
unsigned char *moby_find_nearest_entity_a(Moby *object) {
    BotVars *vars = object->pvars;
    unsigned short *id_list;
    Moby *entity;
    Moby *best = 0;
    float best_distance = 15.0f;
    float distance;
    int i;

    for (i = 0; i < 8; i++) {
        for (id_list = g_moby_group_lists_l03[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_moby_group_count_l03[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == g_moby_group_lists_l03[vars->ids[i]]);
             id_list++) {
            entity = &g_moby_pool_start_l03[*id_list & 0x7FFF];
            if (entity == 0)
                break;
            if (entity->oclass == MOBY_CLASS_LINKED_DOOR) {
                if (moby_get_count_in_state_two(entity)) {
                    if (route_check_points(vars->route, object->position, entity->position)) {
                        distance = vec_distance_xy(object->position, entity->position);
                        if (distance < best_distance) {
                            best_distance = distance;
                            best = entity;
                        }
                    }
                }
            }
        }
    }
    return best;
}

extern unsigned int moby_check_against_stored_value(unsigned char *, unsigned char *);

/* Returns the first entity of class 0x97A, in the object's eight groups, that
   moby_check_against_stored_value finds near the object or near the player, or 0. The group table is reached
   through a local pointer: with its address computed once outside the loops, the walk's other
   constants (0x97A, 0xFF, the player's address) all fit loop.c's budget for moving invariants
   out of the walk, as in retail. */
unsigned char *moby_find_entity_nearby(Moby *object) {
    BotVars *vars = object->pvars;
    unsigned short **group_table = g_moby_group_lists_l03;
    unsigned short *id_list;
    Moby *entity;
    int i;

    for (i = 0; i < 8; i++) {
        for (id_list = group_table[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_moby_group_count_l03[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == group_table[vars->ids[i]]);
             id_list++) {
            entity = &g_moby_pool_start_l03[*id_list & 0x7FFF];
            if (entity == 0)
                break;
            if (entity->oclass == MOBY_CLASS_TOGGLING) {
                if (moby_check_against_stored_value(entity, object->position))
                    return entity;
                if (moby_check_against_stored_value(entity, g_hero.motion.pos))
                    return entity;
            }
        }
    }
    return 0;
}

/* Returns the entity of class 0xE87 or 0xE88 in state 1 nearest to the object, within 14.0,
   among its eight groups, or 0. */
unsigned char *moby_find_nearest_entity_b(Moby *object) {
    BotVars *vars = object->pvars;
    unsigned short *id_list;
    Moby *entity;
    Moby *best = 0;
    float best_distance = 14.0f;
    float distance;
    int i;

    for (i = 0; i < 8; i++) {
        for (id_list = g_moby_group_lists_l03[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_moby_group_count_l03[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == g_moby_group_lists_l03[vars->ids[i]]);
             id_list++) {
            entity = &g_moby_pool_start_l03[*id_list & 0x7FFF];
            if (entity == 0)
                break;
            if ((u16)entity->oclass == MOBY_CLASS_RISING || (u16)entity->oclass == 0xE88 /* moby class 3720 */) {
                if (moby_is_first_state(entity)) {
                    distance = vec_distance_xy(object->position, entity->position);
                    if (distance < best_distance) {
                        best_distance = distance;
                        best = entity;
                    }
                }
            }
        }
    }
    return best;
}

extern int moby_is_in_state_one(unsigned char *);

/* Returns the entity of class 0xB10, or of class 0xF4D that moby_is_in_state_one accepts (state 1),
   nearest to the object, within 10.0, among its eight groups (entities in state 0xFE or 0xFD are
   skipped), or 0. The group table goes through a local pointer, as in moby_find_entity_nearby: that is
   what leaves 0xFE out of loop.c's budget for hoisting the walk's constants, as in retail. */
unsigned char *moby_find_nearest_pickup_target(Moby *object) {
    BotVars *vars = object->pvars;
    unsigned short **group_table = g_moby_group_lists_l03;
    unsigned short *id_list;
    Moby *entity;
    Moby *best = 0;
    float best_distance = 10.0f;
    float distance;
    int class_id;
    int i;

    for (i = 0; i < 8; i++) {
        for (id_list = group_table[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_moby_group_count_l03[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == group_table[vars->ids[i]]);
             id_list++) {
            entity = &g_moby_pool_start_l03[*id_list & 0x7FFF];
            if (entity == 0)
                break;
            if (entity->state == MOBY_FREE)
                continue;
            if (entity->state == MOBY_DELETED)
                continue;
            class_id = entity->oclass;
            if (class_id == MOBY_CLASS_TIMED_STATE_EFFECT || class_id == MOBY_CLASS_SWING) {
                if (class_id == MOBY_CLASS_SWING && moby_is_in_state_one(entity) == 0)
                    continue;
                distance = vec_distance_xy(object->position, entity->position);
                if (distance < best_distance) {
                    best_distance = distance;
                    best = entity;
                }
            }
        }
    }
    return (unsigned char *)best;
}

typedef struct {
    unsigned char pad0[0x200];
    int ids[8];
    unsigned int ref220;
    unsigned char pad1[0x354 - 0x224];
    unsigned char *target;
} L03SeekState;

/* Picks the object's target or a nearer reachable entity (type 0x972) from its eight groups,
   then copies that entity's position to a1 (height set by coll_probe_ground_height_below) and its 0xF0 vector
   to a2. */
void ChooseVisibleGroupTarget(Moby *object, float *out_position, float *out_forward) {
    L03SeekState *vars = object->pvars;
    unsigned char *chosen;
    unsigned char *reachable;
    Moby *entity;
    unsigned short *id_list;
    float best_distance;
    float distance;
    float lifted[4] __attribute__((aligned(16)));
    int can_reach;
    int i;

    best_distance = fast_vec_dist(object->position, vars->target + 0x10);
    chosen = vars->target;
    if (route_check_points(vars->ref220, object->position, chosen + 0x10))
        reachable = vars->target;
    else
        reachable = 0;
    for (i = 0; i < 8; i++) {
        for (id_list = g_moby_group_lists_l03[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_moby_group_count_l03[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == g_moby_group_lists_l03[vars->ids[i]]);
             id_list++) {
            entity = &g_moby_pool_start_l03[*id_list & 0x7FFF];
            if (entity == 0)
                break;
            if (entity->oclass == MOBY_CLASS_BREAKABLE) {
                distance = vec_distance_xy(object->position, entity->position);
                if (distance < best_distance) {
                    qcopy(lifted, entity->position);
                    lifted[2] += 1.0f;
                    if (coll_test_point(lifted, 0, object, 0.5f) == 0) {
                        chosen = entity;
                        can_reach = route_check_points(vars->ref220, object->position, entity->position);
                        best_distance = distance;
                        if (can_reach)
                            reachable = chosen;
                    }
                }
            }
        }
    }
    if (reachable)
        chosen = reachable;
    qcopy(out_forward, chosen + 0xF0);
    qcopy_nc(out_position, chosen + 0x10);
    out_position[2] = coll_probe_ground_height_below(out_position, 0, 0.5f);
}

/* Works out a speed-like value from the bot's turn amount, capped, times its count. */
float bot_compute_speed_from_turn(unsigned char *object) {
    BotVars *vars = ((Moby *)object)->pvars;
    float amount = fast_arc_tan(vars->move.target_distance, 1.5f);
    float count;

    if (amount > 1.4959966f)
        amount = 1.4959966f;
    amount = amount * 0.2f;
    count = (float)vars->side;
    return amount * count;
}
