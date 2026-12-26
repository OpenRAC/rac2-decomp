#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern char *moby_get_private_value_4(void *);
extern void moby_init_child_from_parent(void *, void *);
extern void moby_set_light_color(void *, unsigned int);
extern void euler_rotation_basis(void *, void *);
extern void func_002A10E8(void *);
extern float FastSin(float);
extern void vec_random_direction(void *, float, float);
extern float square_root(float);
extern void update_moby_animation_state(void *);
extern void func_PAL_002A0F68(void *);
extern void cam_moby_init_tracking_pal(void *, int, int, void *, void *, float, unsigned char);
extern void moby_fade_out_update_pal(void);

/* Creates a camera object, inherits the parent's settings and initializes tracking. */
char *cam_moby_create_pal(Moby *parent, int mode, int type, int index,
                  void *position, void *rotation, void *target,
                  unsigned char tag, float spread, float speed)
{
    float vector[4];
    Moby *obj;
    unsigned char *color;
    unsigned int packed = 0;
    obj = CreateMoby(type);
    color = moby_get_private_value_4(parent);
    if (color) {
        int green = (color[5] << 8) | (-2147483647 - 1);
        int blue = color[6] << 16;
        packed = blue | green | color[4];
    }
    if (obj) {
        moby_init_child_from_parent(obj, parent);
        if (packed)
            moby_set_light_color(obj, packed);
        *(VecQuad *)obj->position = *(VecQuad *)position;
        {
            void *orientation = (char *)obj->rot;
            qcopy(orientation, rotation);
            euler_rotation_basis(obj->rot_rows, orientation);
        }
        if (parent) {
            obj->scale =
                *(float *)((char *)obj->pclass + 0x24) *
                (parent->scale /
                 *(float *)(((u8 *)parent->pclass) + 0x24));
        }
        func_002A10E8(obj);
        obj->flags = (obj->flags | 0x100) & ~0x20;
        if (parent && (parent->flags & 0x800))
            obj->flags |= 0x800;
        obj->collision = 0;
        *(char **)(obj->pvars + 0x54) = parent;
        spread = FastSin(spread * 0.00017453295f);
        vec_random_direction(vector, spread, spread);
        spread = spread * spread;
        vector[3] = square_root(1.0f - spread);
        if (mode == 1) {
            if (parent) {
                obj->seq = (s8)parent->next_seq;
                obj->next_seq = (s8)parent->next_seq;
            }
            update_moby_animation_state(obj);
            *(int *)&obj->anim_speed = 0;
            *(int *)&obj->anim_time = 0;
            func_PAL_002A0F68(obj);
        }
        cam_moby_init_tracking_pal(obj, mode, index, target, vector, speed, tag);
        if (obj->parts_left & 0x8000) {
            if (obj->flags & 0x10)
                obj->flags &= ~0x10;
        }
        obj->update = moby_fade_out_update_pal;
    }
    return obj;
}
