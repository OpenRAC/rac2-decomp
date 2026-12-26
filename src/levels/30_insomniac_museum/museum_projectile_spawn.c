#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
extern void *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, float, int);
extern float g_projectile_spawn_scale __attribute__((sda));
extern int g_spark_particle_texture_a __attribute__((sda)), g_spark_particle_texture_b __attribute__((sda));
extern char g_particle_spawn_template[] __attribute__((sda)) NOT_SDA;
/* Spawns a museum projectile with a given velocity, points it along its flight direction and adds a trail of particles. */
char *museum_projectile_spawn(Moby *owner, float *velocity, void *position, int type, float scale) {
    Moby *moby = CreateMoby(0x11EA /* moby class 4586 */);
    char *vars;
    float angle, size;
    if (moby) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->command = type;
        moby->state = 0;
        *(unsigned long long *)&moby->light = owner->light;
        qcopy(moby->position, position);
        vars = moby->pvars;
        qcopy(vars, velocity);
        *(char **)(vars + 0x10) = owner;
        *(float *)(vars + 0x14) = scale;
        *(float *)(vars + 0x20) = 0.15f;
        moby->flags |= 0x208;
        moby->rot[2] = FastAddRotations(fast_arc_tan(velocity[0], velocity[1]), 1.5707964897155762f);
        moby->rot[0] = -fast_arc_tan(vec_length_xy(velocity), velocity[2]);
        angle = math_random_angle();
        math_apply_axis_rotation_to_quat(moby->rot_rows[2], moby->rot_rows[2], moby->rot_rows[1], angle);
        math_apply_axis_rotation_to_quat(moby->rot_rows, moby->rot_rows, moby->rot_rows[1], angle);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        moby->alpha = 0x80;
        moby->scale = g_projectile_spawn_scale;
        moby->flags |= MOBY_OWN_MATRIX;
        *(int *)(vars + 0x24) = 0;
        size = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(moby->position, 15, size * 0.3f, size, g_spark_particle_texture_a, 0, 10, g_particle_spawn_template, 0.0f, 0);
        part_spawn_ground_effect(moby->position, 15, size * 0.04f, size * 0.4f, g_spark_particle_texture_b, 1, -10, g_particle_spawn_template, 0.0f, 0);
    }
    return moby;
}
