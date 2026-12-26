#include "common.h"
#include "structs/camera_view.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"

#include "pvars/part_l16_spawn_explosion_burst.h"
#include "structs/moby.h"

/* emit_scaled_particle_burst_pal, the PAL copy of EmitScaledParticleBurst: the same C, with the five random
 * lifetimes scaled for 50 Hz and four rates raised to match. */

extern char *part_spawn_fading_particle(void *, void *, int, int, int, int, int, int, float, float, float);
extern char *part_spawn_spinning_spark_pal(void *, int, void *, int, float, float, float, float, int);
extern CameraPosition g_camera_l05_state;
extern unsigned char *g_part_tex_l05_by_type[];
typedef struct {
    int v[2];
} __attribute__((packed)) ParticleColors99268;
extern ParticleColors99268 g_record_particle_colors;

void emit_scaled_particle_burst_pal(Moby *obj)
{
    float pos[4];
    float vel[4];
    ParticleColors99268 colors;
    PartL16SpawnExplosionBurstVars *vars = obj->pvars;
    int i, j, k, sign;
    float angle;
    char *p, *d;

    for (i = 0; i < vars->ring_count; i++) {
        int type, life;
        float scale;

        type = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
        pos[0] = obj->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        pos[1] = obj->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        pos[2] = obj->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        scale = math_random_float_range(0.6f, 1.0f) * vars->spread;
        part_spawn_random_direction_effect(vel, 0.06f, 0.1f);
        part_spawn_fading_particle(pos, vel, (life * 5 + 2) / 6, 0x102FFF, type, 255, 0, 1, scale * 210000.0f, scale * 105000.0f, 0.0028000001f);
    }

    for (j = 0; j < vars->ring_size; j++) {
        int type, life;
        float scale;

        type = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
        pos[0] = obj->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        pos[1] = obj->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        pos[2] = obj->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        scale = math_random_float_range(0.75f, 1.5f) * vars->spread;
        part_spawn_random_direction_effect(vel, 0.5f, 0.8f);
        part_spawn_fading_particle(pos, vel, (life * 5 + 2) / 6, 0x8FFF, type, 127, 127, 5, scale * 210000.0f, vars->spread * 2100.0f, 0.00584f);
    }

    angle = fast_arc_tan(g_camera_l05_state.position[0] - obj->position[0], g_camera_l05_state.position[1] - obj->position[1]);
    sign = 1;
    for (k = 0; (float)k < (float)vars->c2c * 3.0f + (float)(vars->is_bright * 10); k++) {
        float scale, a, b;

        pos[0] = obj->position[0] + math_random_signed_float_range(0.0f, 0.5f) * vars->spread;
        sign = -sign;
        pos[1] = obj->position[1] + math_random_signed_float_range(0.0f, 0.5f) * vars->spread;
        pos[2] = obj->position[2] + math_random_signed_float_range(0.0f, 0.5f) * vars->spread;
        scale = math_random_float_range(0.020000001f, 0.030000001f) * vars->spread;
        a = math_random_signed_float_range(0.0f, 1.396263599395752f);
        b = math_random_signed_float_range(0.0f, 1.5707964897155762f);
        vec_build_spherical_offset(vel, scale, FastAddRotations(angle, b), a);
        p = part_spawn_spinning_spark_pal(pos, sign, vel, vars->is_bright ? 0xD10572 : 0x5A182, 0.0f, 1.0f, 1.01f, vars->spread * 31500.001953125f, 0);
        colors = g_record_particle_colors;
        if (p) {
            d = p + 0x20;
            {
                int index = rand() % 2;
                p[3] = colors.v[index];
            }
            if (vars->is_bright)
                *(short *)(p + 0xA) = (math_random_int_range(120, 150) * 5 + 2) / 6;
            else
                *(short *)(p + 0xA) = (math_random_int_range(90, 120) * 5 + 2) / 6;
            p[9] = FloatToInt(4.0f) + 64;
            *(int *)(d + 4) = 3;
            *(float *)(d + 0x1C) = IntToFloat((math_random_int_range(1, 10) * 5 + 2) / 6);
            d[0xA] = math_random_int_range(64, 128);
            d[0xB] = p[0xA];
            if (math_random_int_below(4) != 0)
                p[2] = g_part_tex_l05_by_type[34][0];
            else
                p[2] = g_part_tex_l05_by_type[105][0];
        }
    }
}
