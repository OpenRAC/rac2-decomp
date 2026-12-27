#include "common.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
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
        float velocity[4];
        unsigned char mode;
        unsigned char life0;
        unsigned char unk12;
        unsigned char unk13;
        unsigned char unk14;
        unsigned char unk15;
        unsigned char alpha;
        unsigned char unk17;
        int unk18;
        float unk1C;
    } motion;
} Particle;
extern unsigned char *g_part_tex_burst_ember_table;

/* Spawns a debris particle at position: modes 0 and 1 sit still for life frames,
   mode 2 flies off at a random speed and direction for life1 frames. */
Particle *part_spawn_debris_pal(VecQuad *position, unsigned char mode, unsigned char life,
                                 unsigned char arg3, unsigned char arg4, unsigned char life1, int hit_kind,
                                 float hit_strength, float speed)
{
    Particle *particle = part_alloc(0x3A);
    typeof(particle->motion) *burst;
    float v;
    float yaw;

    if (particle != 0) {
        particle->position = *position;
        burst = &particle->motion;
        particle->unk09 = FloatToInt(0.0f) + 0x70;
        particle->unk01 = 0;
        particle->unk03 = 0x44;
        particle->unk02 = g_part_tex_burst_ember_table[rand() & 7];
        particle->size = 21000.0f;
        particle->unk08 = rand();
        burst->mode = mode;
        burst->unk12 = arg3;
        burst->unk13 = arg4;
        burst->unk18 = hit_kind;
        burst->unk1C = hit_strength;
        burst->life0 = life;
        burst->unk15 = life1;
        switch (burst->mode) {
        case 0:
        case 1:
            particle->life = life;
            particle->colour = 0xFF808080;
            burst->unk14 = 0;
            break;
        case 2:
            v = math_random_float_range(3.0f, 9.0f) * speed * PAL_SPEED(PER_SEC(1));
            yaw = math_random_angle();
            vec_build_spherical_offset(burst, v, yaw, math_random_float_range(DEG(77), 1.7976893f));
            particle->size = 42000.0f;
            burst->alpha = (rand() & 0x1F) + 0x10;
            particle->colour = (burst->alpha << 24) | 0x808080;
            particle->life = life1;
            burst->unk14 = 2;
            break;
        }
    }
    return particle;
}
