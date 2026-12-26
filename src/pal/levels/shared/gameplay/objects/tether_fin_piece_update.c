#include "common.h"
#include "structs/moby.h"

extern int g_tether_fin_counter;
extern void DeleteMoby(char *object);
extern void offset_moby_class_point_pairs(char *object, int mode, int delta);
extern float math_random_float_range(float low, float high);
extern float math_wrap_angle_to_pi(float angle);
extern float FastAddRotations(float value, float amount);
extern void func_002A10E8(char *object);

/* Fin piece update: follows its owner, steps its spin along the point pairs and adds a random scale flicker. (PAL: 0x15 fin limit) */
void tether_fin_piece_update_pal(Moby *object)
{
    char *state = object->pvars;
    Moby *other = *(char **)(state + 8);
    unsigned char tag = other->state;

    if (tag == 0 || (tag & 0xF0) == 0xF0) {
        DeleteMoby(object);
        return;
    }
    if (other != 0) {
        if ((object->flags & 1) != (other->flags & 1)) {
            unsigned short bits = object->flags & 0xFFFE;

            object->flags = bits;
            bits |= *(unsigned short *)(*(char **)(state + 8) + 0x34) & 1;
            object->flags = bits;
        }
    }
    if (g_tether_fin_counter < 0x15)
        object->flags |= 0x41;
    {
        int current = *(int *)(state + 4);
        int next = current - 0xC0;
        int delta = -0xC0;

        *(int *)(state + 4) = next;
        if (next >= 0x1001) {
            delta = -0x10C0;
            *(int *)(state + 4) = current - 0x10C0;
        } else if (next < 0) {
            delta = 0xF40;
            *(int *)(state + 4) = current + 0xF40;
        }
        offset_moby_class_point_pairs(object->pclass, 0, delta);
    }
    object->scale = *(float *)(object->pclass + 0x24)
                                * *(float *)(state + 0xC) * math_random_float_range(0.5f, 1.0f);
    object->rot[1] = FastAddRotations(object->rot[1],
                                             math_wrap_angle_to_pi(*(float *)(state + 0xC)));
    func_002A10E8(object);
}


