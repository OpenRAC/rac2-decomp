#include "common.h"
#include "structs/moby.h"

extern float FastAddRotations(float, float);
extern void FastVecAdd(void *, void *, void *);
extern int coll_test_point(void *, int, char *, float);
extern void moby_set_state(char *, int, int);
extern void FastVecScale(void *, void *, float);
extern void vec_clear_128(void *);
extern float math_random_float_range(float, float);
extern void *part_spawn_gravity_fade(void *, void *, int, int, int, int, int, float, float, float, int);
extern char *moby_get_hit(char *, int, int);
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void DeleteMoby(char *);
extern void gfx_add_draw_callback_third(void *, void *);
extern void part_spawn_two_glow_effects(void);
extern float g_projectile_coll_radius __attribute__((sda));
extern int g_spark_l11_puff_color __attribute__((sda));
extern char *g_hit_l11_result NOT_SDA;
extern int g_hero_current_state NOT_SDA;

/* Updates a thrown projectile moby: it flies forward leaving a particle trail, then explodes on hitting something, running out of range, or when the level changes. Moby class 3707. */
void thrown_l11_projectile_update_2(Moby *moby)
{
    float next[4], velocity[4], zero[4];
    char *vars = moby->pvars;
    char *target;
    float spread_a, spread_b;
    switch (moby->state) {
    case 0:
        moby->rot[0] = FastAddRotations(moby->rot[0], *(float *)(vars + 0x20) * 0.7f);
        moby->rot[1] = FastAddRotations(moby->rot[1], *(float *)(vars + 0x20) * 0.5f);
        moby->rot[2] = FastAddRotations(moby->rot[2], *(float *)(vars + 0x20));
        FastVecAdd(next, moby->position, vars);
        if (coll_test_point(next, 0, moby, g_projectile_coll_radius) &&
            g_hit_l11_result && g_hit_l11_result != *(char **)(vars + 0x10)) {
            moby_set_state(moby, 1, -1);
            return;
        }
        qcopy(moby->position, next);
        FastVecScale(velocity, vars, -0.5f);
        vec_clear_128(zero);
        spread_a = math_random_float_range(2.5f, 3.0f) * 210000.0f;
        spread_b = math_random_float_range(0.2f, 0.4f) * 210000.0f;
        part_spawn_gravity_fade(moby->position, velocity, 15, g_spark_l11_puff_color, 3, 80, 0, spread_a, spread_b, 0.0f, 0);
        if (*(float *)(vars + 0x24) < moby->position[2] && *(float *)(vars + 0x24) > 0.0f)
            moby_set_state(moby, 2, -1);
        target = moby_get_hit(moby, 0x10000, 0);
        if (target) {
            *(float *)(vars + 0x14) -= *(float *)(target + 0x2C);
            if (*(float *)(vars + 0x14) <= 0.0f) moby_set_state(moby, 1, -1);
        }
        if (g_hero_current_state == 111) moby_set_state(moby, 2, -1);
        break;
    case 1:
        coll_sweep_from_object(moby, moby->position, 3.0f, 0x10001, *(float *)(vars + 0x18), 1.0f, 0, 1, 0);
        SpawnExplosion(moby->position, 1, 2, 2, 5, 10, 2, 1, 3.0f, 0.0f, 0, 1, 0, 0);
        DeleteMoby(moby);
        return;
    case 2:
        SpawnExplosion(moby->position, 0, 10, 2, 10, 5, 2, 1, 2.0f, 0.0f, 0, 1, 0, 0);
        DeleteMoby(moby);
        return;
    }
    gfx_add_draw_callback_third(part_spawn_two_glow_effects, moby);
}
