/* Source-shape reference: OpenRAC/rac1-decomp (GPL-3.0),
 * src/overlays/shared/hero_idle_and_animation.c. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"

typedef struct { u8 pad0[0x10]; u8 count; } AnimationEntry;
/* GNU zero-length array for the variable animation table. */
typedef struct { u8 pad0[0x48]; AnimationEntry *entries[0]; } AnimationTable;
typedef struct AnimationOwner {
    u8 pad0[0x24];
    AnimationTable *table;
    u8 pad28[0x43 - 0x28];
    u8 index;
    u8 pad44[0x5c - 0x44];
    float *scale;
} AnimationOwner;

/* Works out how fast the hero animation should play so it reaches a wanted frame in a set time. */
float AdjustHeroAnimationSpeedForTargetFrame(float frame, float duration, float amount, float blend_rate)
{
    float threshold = g_hero.anim_frame;
    float step;
    float negone = -1.0f;
    if (threshold < frame) {
        step = frame - threshold;
    } else {
        float rate = 2.0f;
        if (g_hero.anim_changing == 0)
            rate = 0.5f / g_hero.anim_frame_rate;
        {
            Moby *owner = g_hero.moby;
            int index = owner->next_seq;
            AnimationEntry *entry = ((AnimationTable *)owner->pclass)->entries[index];
            int count = entry->count;
            step = frame + (rate * (float)count - threshold);
        }
    }
    if (0.0f < duration) {
        float scale = g_hero.anim_frame_rate;
        if (g_hero.anim_changing != 0)
            scale = *(((AnimationOwner *)g_hero.moby))->scale;
        {
            float value = (amount * step) / (duration * scale);
            if (blend_rate == negone) {
                g_hero.anim_speed = value;
                return negone;
            }
            return ApproachValue(&g_hero.anim_speed, value, blend_rate);
        }
    }
    return 0.0f;
}
