/* func_L00_00338AE0 in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections). */
#include "common.h"

typedef int V4 __attribute__((mode(TI)));

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 w4;
    u8 b8;
    u8 b9;
    u16 s_a;
    f32 f_c;
    V4 v10;
    V4 v20;
    f32 f30;
    f32 f34;
    s32 i38;
} ObjectView;

/* Known payload fields beginning with the second full vector. */
typedef struct { V4 vector; f32 random, rate; s32 id; } EffectPayload;

extern void *part_alloc(s32 kind);
extern s32 math_random_int_below(s32 limit);
extern s32 FloatToInt(f32 value);
extern f32 math_random_float_range(f32 a, f32 b);
extern unsigned char *g_part_tex_random_tinted_effect;

/* Creates a short-lived visual effect at a position, with a random start color and a size set by the given value. */
ObjectView *part_spawn_random_tinted_effect(char *position, char *velocity, s32 payload_id, f32 size, f32 rate)
{
    ObjectView *particle = (ObjectView *)part_alloc(0x2E);
    f32 random_seed;
    u8 texture;
    EffectPayload *payload;

    if (particle != 0) {
        qcopy(&particle->v10, position);
        payload = (EffectPayload *)&particle->v20;
        particle->w4 = ((math_random_int_below(10) + 0x26) << 24) | 0x00808080;
        particle->b9 = FloatToInt(1.0f) + 0x20;
        particle->b3 = 0x48;
        particle->b1 = 1;
        texture = *g_part_tex_random_tinted_effect;
        particle->s_a = 5;
        particle->b2 = texture;
        particle->f_c = size * 210000.0f;
        qcopy(&payload->vector, velocity);
        random_seed = math_random_float_range(0.0f, 256.0f);
        payload->random = random_seed;
        particle->b8 = FloatToInt(random_seed);
        payload->rate = rate;
        payload->id = payload_id;
    }
    return particle;
}
