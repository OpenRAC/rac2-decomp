#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/muckdweller.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* muckdweller_fire_spit_shot_pal, the PAL copy of muckdweller_fire_spit_shot: the same C, where speeds and
   accelerations grow by 6/5, and particle lifetimes take PAL_FRAMES(x) for 50 Hz. */
extern s32 coll_sweep_from_object(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 coll_cast_object_line(void *, void *, void *, f32, s32, f32, s32, s32, s32);

void muckdweller_fire_spit_shot_pal(Moby *moby, s32 skip) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 acceleration[4] __attribute__((aligned(16)));
    f32 particle_pos[4] __attribute__((aligned(16)));
    MuckdwellerVars *state = moby->pvars;
    f32 angle, yaw, distance, height;
    u8 *particle;

    distance = vec_distance_xy(moby->position, state->aim.moby->position);
    height = state->aim.moby->position[2] - moby->position[2];
    angle = fast_subtract_rotations(fast_arc_tan(distance, height), moby->rot[1]);
    if (angle > DEG(20)) angle = DEG(20);
    else if (angle < -DEG(20)) angle = -DEG(20);
    angle = FastAddRotations(angle, moby->rot[1]);
    yaw = moby->rot[2];

    moby_transform_joint_to_world(moby, 0, pos);
    vec_scale_to_length(offset, moby->rot_rows, -0.4f);
    FastVecAdd(pos, pos, offset);
    vec_scale_to_length(offset, moby->rot_rows[2], 0.3f);
    FastVecAdd(pos, pos, offset);

    if (state->aim.moby->oclass == MOBY_CLASS_BURSTING_POD) {
        coll_sweep_from_object(moby, pos, 1.0f, 0x4000001, (f32)state->info.damage, 1.0f, 0, 1, 0);
        return;
    }

    particle = state->particle;
    if (particle) {
        if (particle[0] == 2 && particle[1] != 0x80) {
            distance = vec_distance_xy(pos, particle + 0x10);
            if (state->distance < distance) state->distance = distance;
        } else {
            state->particle = 0;
            state->distance = 3.0f;
        }
        vec_build_spherical_offset(end, state->distance, yaw, angle);
        FastVecAdd(end, end, pos);
        coll_cast_object_line(moby, pos, end, (f32)state->info.damage, 0x4000001, 1.0f, 0, 1, 0);
        coll_sweep_from_object(moby, end, 0.3f, 0x4000001, (f32)state->info.damage, 1.0f, 0, 1, 0);
    }
    if (skip) return;

    {
        s32 i, variant, life, size, duration;
        u32 color1, color2;
        Particle *spawned;

        velocity[3] = 0.2f;
        acceleration[3] = 1.0f;
        for (i = 0; i < 2; i++) {
            variant = rand() & 1;
            color1 = 0x50608040;
            color2 = 0x10608040;
            if (!variant && (rand() & 1)) {
                color1 = 0x30304020;
                color2 = 0x30304020;
            }
            qcopy(particle_pos, pos);
            particle_pos[0] += math_random_float_range(-0.18f, 0.18f);
            particle_pos[1] += math_random_float_range(-0.18f, 0.18f);
            particle_pos[2] += math_random_float_range(-0.18f, 0.18f);
            vec_build_spherical_offset(velocity, PAL_SPEED(0.15f), yaw, angle);
            velocity[2] += math_random_float_range(PAL_SPEED(PER_SEC_SQ(27)), PAL_SPEED(PER_SEC_SQ(33)));
            vec_build_spherical_offset(acceleration, PAL_SPEED(PER_SEC_SQ(30)),
                          FastAddRotations(yaw, math_random_float_range(-9.0f, 9.0f) * DEG(1)), angle);
            acceleration[2] += math_random_float_range(-PAL_SPEED(PER_SEC(1.8f)), -PAL_SPEED(PER_SEC(2.2f)));
            life = FloatToInt((math_random_float_range(2.0f, 4.0f) * 5.0f + 2.0f) * PER_SEC(10));
            size = FloatToInt((math_random_float_range(20.0f, 24.0f) * 5.0f + 2.0f) * PER_SEC(10));
            duration = FloatToInt((math_random_float_range(30.0f, 36.0f) * 5.0f + 2.0f) * PER_SEC(10));
            spawned = part_spawn_trail(particle_pos, velocity, acceleration, color1, color2,
                                    life, size, duration, -1);
            if (spawned) {
                if (!state->particle) state->particle = spawned;
                if (variant) spawned->blend = 0x48;
            }
        }
    }
    {
        s32 i, variant, life, size, duration;
        u32 color1, color2;
        Particle *spawned = 0;

        velocity[3] = 0.05f;
        acceleration[3] = 0.09f;
        for (i = 0; i < 3; i++) {
            variant = rand() & 1;
            color1 = 0x8050FF30;
            color2 = 0x3050FF30;
            if (!variant && (rand() & 1)) {
                color1 = 0x80306000;
                color2 = 0x30304000;
            }
            qcopy(particle_pos, pos);
            particle_pos[0] += math_random_float_range(-0.24f, 0.24f);
            particle_pos[1] += math_random_float_range(-0.24f, 0.24f);
            particle_pos[2] += math_random_float_range(-0.24f, 0.24f);
            vec_build_spherical_offset(velocity, PAL_SPEED(PER_SEC(10)),
                          FastAddRotations(yaw, math_random_float_range(-18.0f, 18.0f) * DEG(1)), angle);
            velocity[2] += math_random_float_range(PAL_SPEED(PER_SEC_SQ(21)), 0.015000001f);
            vec_build_spherical_offset(acceleration, PAL_SPEED(PER_SEC_SQ(30)),
                          FastAddRotations(yaw, math_random_float_range(-4.0f, 4.0f) * DEG(1)), angle);
            acceleration[2] += math_random_float_range(-PAL_SPEED(0.014f), -PAL_SPEED(PER_SEC(1.8f)));
            life = FloatToInt((math_random_float_range(2.0f, 4.0f) * 5.0f + 2.0f) * PER_SEC(10));
            size = FloatToInt((math_random_float_range(20.0f, 24.0f) * 5.0f + 2.0f) * PER_SEC(10));
            duration = FloatToInt((math_random_float_range(100.0f, PAL_SPEED(100.0f)) * 5.0f + 2.0f) * PER_SEC(10));
            spawned = part_spawn_trail(particle_pos, velocity, acceleration, color1, color2,
                                    life, size, duration, -1);
            if (spawned && variant) spawned->blend = 0x48;
        }
    }
}
