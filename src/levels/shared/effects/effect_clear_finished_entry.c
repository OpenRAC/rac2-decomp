#include "common.h"
#include "game/math.h"
typedef struct { int a, b, c, d; } EffectClearFinishedEntry;
extern EffectClearFinishedEntry *g_owner_effect_slots __attribute__((sda));
/* Clears the entry with this key from a table of ten once it has finished. */
void effect_clear_finished_entry(struct Moby *key) {
    int i;
    for (i = 0; i < 10; i++) {
        if (g_owner_effect_slots[i].b == key && fast_dec_word_timer(&g_owner_effect_slots[i].c)) {
            g_owner_effect_slots[i].b = 0;
            g_owner_effect_slots[i].a = 0;
        }
    }
}
