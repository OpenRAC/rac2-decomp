#include "common.h"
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
        VecQuad velocity;
        float scale[3];
        float alpha;
    } motion;
} Particle;
extern unsigned char *g_part_tex_white_flash;

/* Spawns a white flash particle at position moving with velocity; growing, or
   shrinking when flag is set; a negative size picks a random one. */
void part_spawn_white_flash_pal(VecQuad *position, VecQuad *velocity, int red_first, float size)
{
    Particle *particle = part_alloc(0x19);
    typeof(particle->motion) *flash = &particle->motion;

    if (particle != 0) {
        particle->position = *position;
        if (red_first == 0) {
            particle->colour = gfx_pack_color_floats(1.0f, 1.0f, 1.0f, 0.6f);
            flash->scale[0] = 1.0f;
            flash->scale[1] = 1.0f;
            flash->scale[2] = 1.0f;
        } else {
            particle->colour = gfx_pack_color_floats(1.0f, 1.0f, 1.0f, 0.6f);
            flash->scale[0] = -1.0f;
            flash->scale[1] = -1.0f;
            flash->scale[2] = -1.0f;
        }
        particle->unk09 = FloatToInt(4.0f) + 0x40;
        particle->unk03 = 0x48;
        particle->unk01 = 0;
        if (size < 0.0f)
            particle->size = math_random_float_range(5000.0f, 30000.0f);
        else
            particle->size = size;
        particle->unk08 = 0;
        particle->unk02 = *g_part_tex_white_flash;
        flash->alpha = 0.6f;
        particle->life = 0x43;
        flash->velocity = *velocity;
    }
}
