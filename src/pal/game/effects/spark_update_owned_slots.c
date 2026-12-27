#include "common.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x8C];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x4];
    /* 0x94 */ s32 unk_94;
} SparkUpdateOwnedSlotsEntry;

extern int g_spark_slot_pool;

/* Updates every spark slot owned by this object and adds small glow sprites while they fly. */
void spark_update_owned_slots_pal(char *owner)
{
    int offset = 0;
    int count = 0xB;
    SparkUpdateOwnedSlotsEntry *entry;
    char *sparkTexture;
    float f;

    do {
        count--;
        entry = (char *)(offset + (unsigned int)g_spark_slot_pool);
        if (entry->unk_8C == (int)owner) {
            gfx_draw_lightning_bolt_ribbon(owner, entry);
            if (entry->unk_94 == 0) {
                sparkTexture = math_random_int_range(0x50, 0x60);
                f = math_random_angle();
                gfx_draw_glow_sprite((u8 *)entry + 0x30, 0x103080, 0.5f, sparkTexture, f, 0x31, 2);
                sparkTexture = math_random_int_range(0x50, 0x60);
                f = math_random_angle();
                gfx_draw_glow_sprite((u8 *)entry + 0x30, 0xFFFFFF, 0.3f, sparkTexture, f, 0x31, 2);
            }
        }
        offset += 0xA0;
    } while (count >= 0);
}
