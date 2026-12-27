#include "common.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

typedef struct {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    int colour;
    unsigned char unk08;
    unsigned char unk09;
    short life;
    float size;
    VecQuad position;
    struct {
        float velocity[3];
        float scale;
        float floor;
        float angle;
        float spin;
        float drift;
    } motion;
} Particle;
extern unsigned char *g_part_tex_bubble;

/* Spawns a bubble particle at position with velocity; a floor of -1 follows
   the hero (just above it while swimming, else the water level). */
Particle *part_spawn_bubble_pal(VecQuad *position, float *velocity, float scale, float floor)
{
    Particle *particle = part_alloc(0x22);
    typeof(particle->motion) *bubble = &particle->motion;

    if (particle != 0) {
        particle->colour = 0x88A0A0A0;
        particle->unk09 = FloatToInt(4.0f) + 0x40;
        particle->unk01 = 0;
        particle->unk03 = 0x44;
        bubble->scale = math_random_float_range(0.75f, 1.25f) * scale;
        particle->size = 5250.0f;
        particle->unk08 = math_random_int_range(-10, 10) - 0x80;
        particle->unk02 = *g_part_tex_bubble;
        particle->life = math_random_int_range(0x3A, 0x75);
        if (floor == -1.0f) {

            if (g_hero.state.current == HERO_STATE_SLIDE)
                bubble->floor = g_hero.motion.pos[2] + 0.4f;
            else
                bubble->floor = g_hero.water_surface_z;
        } else {
            bubble->floor = floor;
        }
        bubble->angle = math_random_angle();
        bubble->spin = math_random_float_range(0.03490659f, 0.13962635f);
        bubble->drift = math_random_float_range(PAL_SPEED(PER_SEC_SQ(30)), 0.028f);
        bubble->velocity[0] = velocity[0];
        bubble->velocity[1] = velocity[1];
        bubble->velocity[2] = velocity[2];
        particle->position = *position;
    }
    return particle;
}
