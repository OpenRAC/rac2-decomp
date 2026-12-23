#include "include_asm.h"
#include "names.h"

/* func_002BB838 (236 bytes, 28 places).
 *
 * The old draft was retail's body but for the 4.0f of func_00283CF0: the
 * reload hoisted the constant above the 16-byte copy.  The qcopy barrier
 * keeps the copy first, in retail's order.  Matches 28/28 in USA v1.01,
 * PAL and USA v2.00.
 */
extern void *part_alloc(int kind);
extern int FloatToInt(float f);
extern float IntToFloat(int n);
extern unsigned char *g_color_blend_textures;

typedef int Quadword __attribute__((mode(TI)));

/* Spawns a particle (kind 8) that moves with a velocity and blends from color to end_color over
   its life, changing size by size_change in total. Does nothing when life is 0. */
void part_spawn_color_blend(void *position, void *velocity, int color, int end_color, int life, float size_change)
{
    void *particle;
    char *motion;
    int fade_value;
    float size_step;

    if (life == 0)
        return;
    particle = part_alloc(8);
    if (particle == 0)
        return;
    *(Quadword *)((char *)particle + 0x10) = *(Quadword *)position;
    *(int *)((char *)particle + 4) = color;
    fade_value = FloatToInt(4.0f);
    motion = (char *)particle + 0x20;
    *(unsigned char *)((char *)particle + 9) = (unsigned char)(fade_value - 0x60);
    *(unsigned char *)((char *)particle + 3) = 0x48;
    *(unsigned char *)((char *)particle + 1) = 0;
    *(int *)((char *)particle + 0xC) = 0;
    *(unsigned char *)((char *)particle + 8) = 0;
    *(unsigned char *)((char *)particle + 2) = *g_color_blend_textures;
    *(Quadword *)motion = *(Quadword *)velocity;
    *(short *)((char *)particle + 0xA) = life;
    *(int *)(motion + 0x18) = life;
    size_step = size_change / IntToFloat(life);
    *(int *)(motion + 0x14) = end_color;
    *(int *)(motion + 0x10) = color;
    *(float *)(motion + 0x1C) = size_step;
}
