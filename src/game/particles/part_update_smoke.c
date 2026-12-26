#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[3];
    u8 unk_0C[8];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    s16 life;
} SmokeMotion;

/* Updates a smoke puff: it ages, changes colour a little, fades in and out, and rises. */
void part_update_smoke(Particle *particle)
{
    SmokeMotion *motion = (SmokeMotion *)particle->data;
    float fraction;
    int red, green, blue, alpha;
    u32 color;
    if (motion->life < ++particle->timer) {
        part_kill(particle);
        return;
    }
    fraction = IntToFloat(particle->timer) / IntToFloat(motion->life);
    fraction = 1.0f - fraction;
    /* BUG: the colour should change with the age too, but it does so by a thousandth of one unit. */
    red = FloatToInt(IntToFloat(motion->red) + fraction * -0.001f) & 0xFF;
    green = FloatToInt(IntToFloat(motion->green) + fraction * -0.0011f) & 0xFF;
    blue = FloatToInt(IntToFloat(motion->blue) + fraction * -0.00111f) & 0xFF;
    if (particle->timer < 30) {
        fraction = IntToFloat(particle->timer) / IntToFloat(30);
        alpha = FloatToInt(IntToFloat(motion->alpha) * fraction) & 0xFF;
    } else {
        fraction = IntToFloat(particle->timer - 30) / IntToFloat(motion->life - 30);
        fraction = 1.0f - fraction;
        alpha = FloatToInt(IntToFloat(motion->alpha) * fraction) & 0xFF;
    }
    color = alpha << 24;
    color |= blue << 16;
    color |= green << 8;
    color |= red;
    particle->color = color;
    particle->spin++;
    FastVecAdd(particle->position, particle->position, motion->velocity);
    motion->velocity[2] += 0.0005f;
}
