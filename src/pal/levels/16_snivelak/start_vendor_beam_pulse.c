/* start_vendor_beam_pulse_pal, the PAL copy of start_vendor_beam_pulse: the same C, at 50 Hz. */
#include "common.h"
#include "pvars/snivelak_lightning_beam.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "globals/camera_position_data.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
} StartVendorBeamPulseDefinition;

typedef Vec4A Row[4];
extern int g_current_map_index;
extern int g_beam_lifetime_min __attribute__((sda)), g_vendor_beam_lifetime_max __attribute__((sda));
extern float g_beam_spark_spread_angle __attribute__((sda)), g_beam_velocity_spread __attribute__((sda)), g_beam_jitter_w __attribute__((sda));
extern int g_beam_trail_param_a __attribute__((sda)), g_beam_trail_param_b __attribute__((sda));
extern int g_beam_color_a __attribute__((sda)), g_beam_color_b_l16 __attribute__((sda));
extern Cuboid *g_cuboids_l16 __attribute__((sda));
extern CameraSystem g_camera_l16;

/* The second particle loop draws this coin and never reads it. The test still has to be there at
   gcse: it splits the block, so the call's &jitter takes the reaching register as in the first loop.
   Storing the value it already holds, not a constant, is one RTL insn fewer, which sets gcse's table
   to the 207 buckets that give the spilled addresses retail's stack slots. */
static inline void flipCoin(int *heads)
{
    int coin = math_random_int_below(2);
    if (coin)
        *heads = coin;
    else
        *heads = 0;
}

