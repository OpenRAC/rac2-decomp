#include "common.h"
#include "structs/moby.h"

extern void func_002A0F48(void *);

typedef int TI128 __attribute__((mode(TI)));

/* Creates an object of class 0x10E3 that copies the position and orientation of the given object. */
char *CreateTransformClone(char *source, float scale_factor)
{
    Moby *new_obj = CreateMoby(0x10E3);

    if (new_obj != 0) {
        int i;
        TI128 *src;
        TI128 *dst;
        char *vars = new_obj->pvars;
        new_obj->update_dist = 0xFF;
        new_obj->draw_dist = 0xFF;
        new_obj->in_view = 1;
        new_obj->alpha = 0x60;
        new_obj->flags |= 0x108;
        new_obj->state = 0;
        *(char **)vars = source;
        dst = (TI128 *)new_obj->position;
        src = (TI128 *)(source + 0x10);
        qcopy(dst, src);
        {
            src = (TI128 *)(source + 0xC0);
            i = 0;
            dst = (TI128 *)new_obj->rot_rows;
            do {
                *dst++ = *src++;
                i++;
            } while (i < 3);
        }
        new_obj->scale = *(float *)(new_obj->pclass + 0x24) * scale_factor;
        func_002A0F48(new_obj);
    }
    return new_obj;
}
