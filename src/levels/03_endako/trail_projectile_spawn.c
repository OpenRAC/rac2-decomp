#include "common.h"
#include "structs/moby.h"

extern char *func_3113F0(s32);
extern void func_32AA20(char *, char *);
extern f32 func_2EF670(f32, f32);
extern f32 func_2EF110(f32 *);
extern f32 g_trail_projectile_scale __attribute__((sda));

/* Creates a moby of class 2562 at the given spot, pointing along the given direction, and returns it (or 0 if none was made). */
char *trail_projectile_spawn(char *parent, char *position, f32 *direction, s32 lifetime)
{
    Moby *new_moby = func_3113F0(0xA02 /* moby class 2562 */);
    char *vars;

    if (new_moby != 0) {
        vars = new_moby->pvars;
        func_32AA20(new_moby, parent);
        qcopy(new_moby->position, position);
        qcopy(vars, direction);
        new_moby->rot[2] = func_2EF670(direction[0], direction[1]);
        {
            f32 horizontal_length = func_2EF110(direction);
            f32 angle = -func_2EF670(horizontal_length, direction[2]);
            f32 scale = g_trail_projectile_scale;

            new_moby->rot[1] = angle;
            *(s32 *)(vars + 0x30) = 0x78;
            *(s32 *)(vars + 0x38) = lifetime;
            new_moby->scale = *(f32 *)((u32)((u8 *)new_moby->pclass) + 0x24)
                * scale;
        }
    }
    return new_moby;
}
