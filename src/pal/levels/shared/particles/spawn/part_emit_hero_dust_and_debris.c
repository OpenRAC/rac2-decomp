#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"

extern unsigned char *part_spawn_water_drop_pal(Vec4 *, Vec4 *, int, int);

/* Emit ground dust and scattered debris around the resident player's position. */
void part_emit_hero_dust_and_debris_pal(int dust, int debris, int model) {
    Vec4 velocity;
    Vec4 position;
    float angle, radius, size;
    int kind, life;
    if (model) {
        HeroMotion *origin = &g_hero.motion;
        velocity.q = *(VecQuad *)origin->pos;
        velocity.f[2] = *(float *)((u8 *)origin + 0x2B0);
        moby_spawn_scaled_effect(&velocity, 2.25f);
    }
    if (dust > 0) {
        do {
            --dust;
            velocity.f[0] = g_hero.motion.pos[0] + math_random_float_range(-0.3f, 0.3f);
            velocity.f[1] = g_hero.motion.pos[1] + math_random_float_range(-0.3f, 0.3f);
            velocity.f[2] = g_hero.water_surface_z;
            size = math_random_float_range(0.3f, 0.6f);
            part_spawn_ripple(&velocity, &g_hero.water_surface_z, -1, size, 5250.0f);
        } while (dust);
    }
    if (debris > 0) {
        int remaining = debris;
        do {
            --remaining;
            angle = math_random_angle();
            radius = math_random_float_range(0.0f, 0.060000002f);
            velocity.f[0] = FastCos(angle) * radius;
            velocity.f[1] = FastSin(angle) * radius;
            velocity.f[2] = math_random_float_range(0.060000002f, 0.16000001f);
            position.f[0] = g_hero.motion.pos[0] + velocity.f[0] * 8.0f;
            position.f[1] = g_hero.motion.pos[1] + velocity.f[0] * 8.0f;
            position.f[2] = g_hero.water_surface_z - math_random_float_range(0.0f, 0.2f);
            kind = math_random_int_below(2);
            life = math_random_int_range(90, 120);
            part_spawn_water_drop_pal(&position, &velocity, kind, life);
        } while (remaining);
    }
}