/* Builds the beam's random zigzag path and its four side branches, and spawns trail particles along it (PAL: 50 Hz timings). */
void start_vendor_beam_pulse_pal(Moby *object)
{
    SnivelakLightningBeamVars *beam = object->pvars;
    Vec4A positions[32], velocities[32], scratch, jitter;
    Vec4A transform[4];
    const float frameTime = PAL_SPEED(PER_SEC(1));
    float half;
    float timeStep;
    float spread;
    int i, smoothIndex, branchIndex, particleIndex, j, k;
    int selected;
    object->position[3] = 1.0f;
    beam->fade_frames = math_random_int_range(PAL_FRAMES(g_beam_lifetime_min),PAL_FRAMES(g_vendor_beam_lifetime_max));
    beam->fade_length = beam->fade_frames;
    if (g_current_map_index == 0xd5 || g_current_map_index == LEVEL_SNIVELAK)
        spread = math_random_float_range(40.0f, 45.0f);
    else spread = math_random_float_range(4.0f, 8.0f);
    half = 0.5f;
    timeStep = frameTime;
    for (i = 0; i < 32; i++) {
        float height = IntToFloat(i);
        float last = IntToFloat(31);
        height = height / last;
        height = (half - height) * spread;
        if ((unsigned)(i - 3) >= 26) {
            vec_clear_128(&positions[i]);
            vec_clear_128(&velocities[i]);
        } else {
            vec_random_direction(&positions[i], 0.0f, g_beam_spark_spread_angle);
            if (g_current_map_index == LEVEL_SNIVELAK || g_current_map_index == 0xd5)
                vec_random_direction(&velocities[i], 0.0f, 0.24000001f);
            else vec_random_direction(&velocities[i], 0.0f, g_beam_velocity_spread * timeStep);
        }
        {
            float y = positions[i].y;
            positions[i].w = 1.0f;
            positions[i].y = y + height;
        }
    }
    for (smoothIndex = 0; smoothIndex < 32; smoothIndex++) {
        if (smoothIndex == 0 || smoothIndex == 31) {
            qcopy(&beam->points[smoothIndex], &positions[smoothIndex]);
            qcopy(&beam->point_steps[smoothIndex], &velocities[smoothIndex]);
        } else {
            FastVecAdd(&scratch, &positions[smoothIndex-1], &positions[smoothIndex]);
            FastVecAdd(&scratch, &scratch, &positions[smoothIndex+1]);
            FastVecScale(&beam->points[smoothIndex], &scratch, 0.333f);
            FastVecAdd(&scratch, &velocities[smoothIndex-1], &velocities[smoothIndex]);
            FastVecAdd(&scratch, &scratch, &velocities[smoothIndex+1]);
            FastVecScale(&beam->point_steps[smoothIndex], &scratch, 0.333f);
        }
    }
    for (branchIndex = 0; branchIndex < 4; branchIndex++) {
        if (g_current_map_index == 0xd5 || g_current_map_index == LEVEL_SNIVELAK)
            vec_random_direction(&scratch, 1.0f, 1.0f);
        else vec_random_direction(&scratch, g_beam_spark_spread_angle, g_beam_spark_spread_angle);
        selected = FloatToInt(math_random_float_range((float)branchIndex * 6.0f, (float)(branchIndex + 1) * 6.0f)) + 4;
        beam->branch_starts[branchIndex] = selected;
        qcopy(&beam->branch_points[0][branchIndex], &beam->points[selected]);
        qcopy(&beam->branch_steps[0][branchIndex], &beam->point_steps[selected]);
        {
            int velOffset = (int)&((SnivelakLightningBeamVars *)0)->branch_steps[0][branchIndex];
            int curOffset = (int)&((SnivelakLightningBeamVars *)0)->branch_points[0][branchIndex];
            for (j = 1; j < 4; j++) {
                SnivelakLightningBeamVars *column = (SnivelakLightningBeamVars *)(branchIndex * 16);
                column = (SnivelakLightningBeamVars *)((int)column + (int)beam);
                vec_random_direction(&jitter, 0.1f, 0.1f);
                if (g_current_map_index == 0xd5 || g_current_map_index == LEVEL_SNIVELAK)
                    vec_random_direction(((Row *)((char *)beam + velOffset))[j], 0.0f, 0.24000001f);
                else vec_random_direction(((Row *)((char *)beam + velOffset))[j], 0.0f, g_beam_velocity_spread * frameTime);
                FastVecAdd(((Row *)((char *)beam + curOffset))[j], column->branch_points[j-1], &scratch);
                FastVecAdd(((Row *)((char *)beam + curOffset))[j], ((Row *)((char *)beam + curOffset))[j], &jitter);
            }
        }
    }
    if (vec_distance_xy((Vec4A *)object->position, g_camera_l16.pos) >= 4.0f) {
        StartVendorBeamPulseDefinition *definition = (char *)(beam->index * 128 + (int)g_cuboids_l16);
        beam->rotation[2] = definition->unk_78;
        beam->rotation[1] = definition->unk_74;
        beam->rotation[0] = math_random_angle();
        euler_to_matrix(transform, beam->rotation);
        qcopy(&transform[3], (Vec4A *)object->position);
        for (particleIndex = 0; particleIndex < 32; particleIndex += 8) {
            int color, duration;
            transform_vector(&scratch, &beam->points[particleIndex], transform);
            qcopy(&jitter, &beam->point_steps[particleIndex]);
            jitter.w = g_beam_jitter_w;
            color = math_random_int_below(2) ? g_beam_color_a : g_beam_color_b_l16;
            duration = math_random_int_below(10);
            part_spawn_trail(&scratch, &jitter, &jitter, g_beam_trail_param_a, g_beam_trail_param_b, particleIndex >> 1, 15, PAL_FRAMES(duration + 20), color);
        }
        for (k = 0; k < 2; k++) {
            int duration, heads;
            transform_vector(&scratch, &beam->branch_points[3][k], transform);
            qcopy(&jitter, &beam->branch_steps[3][k]);
            jitter.w = g_beam_jitter_w;
            flipCoin(&heads);
            duration = math_random_int_below(10);
            part_spawn_trail(&scratch, &jitter, &jitter, g_beam_trail_param_a, g_beam_trail_param_b, beam->branch_starts[k] >> 1, 15, PAL_FRAMES(duration + 20), g_beam_color_b_l16);
        }
    }
}
