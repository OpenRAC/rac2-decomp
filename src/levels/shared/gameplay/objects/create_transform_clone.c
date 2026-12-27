#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"


/* Creates an object of class 0x10E3 that copies the position and orientation of the given object. */
char *CreateTransformClone(Moby *source, float scale_factor)
{
    Moby *new_obj = CreateMoby(MOBY_CLASS_SPACESHIP_ATTACHMENT_15);

    if (new_obj != 0) {
        int i;
        VecQuad *src;
        VecQuad *dst;
        char *vars = new_obj->pvars;
        new_obj->update_dist = 0xFF;
        new_obj->draw_dist = 0xFF;
        new_obj->in_view = 1;
        new_obj->alpha = 0x60;
        new_obj->flags |= MOBY_SEE_THROUGH | MOBY_OWN_MATRIX;
        new_obj->state = 0;
        *(char **)vars = source;
        dst = (VecQuad *)new_obj->position;
        src = (VecQuad *)source->position;
        qcopy(dst, src);
        {
            src = (VecQuad *)source->rot_rows;
            i = 0;
            dst = (VecQuad *)new_obj->rot_rows;
            do {
                *dst++ = *src++;
                i++;
            } while (i < 3);
        }
        new_obj->scale = new_obj->pclass->scale * scale_factor;
        refresh_moby_spatial_bounds(new_obj);
    }
    return new_obj;
}
