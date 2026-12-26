#include "names.h"
/* The effect records: a table of small sprites that belong to an owner. */
#include "structs/effect_record.h"
#include "vector_math.h"

extern u32 g_part_effect_table[];
extern u32 g_effect_record_table __attribute__((sda));
extern float g_effect_scale __attribute__((sda)); /* of the alpha of all the records */

/* Takes a block of memory for the effect records and marks all of them free. */
void part_init_effect_table(u32 table)
{
    u32 owner_field = table + 40952; /* the owner of the last record */
    int i;

    g_effect_record_table = table;
    for (i = EFFECT_RECORD_COUNT - 1; i >= 0; i--) {
        *(u32 *)owner_field = 0;
        owner_field -= sizeof(EffectRecord);
    }
    g_effect_scale = 1.0f;
    vec_clear_128(g_part_effect_table);
}

extern int fast_dec_word_timer(void *timer); /* counts a frame off a 32-bit timer; true when it has run out */

/* Updates the effect records of an owner: they fade, turn and drift more and more slowly, and some grow. */
void part_update_effect_records(u32 owner)
{
    int i;
    u32 offset;
    EffectRecord *record;
    float life_left;

    if (g_effect_record_table == 0) {
        return;
    }
    i = 0;
    offset = 0;
    while (1) {
        record = (EffectRecord *)(offset + g_effect_record_table);
        if ((u32)record->owner == owner) {
            float timer = IntToFloat(record->timer);
            float growth;

            life_left = timer / IntToFloat(record->life);
            record->alpha = FloatToInt((float)record->max_alpha * life_left);
            record->color = record->start_color;
            record->color = FastTweenColor(0x003F3F3F, record->start_color, (life_left * life_left) * life_left);
            record->angle = FastAddRotations(record->angle, record->turn);
            if (record->flags != 0) {
                growth = math_random_float_range(0.001f, 0.003f);
                record->size = record->size + growth;
            }
            FastVecAdd(record->position, record->position, record->velocity);
            FastVecScale(record->velocity, record->velocity, 0.99f);
            if (fast_dec_word_timer(&record->timer) != 0) {
                record->owner = 0;
            }
        }
        i++;
        offset += sizeof(EffectRecord);
        if (i >= EFFECT_RECORD_COUNT) {
            break;
        }
    }
}

extern void gfx_draw_billboard_quad(void *position, u32 texture, u32 color, int blend, float size, float to_camera,
                                    float angle);

/* Draws every effect record that is in use. */
void part_draw_effect_records(void)
{
    u32 offset;
    EffectRecord *record;
    int i;

    if (g_effect_record_table == 0) {
        return;
    }
    offset = 0;
    for (i = EFFECT_RECORD_COUNT - 1; i >= 0; i--) {
        record = (EffectRecord *)(g_effect_record_table + offset);
        if (record->owner != 0) {
            float alpha;
            int blend;
            int blend_bits;

            blend = 1;
            blend_bits = record->flags >> 1;
            if (blend_bits != 0) {
                blend = blend_bits != 1;
            }
            alpha = (float)record->alpha * g_effect_scale;
            gfx_draw_billboard_quad(record, record->texture, record->color | ((u32)(int)alpha << 24), blend,
                                    record->size, 0.001f, record->angle);
        }
        offset += sizeof(EffectRecord);
    }
}
