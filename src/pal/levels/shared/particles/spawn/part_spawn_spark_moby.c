#include "include_asm.h"


#include "common.h"
#include "structs/moby.h"
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern void vec_scale_to_length(void *, void *, float);

/* Creates one small flying particle object (moby class 4535) at the given spot, moving in the given direction. */
char *part_spawn_spark_moby_pal(Moby *moby, void *position, void *velocity, int kind, float size, float life)
{
    Moby *obj = CreateMoby(0x11B7 /* moby class 4535 */);
    u8 *vars;
    int red, green, blue, green_alpha;
    if (obj) {
        obj->update_dist = (s8)moby->update_dist;
        vars = obj->pvars;
        obj->draw_dist = (u8)(s8)moby->update_dist;
        obj->state = 0;
        *(float *)(vars + 0x38) = life;
        *(float *)(vars + 0x34) = size * 0.12483149f;
        *(float *)(vars + 0x44) = math_random_float_range(0.5f, 1.0f) * 0.020000001f;
        vars[0x4C] = kind;
        qcopy(obj->position, position);
        qcopy(vars, position);
        qcopy(vars + 0x20, velocity);
        qcopy(vars + 0x10, velocity);
        *(float *)(vars + 0x18) = 0;
        vec_scale_to_length(vars + 0x10, vars + 0x10, 1.0f);
        if (!kind) {
            obj->flags &= ~MOBY_HIDDEN;
            obj->alpha = 0x50;
            obj->in_view = 1;
            obj->parts_left = (1 << math_random_int_below(4)) - 0x8000;
        } else {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
            vars[0x4E] = 0x44;
            vars[0x4F] = 0x46;
            obj->alpha = 0x7F;
            if (math_random_int_below(2)) { u8 t = vars[0x4E]; vars[0x4E] = vars[0x4F]; vars[0x4F] = t; }
            vars[0x4D] = math_random_int_below(2);
            if ((u8)vars[0x4D]) {
                *(float *)(vars + 0x50) = math_random_float_range(0.2f, 0.3f);
                *(float *)(vars + 0x54) = math_random_float_range(0.1f, 0.15f);
            } else {
                *(float *)(vars + 0x50) = math_random_float_range(0.1f, 0.15f);
                *(float *)(vars + 0x54) = math_random_float_range(0.2f, 0.3f);
            }
            red = math_random_int_range(100,127);
            green = math_random_int_range(100,127);
            blue = math_random_int_range(100,127);
            green_alpha = (green << 8) | 0x7F000000;
            *(u32 *)(vars + 0x58) = (red << 16) | green_alpha | blue;
        }
    }
    return obj;
}

