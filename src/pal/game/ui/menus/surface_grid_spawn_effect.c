#include "names.h"
/* func_PAL_00305348, the PAL copy of func_00304128: the same C, where scale *(int *)((char *)state + 0x80); scale *(int *)((char *)state + 0x84). */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SurfaceGrid3Vars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x40];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 pad_50[0x24];
    /* 0x74 */ s32 start_alpha;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ s32 end_alpha;
    /* 0x80 */ s32 life;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ f32 end_size;
    /* 0x8C */ s32 timer;
} SurfaceGrid3Vars;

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
    SurfaceGrid3Vars *state = obj->pvars;
    TI128 position;
    TI128 parameters;
    float distance;

    if (!(state->unk_4C & 8)) {
        if (fast_dec_word_timer((u8 *)state + 0x8C) != 0) {
            surface_grid_random_point(obj, &position);
            qcopy(&parameters, ref_00304128_00);
            parameters.f[2] = state->unk_08;
            distance = coll_get_distance_if_in_field(&position, 4.0f);
            if (1.0f < distance)
                part_spawn_size_changing(&position, &parameters, (((int)(state->life) * 5 + 2) / 6), 0x00808080,
                        state->unk_78 * 210000.0f,
                        state->start_alpha, state->end_alpha, 0.0f,
                        state->end_size, 0, 3);
            state->timer = (((int)(state->unk_84) * 5 + 2) / 6);
        }
    }
}
