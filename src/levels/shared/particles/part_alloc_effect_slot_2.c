#include "common.h"

typedef int Quad __attribute__((mode(TI)));

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ void *buffer;
    /* 0x10 */ s32 used;
    /* 0x14 */ u8 unk_14[0x1C];
} LightSlot;

/* A point light (assumed). */
typedef struct {
    f32 color[3]; /* red, green, blue */
    f32 unk_0C;
    f32 position[4]; /* w: its radius */
} PointLight;

#define LIGHT_COUNT 8

extern LightSlot g_effect_slot_records[];
extern PointLight g_light_table[];
extern u8 g_effect_slot_buffers[][0x400];
extern void mem_fast_helper_b(void *memory, int size); /* clears it (assumed) */

/* Takes one of eight point lights (assumed) and sets it up. Returns its index, or -1 when all are in use. */
int part_l00_alloc_effect_slot_2(void *position, float radius, float unk_0C, float red, float green, float blue)
{
    int i;
    PointLight *light;
    LightSlot *slot;

    for (i = 0; i < LIGHT_COUNT; i++) {
        if (g_effect_slot_records[i].used == 0) {
            break;
        }
    }
    if (i == LIGHT_COUNT) {
        return -1;
    }
    slot = &g_effect_slot_records[i];
    light = &g_light_table[i];
    *(Quad *)light->position = *(Quad *)position;
    light->position[3] = radius;
    light->color[0] = red;
    light->color[1] = green;
    light->color[2] = blue;
    light->unk_0C = unk_0C;
    mem_fast_helper_b(slot, sizeof(LightSlot));
    slot->used = 1;
    slot->buffer = g_effect_slot_buffers[i];
    return i;
}
