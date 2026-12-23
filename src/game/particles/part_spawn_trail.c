#include "common.h"

/* Spawn a two-ended trail particle (kind 2) between two points. */
typedef int Quad __attribute__((mode(TI)));
typedef struct {
    u8 used;
    u8 flag1;
    u8 texture;
    u8 mode;
    s32 color;
    u8 alpha;
    u8 fade;
    s16 kind;
    f32 phase;
    Quad position;
    struct ParticleTrail {
        s32 packedA;
        s32 packedB;
        s32 startColor;
        s32 endColor;
        s16 kind;
        s16 duration;
        s16 size;
        s16 scaleA;
        s16 scaleB;
    } trail;
} Particle;
extern Particle *part_alloc(int);
extern int FloatToInt(float);
extern float math_random_float_range(float, float);
extern void vec_pack_direction(float *, int *);
extern void vec_decode_byte_color(void *, void *);
extern u8 *g_particle_texture_table[];
extern u8 *g_part_tex_trail;

/* Allocates a trail particle and packs both endpoint directions and scales. A texture_flags
   value of -1 selects the default texture, otherwise the low 16 bits select the texture and bit
   16 switches the draw mode. */
Particle *part_spawn_trail(void *position, float *from, float *to, int start_color, int end_color, int kind, int duration, int size, int texture_flags)
{
    Particle *particle = part_alloc(2);
    float decoded_from[4], decoded_to[4];
    struct ParticleTrail *trail;
    if (particle != 0) {
        qcopy(&particle->position, position);
        particle->color = start_color;
        particle->fade = FloatToInt(4.0f) + 0x40;
        particle->phase = 0.0f;
        particle->flag1 = 0;
        particle->mode = 0x44;
        particle->alpha = FloatToInt(math_random_float_range(particle->phase, 255.0f));
        if (texture_flags == -1) {
            particle->texture = *g_part_tex_trail;
        } else {
            particle->texture = *g_particle_texture_table[texture_flags & 0xFFFF];
            if (texture_flags & 0x10000)
                particle->mode = 0x48;
        }
        particle->kind = kind;
        trail = &particle->trail;
        trail->scaleA = FloatToInt(from[3] * 210.00002f);
        trail->scaleB = FloatToInt(to[3] * 210.00002f);
        vec_pack_direction(from, &trail->packedA);
        vec_pack_direction(to, &trail->packedB);
        vec_decode_byte_color(decoded_from, &trail->packedA);
        vec_decode_byte_color(decoded_to, &trail->packedB);
        trail->startColor = start_color;
        trail->endColor = end_color;
        trail->kind = kind;
        trail->duration = duration;
        trail->size = size;
    }
    return particle;
}
