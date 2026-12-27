#include "common.h"
#include "structs/particle.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

/* the second half of the record, at +0x20 */
typedef struct {
    u8  pad00[0xC];
    f32 field0C;
    f32 field10;
    f32 field14;
    s16 field18;
    s16 field1A;
    f32 field1C;
} L06RecordTail;

/* the level's pointer to the byte the record carries in its second flag byte */
extern u8 *g_particle_record_byte_ptr; /* the picture */

/* part_spawn_spinning_effect_record_pal, the PAL copy of part_spawn_spinning_effect_record: the same C, where the
   spin halfword spin_rate is scaled for 50 Hz once before its two uses. */
void part_spawn_spinning_effect_record_pal(void *start, void *end, u32 spin_rate, f32 size, f32 speed) {
    Particle *particle = (u32)part_alloc(PARTICLE_SPARK_EMITTING);
    L06RecordTail *emitter;
    VecQuad velocity_copy;

    if (particle != 0) {
        *(VecQuad *)particle->position = *(VecQuad *)start;
        emitter = (L06RecordTail *)particle->data;
        particle->color = 0x50502010;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.5f, 4);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 0;
        particle->texture = *g_particle_record_byte_ptr;
        particle->size = size * 105000.0f;
        particle->spin = (u8)math_random_int_below(0xFF);
        spin_rate = PAL_FRAMES(spin_rate);
        particle->timer = (u16)spin_rate;
        velocity_copy = *(VecQuad *)end;
        *(VecQuad *)particle->data = velocity_copy;
        emitter->field0C = IntToFloat((s16)spin_rate);
        emitter->field10 = 0.5f;
        emitter->field14 = size;
        emitter->field18 = 0;
        emitter->field1C = speed;
        emitter->field1A = (s16)(math_random_int_below(6) - 3);
    }
}
