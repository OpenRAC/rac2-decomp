#include "common.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "game/audio.h"
#include "game/math.h"
extern struct C3PairGlobal { int x[2]; } g_ring_burst_particle_colors;
extern unsigned char *part_spawn_puff_l00(float *, float *, int, int, float);
extern unsigned char *part_spawn_dark_puff_pal(char *, float *, float, int, int);

/* Starts a burst of particles and sparks in a direction from a point (PAL: 50 Hz timings). */
void EmitRingAndDirectionalParticles_pal(Moby *moby, int unused, char *pos, char *direction)
{
    float end_point[4], burst_origin[4], unit_direction[4], spoke[4];
    struct C3PairGlobal colors;
    float rotated_spoke[4];
    char *vars = moby->pvars;
    float angle, scale;
    int i;
    PlayMobySound(0, 0, moby);
    vec_scale_to_length(end_point, direction, 2.0f);
    FastVecAdd(end_point, end_point, pos);
    FastVecCross(spoke, pos, end_point);
    vec_scale_to_length(burst_origin, direction, 0.15f);
    FastVecAdd(burst_origin, pos, burst_origin);
    vec_scale_to_length(spoke, spoke, 1.0f);
    FastVecScale(unit_direction, direction, 0.0009765625f);
    vec_scale_to_length(unit_direction, unit_direction, 1.0f);
    colors = g_ring_burst_particle_colors;
    angle = math_random_angle();
    i = 23;
    do {
        math_apply_axis_rotation_to_quat(rotated_spoke, spoke, direction, angle);
        --i;
        part_spawn_puff_l00(burst_origin, rotated_spoke, colors.x[rand() % 2], 17, 0.050000004f);
        angle = FastAddRotations(angle, 0.27318197f);
    } while (i >= 0);
    for (i = 0; i < 24; i++) {
        scale = IntToFloat(i) * 0.06521739f;
        {
            int *color = &colors.x[rand() % 2];
            int n = math_random_int_range(25, 42);
            part_spawn_dark_puff_pal(pos, unit_direction, scale, *color, n);
        }
    }
    qcopy(vars, unit_direction);
}
