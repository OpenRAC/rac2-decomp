#include "names.h"
typedef struct { int a, b, c, d; } Ent;
extern Ent *g_owner_effect_slots __attribute__((sda));
extern int math_fast_float_d(void *);
/* Clears the entry with this key from a table of ten once it has finished. */
void effect_clear_finished_entry(int key) {
    int i;
    for (i = 0; i < 10; i++) {
        if (g_owner_effect_slots[i].b == key && math_fast_float_d(&g_owner_effect_slots[i].c)) {
            g_owner_effect_slots[i].b = 0;
            g_owner_effect_slots[i].a = 0;
        }
    }
}
