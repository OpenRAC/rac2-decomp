#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "vector_math.h"
/* part_emit_debris_burst_pal, the PAL copy of part_emit_debris_burst: the same C, where rename cam_moby_create becomes cam_moby_create_pal; expr 0.016666668f becomes 0.020000001f; wrap math_random_int_range(g_debris_burst_count_range, D_L03_001B0638_1[1]) (((i; rename part_spawn_cloud becomes part_spawn_cloud_pal. */
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_debris_burst_back_speed __attribute__((sda)), g_debris_burst_radius_max __attribute__((sda)), g_debris_burst_vertical_speed_range __attribute__((sda)), g_debris_burst_param_a_range __attribute__((sda)), g_debris_burst_param_b_range __attribute__((sda));
extern float g_debris_burst_state_value __attribute__((sda)), g_debris_burst_life __attribute__((sda));
extern int g_debris_burst_particle_count __attribute__((sda));
extern float g_debris_burst_size_range __attribute__((sda)), g_debris_burst_spin_range __attribute__((sda));
extern int g_debris_burst_color_pair __attribute__((sda)), g_debris_burst_count_range __attribute__((sda));
extern float g_debris_burst_rise_speed __attribute__((sda));
/* Each upper bound is the second word of its measured min/max pair.
 * The scalar lower bounds use GP loads; these views keep the upper loads absolute. */
extern float D_L03_001B05F0_1[] MACRO_ADDR, D_L03_001B0600_1[] MACRO_ADDR, D_L03_001B0608_1[] MACRO_ADDR, D_L03_001B0628_1[] MACRO_ADDR, D_L03_001B0620_1[] MACRO_ADDR;
extern int D_L03_001B0630_1[] MACRO_ADDR, D_L03_001B0638_1[] MACRO_ADDR;
extern char g_particle_texture_table_l03[];
extern Moby *cam_moby_create_pal(void *, int, int, int, void *, void *, void *, int, float, float);
extern char *part_spawn_cloud_pal(void *, void *, int, int, int, int, float, float, float, float, float);

/* Emits twelve objects followed by the configured randomized particle burst. */
void part_emit_debris_burst_pal(Moby *obj)
{
    float velocityOffset[4], vector[4], particleVector[4], verticalVelocity[4];
    float angle, radius, size, spin;
    int color, alpha, count;
    Moby *spawn;
    Particle *particle;

    vec_scale_to_length(velocityOffset, obj->rot_rows, -(g_debris_burst_back_speed*(0.020000001f)));
    { int i = 0; float param_a, param_b;
    do {
        angle = math_random_angle();
        radius = math_random_float_range(0.0f, g_debris_burst_radius_max)*(0.020000001f);
        vector[0] = FastCos(angle)*radius;
        vector[1] = FastSin(angle)*radius;
        vector[2] = 0.0f;
        vector[2] = math_random_float_range(g_debris_burst_vertical_speed_range, D_L03_001B05F0_1[1])*(0.020000001f);
        FastVecAdd(vector, vector, velocityOffset);
        param_a = math_random_float_range(g_debris_burst_param_a_range, D_L03_001B0600_1[1]);
        param_b = math_random_float_range(g_debris_burst_param_b_range, D_L03_001B0608_1[1]);
        spawn = cam_moby_create_pal(obj, 2, obj->oclass, i, obj->position, obj->rot, vector, 255, param_a, param_b);
        { char *state = spawn->pvars;
        float life = g_debris_burst_life*(0.020000001f);
        *(float *)(state + 0x38) = g_debris_burst_state_value;
        *(float *)(state + 0x3c) = life; }
        i++;
    } while (i < 12);
    }
    { int i;
    for (i = 0;i<g_debris_burst_particle_count;i++) {
        char *context = g_particle_texture_table_l03;
        *(VecQuad *)particleVector = 0;
        particleVector[0] = math_random_signed_float_range(0.0f, 0.5f);
        particleVector[1] = math_random_signed_float_range(0.0f, 1.4f);
        particleVector[2] = math_random_float_range(0.3f, 1.5f);
        vec_copy((vector), (particleVector));
        matrix_mul_vec3(vector, vector, obj->rot_rows);
        FastVecAdd(vector, vector, obj->position);
        size = math_random_float_range(g_debris_burst_size_range, D_L03_001B0628_1[1])*210000.0f;
        spin = math_random_float_range(g_debris_burst_spin_range, D_L03_001B0620_1[1])*PAL_ACCEL(PER_SEC_SQ(1));
        angle = math_random_float_range(0.0f, 1.0f);
        color = FastTweenColor(g_debris_burst_color_pair, D_L03_001B0630_1[1], angle);
        alpha = color>>24;
        count = PAL_FRAMES(math_random_int_range(g_debris_burst_count_range, D_L03_001B0638_1[1]));
        *(VecQuad *)verticalVelocity = 0;
        verticalVelocity[2] = math_random_float_range(0.0f, g_debris_burst_rise_speed*(0.020000001f));
        vec_copy((particleVector), (verticalVelocity));
        color&=0xffffff;
        particle = part_spawn_cloud_pal(vector, particleVector, count, alpha, color, math_random_int_below(3)-1, size, 500.0f, 1.0f, spin, 0.0f);
        if (particle) {
            u8 type = **(u8 **)(context + 0x5c);
            particle->blend = 0x44;
            particle->texture = type;
        }
    }
    }
}
