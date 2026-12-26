#include "common.h"
#include "pal_units.h"
#include "enums/level.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);

extern int g_current_map_index MACRO_ADDR;
extern int g_museum_dust_start_a[] SDATA(D_L30_001B1820);
extern int g_museum_dust_end_a[] SDATA(D_L30_001B1824);
extern int g_museum_dust_start_b[] SDATA(D_L30_001B18B8);
extern int g_museum_dust_end_b[] SDATA(D_L30_001B18BC);
extern float g_museum_dust_range_divisor[] SDATA(D_L30_001B1858);
extern float g_museum_dust_rise_divisor[] SDATA(D_L30_001B185C);
extern float g_museum_dust_motion_z_scale[] SDATA(D_L30_001B18AC);
extern float g_museum_dust_offset_z[] SDATA(D_L30_001B18B0);
extern float g_museum_dust_range_a_min[] SDATA(D_L30_001B1828);
extern float g_museum_dust_range_a_max[] SDATA(D_L30_001B182C);
extern float g_museum_dust_range_b_min[] SDATA(D_L30_001B1830);
extern float g_museum_dust_range_b_max[] SDATA(D_L30_001B1834);
extern float g_museum_dust_range_c_min[] SDATA(D_L30_001B1838);
extern float g_museum_dust_range_c_max[] SDATA(D_L30_001B183C);

/* rac1-decomp's clobber-free quadword clear: cse forgets the vector addresses at it, so
   the spawn call builds its velocity and acceleration pointers again (addiu from $sp). */
static __inline__ void vzero(float *v) {
    qzero_nc(v);
}

/* part_spawn_museum_dust_burst_pal, the PAL copy of part_spawn_museum_dust_burst: the same C, where 1/6 becomes
   0.02 in the speed and rise terms and the three particle timers get the 50 Hz scale. */
/* A museum dust burst in the style of part_spawn_dust_burst_motion: the moby's own vector at vars
   joins the velocity, scaled in z. Own unit for -g: its line label gives the pre-div.s
   nop pair. */
void part_spawn_museum_dust_burst_pal(Moby *moby, void *position, int count,
                      float speed, float rise, float max_radius, float min_radius,
                      float size, float end_size)
{
    float offset[4], velocity[4], accel[4], motion[4];
    int start, end;
    int life_a, life_b, life_c;
    Particle *particle;
    char *vars = moby->pvars;

    if (g_current_map_index == 21 || g_current_map_index == LEVEL_INSOMNIAC_MUSEUM) {
        start = 0x30301010;
        end = g_museum_dust_end_a[0];
    } else {
        start = g_museum_dust_start_a[0];
        end = g_museum_dust_end_a[0];
    }
    if (!GetCollHitMaterial()) {
        start = g_museum_dust_start_b[0];
        end = g_museum_dust_end_b[0];
    }
    {
        int i;
        for (i = 0; i < count; i++) {
            float x, y;
            x = FastCos(math_random_float_range(-PI, PI));
            offset[0] = x * math_random_float_range(min_radius, max_radius);
            y = FastSin(math_random_float_range(-PI, PI));
            y *= math_random_float_range(min_radius, max_radius);
            offset[1] = y;
            offset[2] = 0;
            matrix_mul_vec3(offset, offset, moby->rot_rows);
            {
                float range = speed * ((max_radius - FastVecLength(offset)) * PAL_SPEED(PER_SEC(1))) / max_radius;
                vec_scale_to_length(velocity, offset, math_random_float_range(range / g_museum_dust_range_divisor[0], range));
            }
            qcopy(motion, vars);
            motion[2] *= g_museum_dust_motion_z_scale[0];
            FastVecAdd(velocity, velocity, motion);
            velocity[2] += math_random_float_range(rise / g_museum_dust_rise_divisor[0], rise) * PAL_SPEED(PER_SEC(1));
            vzero(accel);
            FastVecAdd(offset, offset, position);
            offset[2] += g_museum_dust_offset_z[0];
            velocity[3] = size;
            accel[3] = end_size;
            life_a = FloatToInt((math_random_float_range(g_museum_dust_range_a_min[0], g_museum_dust_range_a_max[0]) * 5.0f + 2.0f) * 0.16666667f);
            life_b = FloatToInt((math_random_float_range(g_museum_dust_range_b_min[0], g_museum_dust_range_b_max[0]) * 5.0f + 2.0f) * 0.16666667f);
            life_c = FloatToInt((math_random_float_range(g_museum_dust_range_c_min[0], g_museum_dust_range_c_max[0]) * 5.0f + 2.0f) * 0.16666667f);
            particle = part_spawn_trail(offset, velocity, accel, start, end, life_a, life_b, life_c, -1);
            if (particle && (rand() & 1))
                particle->blend = 0x48;
        }
    }
}
