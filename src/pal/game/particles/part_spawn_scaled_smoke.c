#include "common.h"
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
    float unk0C;
    VecQuad position;
    struct {
        VecQuad velocity;
        float unk10;
        short unk14;
        short unk16;
        unsigned char kind;
        unsigned char scale;
        char pad1A[2];
        int unk1C;
    } motion;
} Particle;
extern unsigned char *g_part_tex_smoke_table;

/* Spawns a grey smoke particle like part_spawn_smoke, sized by scale; kinds below 5
   get a random size and a shorter random life. */
Particle *part_spawn_scaled_smoke_pal(VecQuad *position, VecQuad *velocity, unsigned char flags, int arg3,
                                 unsigned char scale, int shade)
{
    Particle *particle = part_alloc(0x28);
    typeof(particle->motion) *puff = &particle->motion;
    float turn;

    if (particle != 0) {
        particle->position = *position;
        puff->velocity = *velocity;
        particle->colour = gfx_pack_color_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->unk09 = (shade >> 5 << 4) + FloatToInt(4.0f);
        particle->unk01 = 0;
        particle->unk03 = 0x44;
        turn = math_random_angle();
        puff->unk10 = turn;
        particle->unk08 = (int)(turn * 256.0f);
        particle->unk02 = g_part_tex_smoke_table[rand() & 7];
        puff->scale = scale;
        puff->kind = flags;
        puff->unk14 = 0;
        puff->unk16 = 0;
        if (flags < 5) {
            particle->unk0C = math_random_float_range(IntToFloat(puff->scale) * 656.25f, IntToFloat(puff->scale) * 937.5f);
            particle->life = 0xF - rand() % 12;
        } else {
            particle->unk0C = IntToFloat(puff->scale) * 937.5f;
            particle->life = 0xF;
        }
        puff->unk1C = arg3;
    }
    return particle;
}
