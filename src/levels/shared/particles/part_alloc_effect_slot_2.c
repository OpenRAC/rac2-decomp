#include "common.h"
#include "structs/vector.h"
#include "game/math.h"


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

extern LightSlot g_point_light_states_l00[];
extern PointLight g_point_lights_l00[];
extern u8 g_light_buffers_l00[][0x400];

/* Takes one of eight point lights (assumed) and sets it up. Returns its index, or -1 when all are in use. */
int part_l00_alloc_effect_slot_2(void *position, float radius, float unk_0C, float red, float green, float blue)
{
    int i;
    PointLight *light;
    LightSlot *slot;

    for (i = 0; i < LIGHT_COUNT; i++) {
        if (g_point_light_states_l00[i].used == 0) {
            break;
        }
    }
    if (i == LIGHT_COUNT) {
        return -1;
    }
    slot = &g_point_light_states_l00[i];
    light = &g_point_lights_l00[i];
    vec_copy(light->position, position);
    light->position[3] = radius;
    light->color[0] = red;
    light->color[1] = green;
    light->color[2] = blue;
    light->unk_0C = unk_0C;
    FastMemZero16(slot, sizeof(LightSlot));
    slot->used = 1;
    slot->buffer = g_light_buffers_l00[i];
    return i;
}
