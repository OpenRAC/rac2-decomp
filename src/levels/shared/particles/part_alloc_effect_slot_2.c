#include "include_asm.h"
#include "names.h"
typedef int Q128 __attribute__((mode(TI)));

typedef struct {
    char pad0[0xC];
    void *buf;
    int used;
    char pad14[0x30 - 0x14];
} Slot;

typedef struct {
    float f0;
    float f4;
    float f8;
    float fC;
    float v10[4];
} Info;

extern Slot g_effect_slot_records[];
extern Info g_light_table[];
extern char g_effect_slot_buffers[][0x400];
extern void mem_fast_helper_b(void *, int);

/* Takes a free slot out of eight and sets up its record with a position, a radius and a color;
   this is probably a point light. Returns the slot number, or -1 when all eight are in use. */
int part_l00_alloc_effect_slot_2(void *position, float radius, float b, float red, float green, float blue)
{
    int i;
    Info *light;
    Slot *slot;

    for (i = 0; i < 8; i++) {
        if (g_effect_slot_records[i].used == 0)
            break;
    }
    if (i == 8)
        return -1;
    slot = &g_effect_slot_records[i];
    light = &g_light_table[i];
    *(Q128 *)light->v10 = *(Q128 *)position;
    light->v10[3] = radius;
    light->f0 = red;
    light->f4 = green;
    light->f8 = blue;
    light->fC = b;
    mem_fast_helper_b(slot, 0x30);
    slot->used = 1;
    slot->buf = g_effect_slot_buffers[i];
    return i;
}
