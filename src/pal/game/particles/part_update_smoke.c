#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/particles.h"

typedef struct {
    f32 velocity[3];
    u8 pad0C[8];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    s16 life;
} SmokeMotion;
typedef struct {
    u8 used;
    u8 flag1;
    u8 texture;
    u8 mode;
    u32 color;
    u8 frame;
    u8 fade;
    s16 age;
    f32 phase;
    f32 position[4];
    SmokeMotion motion;
} SmokeParticle;

/* Age a smoke particle: fade its colour towards grey and its alpha in and out. */
void part_update_smoke_pal(SmokeParticle *particle)
{
    SmokeMotion *m = &particle->motion;
    float fraction;
    int r, g, b, a;
    u32 color;
    if (m->life < ++particle->age) {
        part_kill(particle);
        return;
    }
    fraction = IntToFloat(particle->age) / IntToFloat(m->life);
    fraction = 1.0f - fraction;
    r = FloatToInt(IntToFloat(m->red) + fraction * -0.001f) & 0xFF;
    g = FloatToInt(IntToFloat(m->green) + fraction * -0.0011f) & 0xFF;
    b = FloatToInt(IntToFloat(m->blue) + fraction * -0.00111f) & 0xFF;
    if (particle->age < 25) {
        fraction = IntToFloat(particle->age) / IntToFloat(25);
        a = FloatToInt(IntToFloat(m->alpha) * fraction) & 0xFF;
    } else {
        fraction = IntToFloat(particle->age - 25) / IntToFloat(m->life - 25);
        fraction = 1.0f - fraction;
        a = FloatToInt(IntToFloat(m->alpha) * fraction) & 0xFF;
    }
    color = a << 24;
    color |= b << 16;
    color |= g << 8;
    color |= r;
    particle->color = color;
    particle->frame++;
    FastVecAdd(particle->position, particle->position, m);
    m->velocity[2] += PAL_ACCEL(0.0005f);
}
