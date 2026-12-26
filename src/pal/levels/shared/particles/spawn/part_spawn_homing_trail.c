#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

typedef float Vector[4] __attribute__((aligned(16)));


/* A word read through $gp; USA v1.01 reads a halfword here. */
extern s32 g_homing_trail_value __attribute__((sda));

/* part_spawn_homing_trail_pal, the PAL copy of part_spawn_homing_trail: the same C, where the halfword read
   becomes a word read scaled to 50 Hz. */
void part_spawn_homing_trail_pal(u32 colour, Vector point, u8 *handle)
{
    Vector target;
    Vector step;
    Vector offset;
    u8 *record;

    *(VecQuad *)target = *(VecQuad *)point;
    record = part_alloc(0x1F);
    if (record == 0)
        return;
    FastVecSub(offset, target, handle + 0x10);
    *(VecQuad *)step = *(VecQuad *)offset;
    FastVecScale(step, step, 0.25f);
    FastVecAdd(offset, handle + 0x10, step);
    *(VecQuad *)(record + 0x10) = *(VecQuad *)offset;
    *(VecQuad *)(record + 0x20) = *(VecQuad *)target;
    *(u32 *)(record + 0x4) = colour;
    *(u32 *)(record + 0xC) = colour & 0xFFFFFF;
    record[0x9] = FloatToInt(4.0f) + 0x70;
    record[0x3] = 0x44;
    record[0x1] = 2;
    *(u16 *)(record + 0xA) = (g_homing_trail_value * 5 + 2) / 6;
    *(u8 **)(record + 0x30) = handle;
}
