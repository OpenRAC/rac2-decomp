#include "common.h"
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
extern void part_kill(void *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern void FastVecAdd(void *, void *, void *);

/* Age a smoke particle: fade its colour towards grey and its alpha in and out. */
/* Updates a smoke puff: it ages, changes colour a little, fades in and out, and rises. */
void part_update_smoke(SmokeParticle *particle)
{
    SmokeMotion *motion = &particle->motion;
    float fraction;
    int red, green, blue, alpha;
    u32 color;
    if (motion->life < ++particle->age) {
        part_kill(particle);
        return;
    }
    fraction = IntToFloat(particle->age) / IntToFloat(motion->life);
    fraction = 1.0f - fraction;
    red = FloatToInt(IntToFloat(motion->red) + fraction * -0.001f) & 0xFF;
    green = FloatToInt(IntToFloat(motion->green) + fraction * -0.0011f) & 0xFF;
    blue = FloatToInt(IntToFloat(motion->blue) + fraction * -0.00111f) & 0xFF;
    if (particle->age < 30) {
        fraction = IntToFloat(particle->age) / IntToFloat(30);
        alpha = FloatToInt(IntToFloat(motion->alpha) * fraction) & 0xFF;
    } else {
        fraction = IntToFloat(particle->age - 30) / IntToFloat(motion->life - 30);
        fraction = 1.0f - fraction;
        alpha = FloatToInt(IntToFloat(motion->alpha) * fraction) & 0xFF;
    }
    color = alpha << 24;
    color |= blue << 16;
    color |= green << 8;
    color |= red;
    particle->color = color;
    particle->frame++;
    FastVecAdd(particle->position, particle->position, motion);
    motion->velocity[2] += 0.0005f;
}
