#include "common.h"
#include "structs/moby.h"
#include "include_asm.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosLinkedPairVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} AranosLinkedPairVars;

typedef int TI128 __attribute__((mode(TI)));
extern unsigned char *g_moby_array_base __attribute__((sda));
extern void moby_set_state(char *, int, int);
extern void part_spawn_masked_debris(char *, int, void *, unsigned char, float, float, float, float);
extern int PlayMobySound(int, int, char *);
extern void DeleteMoby(char *);

/* Waits until the two linked objects are gone, then plays a spark effect and removes itself. */
void linked_pair_watcher_update(Moby *obj) {
    AranosLinkedPairVars *child;
    char *table;
    unsigned int value;
    union { TI128 q; float f[4]; } words;

    child = obj->pvars;
    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        return;
    case 1:
        if (child->unk_04 > 0 && child->unk_08 > 0) {
            table = g_moby_array_base + (child->unk_04 << 8);
            if (table == 0 || (value = *(unsigned char *)(table + 0x20)) == 0xFE || value == 0xFD) {
                moby_set_state(obj, 2, -1);
            } else {
                table = g_moby_array_base + (child->unk_08 << 8);
                if (table == 0 || (value = *(unsigned char *)(table + 0x20)) == 0xFE || value == 0xFD) moby_set_state(obj, 2, -1);
            }
        }
        return;
    case 2:
        words.q = 0;
        words.f[1] = 0.10000001f;
        part_spawn_masked_debris(obj, 1, &words, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, obj);
        DeleteMoby(obj);
        return;
    default:
        return;
    }
}
