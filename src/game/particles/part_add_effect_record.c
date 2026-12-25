#include "structs/effect_record.h"

typedef int RecordTi16 __attribute__((mode(TI)));

extern u32 g_effect_record_table __attribute__((sda));

/* Copies a record into the first free one of the table and gives it to an owner. */
void part_add_effect_record(u32 owner, EffectRecord *source)
{
    u32 base;
    u32 cursor;
    u32 velocity;
    u32 source_velocity;
    int i;

    base = g_effect_record_table;
    if (base == 0) {
        return;
    }
    i = 0;
    source_velocity = (u32)source->velocity;
    /* KEPT: from base, not from cursor, and all four in this order: retail counts both up by a record. */
    velocity = base + 16;
    cursor = base;
    while (i < EFFECT_RECORD_COUNT) {
        if (((EffectRecord *)cursor)->owner == 0) {
            ((EffectRecord *)cursor)->alpha = source->alpha;
            ((EffectRecord *)cursor)->flags = source->flags;
            ((EffectRecord *)cursor)->color = source->color;
            ((EffectRecord *)cursor)->life = source->life;
            ((EffectRecord *)cursor)->angle = source->angle;
            ((EffectRecord *)cursor)->turn = source->turn;
            ((EffectRecord *)cursor)->size = source->size;
            ((EffectRecord *)cursor)->max_alpha = source->max_alpha;
            ((EffectRecord *)cursor)->start_color = source->start_color;
            ((EffectRecord *)cursor)->timer = source->timer;
            ((EffectRecord *)cursor)->texture = source->texture;
            *(RecordTi16 *)cursor = *(RecordTi16 *)source;
            *(RecordTi16 *)velocity = *(RecordTi16 *)source_velocity;
            ((EffectRecord *)cursor)->owner = (void *)owner;
            return;
        }
        i++;
        velocity += sizeof(EffectRecord);
        cursor += sizeof(EffectRecord);
    }
}
