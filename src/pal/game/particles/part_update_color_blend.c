#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"
#include "structs/particles/simple_types.h"

extern unsigned char *g_color_blend_textures;

/* blends a sub-object into a position, adds a float field, stores an interpolated value in the
   word at +4 and scales the frame count into a byte table at +2 */
void part_update_color_blend_pal(Particle *particle)
{
    ColorBlendData *motion = (ColorBlendData *)particle->data;
    unsigned int color;
    float total_life;

    FastVecAdd(particle->position, particle->position, motion->velocity);
    if (FastDecTimer(&particle->timer) != 0) {
        part_kill(particle);
        return;
    }
    particle->size = particle->size + motion->growth;
    total_life = IntToFloat(motion->life);
    color = FastTweenColor(motion->start_color, motion->end_color,
                      (float)particle->timer / total_life);
    particle->color = color;
    if (particle->timer < 5) {
        particle->color = (color & 0xFFFFFF) | (((int)(particle->timer * (color >> 24))) / 5 << 24);
    }
    particle->texture = g_color_blend_textures[((motion->life - particle->timer) * 10) / motion->life];
}

/* decays a float field by 0.04 with a saturating early-out that consults a helper and returns; otherwise adds 12000 to a second field, nudges a third by 0.0484 while it stays below 0.225, merges two 255-scaled byte lanes into a header word, hands a sub-object to two helpers and decrements a byte counter */
void part_update_sparkle_pal(Particle *particle)
{
    SparkleData *motion = (SparkleData *)particle->data;
    float fade_left;
    int blue, alpha;
    int old_color;

    fade_left = motion->alpha + (-0.048f);
    motion->alpha = fade_left;
    if (fade_left <= 0.0f || FastDecTimer(&particle->timer) != 0) {
        part_kill(particle);
        return;
    }
    particle->size = particle->size + 14400.001f;
    if (motion->blue < 0.225f) {
        motion->blue = motion->blue + 0.058080003f;
    }
    blue = FloatToInt(motion->blue * 255.0f) & 0xff;
    alpha = FloatToInt(motion->alpha * 255.0f);
    old_color = (u16)particle->color;
    particle->color = old_color | (blue << 16) | (alpha << 24);
    FastVecAdd(particle->position, particle->position, motion->velocity);
    FastVecScale(motion->velocity, motion->velocity, 0.88f);
    particle->spin = particle->spin - 1;
}
