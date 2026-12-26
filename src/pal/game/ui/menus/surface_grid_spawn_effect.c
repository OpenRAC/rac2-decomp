#include "names.h"
/* func_PAL_00305348, the PAL copy of func_00304128: the same C, where scale *(int *)((char *)state + 0x80); scale *(int *)((char *)state + 0x84). */
#include "common.h"
#include "structs/moby.h"

/* The 128-bit integer mode is what reaches retail's lq/sq copies. */
typedef union { int q __attribute__((mode(TI))); float f[4]; } TI128;

extern int fast_dec_word_timer(void *);
extern void surface_grid_random_point(void *, void *);
extern float coll_get_distance_if_in_field(void *, float);
extern char *part_spawn_size_changing(void *, void *, int, int, float, int, int, float, float, int, int);

/* The address the buffer is copied from; its value differs from program to program. */
extern char ref_00304128_00[];

/* Emit an effect at a sampled surface point while its timer is active. */
void surface_grid_spawn_effect_pal(Moby *obj)
{
    void *state = obj->pvars;
    TI128 position;
    TI128 parameters;
    float distance;

    if (!(*(int *)((char *)state + 0x4C) & 8)) {
        if (fast_dec_word_timer((char *)state + 0x8C) != 0) {
            surface_grid_random_point(obj, &position);
            qcopy(&parameters, ref_00304128_00);
            parameters.f[2] = *(float *)((char *)state + 8);
            distance = coll_get_distance_if_in_field(&position, 4.0f);
            if (1.0f < distance)
                part_spawn_size_changing(&position, &parameters, (((int)(*(int *)((char *)state + 0x80)) * 5 + 2) / 6), 0x00808080,
                        *(float *)((char *)state + 0x78) * 210000.0f,
                        *(int *)((char *)state + 0x74), *(int *)((char *)state + 0x7C), 0.0f,
                        *(float *)((char *)state + 0x88), 0, 3);
            *(int *)((char *)state + 0x8C) = (((int)(*(int *)((char *)state + 0x84)) * 5 + 2) / 6);
        }
    }
}
