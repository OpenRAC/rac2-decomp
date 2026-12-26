#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


/* The state the actor's effect keeps: a 128-bit word, the actor, two words and
   a float. */
typedef struct {
    VecQuad q;
    void *p;
    u32 flags;
    u32 pad;
    f32 f;
    u32 z;
} State;

/* Four floats: the level's table of them at 0x29A8D0. */

/* The frame of func_L03_003C8698: the state, the two corners it computes, the
   effect track and the copy of the actor's aim. */
typedef struct {
    State st;
    VecQuad q30;
    VecQuad q40;
    VecQuad v[3];
    VecQuad q80;
} Body;

extern void part_init_effect_record(void *moby, void *a1, u32 a2, f32 a3);
extern int coll_sweep_from_object(void *moby, void *a1, s32 a2, f32 a3, f32 a4, f32 a5,
                          s32 a6, s32 a7, s32 a8);
extern void copy_matrix_rotation(void *moby, void *a1);
extern void transform_vector(void *moby, void *a1, void *a2);
extern s32 CollLine(void *moby, void *a1, void *a2, void *a3, void *a4);
extern Vec4f g_effect_track_vectors[];

/* Seeds the actor's effect: the state, the aim, the effect track and then the
   four corners of the level's table. */
void moby_init_effect_track(Moby *moby)
{
    Body b;
    f32 one = 1.0f;
    VecQuad *aim = (VecQuad *)(moby->position);
    Vec4f *p;
    int i;

    part_init_effect_record(&b.st, moby, 0x10000, 2.0f);
    coll_sweep_from_object(moby, aim, 0x10000, 1.25f, 100.0f, one, 0, 1, 0);
    copy_matrix_rotation(b.v, moby->rot_rows);
    qcopy(&b.q80, aim);
    *(f32 *)((u8 *)&b.q80 + 12) = one;
    transform_vector(&b.q30, g_effect_track_vectors, b.v);
    p = &g_effect_track_vectors[1];
    for (i = 3; i >= 0; i--) {
        transform_vector(&b.q40, p, b.v);
        CollLine(&b.q30, &b.q40, 0, moby, &b.st);
        qcopy(&b.q30, &b.q40);
        p++;
    }
}
