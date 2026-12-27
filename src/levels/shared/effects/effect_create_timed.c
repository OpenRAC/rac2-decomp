#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
extern unsigned char *g_effect_type_table;

/* Creates a timed effect entry at a position and fills in its owner, color, lifetime and size. */
unsigned char *effect_create_timed(void *position, void *data, int type, int owner,
                        unsigned char flags, short timer, unsigned char marker, float scale)
{
    Particle *effect = (unsigned char *)part_alloc(PARTICLE_TIMER_UNLESS_PERMANENT);
    unsigned char *payload;
    if (effect != 0) {
        payload = effect->data;
        vec_copy(effect->position, position);
        effect->color = owner;
        if (marker == 0xFF) {
            effect->draw_range = ((flags >> 5) << 4) + FloatToInt(4.0f);
            if (flags & 1)
                effect->blend = 0x48;
            else
                effect->blend = 0x44;
        } else {
            effect->draw_range = flags;
            effect->blend = marker;
        }
        effect->shape = 0;
        effect->texture = g_effect_type_table[type];
        effect->size = scale * 210000.0f;
        effect->timer = timer;
        effect->spin = 0xA0;
        *(void **)payload = data;
    }
    return effect;
}
