#include "common.h"

/* SpawnShockwaveRingMoby: a type-0x70 moby with a random direction and its child state.
 * -g gives the pre-div.s nop (a line label before the multiply). */
typedef int TI __attribute__((mode(TI)));

extern char *CreateMoby(s32);
extern float math_random_float_range(float low, float high);
extern void set_moby_color(void *moby, u8 r, u8 g, u8 b);
extern float IntToFloat(s32 value);
extern void func_002A0F48(void *moby);

/* Creates a shockwave ring moby at `pos` with random rotation, the given color and alpha, and a
   full size of `scale` times its class scale. It starts at 4/`duration` of that size. Returns
   the moby, or 0 if none could be created. */
char *part_spawn_shockwave_ring(char *parent, char *pos, char *childpos, s32 duration, u8 r, u8 g, u8 b, u8 alpha, f32 scale)
{
    char *moby;
    char *vars;
    char rotation_copy[16];
    float rotation[4];

    moby = CreateMoby(0x70 /* moby class 112 */);
    if (moby != 0) {
        vars = *(char **)(moby + 0x68);
        *(TI *)rotation = 0;
        rotation[0] = math_random_float_range(-3.1415927f, 3.1415927f);
        rotation[1] = math_random_float_range(-3.1415927f, 3.1415927f);
        rotation[2] = math_random_float_range(-3.1415927f, 3.1415927f);
        *(TI *)rotation_copy = *(TI *)rotation;
        *(u8 *)(moby + 0x20) = 0;
        *(u8 *)(moby + 0x23) = alpha;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(u16 *)(moby + 0x32) = 0xFF;
        *(u8 *)(moby + 0x31) = 1;
        set_moby_color(moby, r, g, b);
        *(f32 *)(vars + 0x18) = *(f32 *)(moby + 0x2C) * scale;
        *(s32 *)(moby + 0x2C) = 0;
        *(char **)(vars + 0x10) = parent;
        qcopy(moby + 0x10, pos);
        qcopy(vars, childpos);
        qcopy(moby + 0xF0, rotation_copy);
        *(s32 *)(vars + 0x14) = duration;
        *(u16 *)(vars + 0x1C) = *(u16 *)(vars + 0x14) - 4;
        *(f32 *)(moby + 0x2C) = IntToFloat(duration - (short)(*(u16 *)(vars + 0x14) - 4))
                * *(f32 *)(vars + 0x18) / IntToFloat(*(s32 *)(vars + 0x14));
        *(u16 *)(vars + 0x1E) = alpha;
        func_002A0F48(moby);
    }
    return moby;
}
