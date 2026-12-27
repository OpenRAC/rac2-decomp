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
extern u8 *g_particle_record_byte_ptr;

/* part_spawn_spinning_effect_record_pal, the PAL copy of part_spawn_spinning_effect_record: the same C, where the
   spin halfword spin_rate is scaled for 50 Hz once before its two uses. */
void part_spawn_spinning_effect_record_pal(void *start, void *end, u32 spin_rate, f32 size, f32 speed) {
    Particle *particle = (u32)part_alloc(0x53);
    L06RecordTail *tail;
    VecQuad end_copy;

    if (particle != 0) {
        *(VecQuad *)particle->position = *(VecQuad *)start;
        tail = (L06RecordTail *)particle->data;
        particle->color = 0x50502010;
        particle->draw_range = (u8)(FloatToInt(2.0f) + 0x40);
        particle->blend = 0x48;
        particle->shape = 0;
        particle->texture = *g_particle_record_byte_ptr;
        particle->size = size * 105000.0f;
        particle->spin = (u8)math_random_int_below(0xFF);
        spin_rate = PAL_FRAMES(spin_rate);
        particle->timer = (u16)spin_rate;
        end_copy = *(VecQuad *)end;
        *(VecQuad *)particle->data = end_copy;
        tail->field0C = IntToFloat((s16)spin_rate);
        tail->field10 = 0.5f;
        tail->field14 = size;
        tail->field18 = 0;
        tail->field1C = speed;
        tail->field1A = (s16)(math_random_int_below(6) - 3);
    }
}
