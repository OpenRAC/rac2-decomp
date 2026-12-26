#include "common.h"
#include "structs/moby.h"
extern char *func_316A50(int);
extern float func_2F5508(float, float);
extern float func_2F5E58(float, float);
extern float func_2F4FC8(void *);
extern float func_321230(void);
extern void func_326C10(void *, void *, void *, float);
extern void func_2F56B0(void *, void *);
extern float func_321168(float, float);
extern void func_33A020(void *, int, int, float, float, int, int, void *, float, int);
extern float g_projectile_spawn_scale __attribute__((sda));
extern int g_spark_particle_texture_a __attribute__((sda)), g_spark_particle_texture_b __attribute__((sda));
extern char g_particle_spawn_template[] __attribute__((sda)) NOT_SDA;
/* Spawns a museum projectile with a given velocity, points it along its flight direction and adds a trail of particles. */
char *museum_projectile_spawn(char *owner, float *velocity, void *position, int type, float scale) {
    Moby *moby = func_316A50(0x11EA /* moby class 4586 */);
    char *vars;
    float angle, size;
    if (moby) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->unk_BC = type;
        moby->state = 0;
        *(unsigned long long *)&moby->light = *(unsigned long long *)(owner + 0x38);
        qcopy(moby->position, position);
        vars = moby->pvars;
        qcopy(vars, velocity);
        *(char **)(vars + 0x10) = owner;
        *(float *)(vars + 0x14) = scale;
        *(float *)(vars + 0x20) = 0.15f;
        moby->flags |= 0x208;
        moby->rot[2] = func_2F5E58(func_2F5508(velocity[0], velocity[1]), 1.5707964897155762f);
        moby->rot[0] = -func_2F5508(func_2F4FC8(velocity), velocity[2]);
        angle = func_321230();
        func_326C10(moby->rot_rows[2], moby->rot_rows[2], moby->rot_rows[1], angle);
        func_326C10(moby->rot_rows, moby->rot_rows, moby->rot_rows[1], angle);
        func_2F56B0(moby->rot_rows, moby->rot);
        moby->alpha = 0x80;
        moby->scale = g_projectile_spawn_scale;
        moby->flags |= MOBY_OWN_MATRIX;
        *(int *)(vars + 0x24) = 0;
        size = func_321168(8.0f, 10.0f);
        func_33A020(moby->position, 15, g_spark_particle_texture_a, size * 0.3f, size, 0, 10, g_particle_spawn_template, 0.0f, 0);
        func_33A020(moby->position, 15, g_spark_particle_texture_b, size * 0.04f, size * 0.4f, 1, -10, g_particle_spawn_template, 0.0f, 0);
    }
    return moby;
}
