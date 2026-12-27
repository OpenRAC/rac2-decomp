#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/ui.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern void func_PAL_002A0F68(void *);
extern void cam_moby_init_tracking_pal(void *, int, int, void *, void *, float, unsigned char);
extern void moby_fade_out_update_pal(void);

/* Creates a camera object, inherits the parent's settings and initializes tracking. */
Moby *cam_moby_create_pal(Moby *parent, int mode, int type, int index,
                  void *position, void *rotation, void *target,
                  unsigned char tag, float spread, float speed)
{
    float vector[4];
    Moby *obj;
    HitReaction *color;
    unsigned int packed = 0;
    obj = CreateMoby(type);
    color = moby_get_hit_reaction(parent);
    if (color) {
        int green = (color->fade.normal[1] << 8) | (-2147483647 - 1);
        int blue = color->fade.normal[2] << 16;
        packed = blue | green | color->fade.normal[0];
    }
    if (obj) {
        moby_init_child_from_parent(obj, parent);
        if (packed)
            moby_set_light_color(obj, packed);
        vec_copy(obj->position, position);
        {
            void *orientation = obj->rot;
            qcopy(orientation, rotation);
            euler_rotation_basis(obj->rot_rows, orientation);
        }
        if (parent) {
            obj->scale =
                obj->pclass->scale *
                (parent->scale /
                 parent->pclass->scale);
        }
        refresh_moby_spatial_bounds_from_basis(obj);
        obj->flags = (obj->flags | 0x100) & ~0x20;
        if (parent && (parent->flags & 0x800))
            obj->flags |= 0x800;
        obj->collision = 0;
        *(char **)(obj->pvars + 0x54) = parent;
        spread = FastSin(spread * PAL_SPEED(DEG_PER_SEC_SQ(30)));
        vec_random_direction(vector, spread, spread);
        spread = spread * spread;
        vector[3] = square_root(1.0f - spread);
        if (mode == 1) {
            if (parent) {
                obj->seq = (s8)parent->next_seq;
                obj->next_seq = (s8)parent->next_seq;
            }
            update_moby_animation_state(obj);
            obj->anim_speed = 0;
            obj->anim_time = 0;
            func_PAL_002A0F68(obj);
        }
        cam_moby_init_tracking_pal(obj, mode, index, target, vector, speed, tag);
        if (obj->parts_left & 0x8000) {
            if (obj->flags & MOBY_GLOWS)
                obj->flags &= ~MOBY_GLOWS;
        }
        obj->update = moby_fade_out_update_pal;
    }
    return obj;
}
