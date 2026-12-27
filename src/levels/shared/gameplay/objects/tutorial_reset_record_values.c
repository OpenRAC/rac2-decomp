#include "common.h"
#include "structs/level_chunks.h"

typedef struct {
    u8 pad0[0x3A];
    s16 f3A;
    u8 pad1[4];
} LevelTfragOcclusionRecord;

extern LevelChunks g_level_chunks_l00;
extern LevelTfragOcclusionRecord *g_tfrag_render_data[1] __attribute__((sda));
extern s32 g_tfrag_count[1] __attribute__((sda));

/* Resets the tutorial-controlled value in every record to a default, or remaps it through the tutorial table. */
void level_reset_tfrag_occlusion(void)
{
    LevelTfragOcclusionRecord *rec;
    s16 *field;
    s32 remaining;
    s32 count;
    LevelChunks *state;

    if (g_level_chunks_l00.use_occlusion == 0) {
        remaining = g_tfrag_count[0];
        if (remaining <= 0)
            return;
        field = &g_tfrag_render_data[0]->f3A;
        do {
            *field = 0x7F80;
            field = (s16 *)((u8 *)field + 0x40);
            remaining--;
        } while (remaining != 0);
    } else {
        remaining = g_tfrag_count[0];
        if (remaining <= 0)
            return;
        rec = g_tfrag_render_data[0];
        state = &g_level_chunks_l00;
        count = remaining;
        do {
            rec->f3A = state->occlusion_bits[rec->f3A];
            rec = (LevelTfragOcclusionRecord *)((u8 *)rec + 0x40);
            count--;
        } while (count != 0);
    }
}
