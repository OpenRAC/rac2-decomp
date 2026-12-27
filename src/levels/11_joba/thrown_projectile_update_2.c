#include "common.h"
#include "structs/impact.h"
#include "structs/collision.h"
#include "pvars/thrown_projectile3707.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/render.h"

extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void part_spawn_two_glow_effects(void);
extern float g_projectile_coll_radius __attribute__((sda));
extern int g_spark_puff_color __attribute__((sda));
extern CollisionHit g_collision_hit_l11 NOT_SDA;

/* Updates a thrown projectile moby: it flies forward leaving a particle trail, then explodes on hitting something, running out of range, or when the level changes. Moby class 3707. */
void thrown_l11_projectile_update_2(Moby *moby)
{
    float next[4], velocity[4], zero[4];
    ThrownProjectile3707Vars *vars = moby->pvars;
    Impact *target;
    float spread_a, spread_b;
    switch (moby->state) {
    case 0:
        moby->rot[0] = FastAddRotations(moby->rot[0], vars->spin * 0.7f);
        moby->rot[1] = FastAddRotations(moby->rot[1], vars->spin * 0.5f);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->spin);
        FastVecAdd(next, moby->position, vars);
        if (coll_test_point(next, 0, moby, g_projectile_coll_radius) &&
            (char *)g_collision_hit_l11.moby && (char *)g_collision_hit_l11.moby != vars->owner) {
            moby_set_state(moby, 1, -1);
            return;
        }
        qcopy(moby->position, next);
        FastVecScale(velocity, vars, -0.5f);
        vec_clear_128(zero);
        spread_a = math_random_float_range(2.5f, 3.0f) * 210000.0f;
        spread_b = math_random_float_range(0.2f, 0.4f) * 210000.0f;
        part_spawn_gravity_fade(moby->position, velocity, 15, g_spark_puff_color, 3, 80, 0, spread_a, spread_b, 0.0f, 0);
        if (vars->split_height < moby->position[2] && vars->split_height > 0.0f)
            moby_set_state(moby, 2, -1);
        target = moby_get_hit(moby, 0x10000, 0);
        if (target) {
            vars->health -= target->damage;
            if (vars->health <= 0.0f) moby_set_state(moby, 1, -1);
        }
        if (g_hero.state.current == HERO_STATE_STAND_STILL) moby_set_state(moby, 2, -1);
        break;
    case 1:
        coll_sweep_from_object(moby, moby->position, 3.0f, 0x10001, vars->damage, 1.0f, 0, 1, 0);
        SpawnExplosion(moby->position, 3.0f, 1, 2, 2, 5, 10, 2, 1, 0, 1, 0, 0, 0.0f);
        DeleteMoby(moby);
        return;
    case 2:
        SpawnExplosion(moby->position, 2.0f, 0, 10, 2, 10, 5, 2, 1, 0, 1, 0, 0, 0.0f);
        DeleteMoby(moby);
        return;
    }
    gfx_add_draw_callback_third(part_spawn_two_glow_effects, moby);
}
