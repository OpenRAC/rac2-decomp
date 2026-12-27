#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/particles.h"


/* The state the actor's effect keeps: a 128-bit word, the actor, two words and
   a float. */
typedef struct {
    VecQuad q;
    void *p;
    u32 flags;
    u32 pad;
    f32 f;
    u32 z;
} MobyEffectTrackState;

/* Four floats: the level's table of them at 0x29A8D0. */

/* The frame of moby_init_effect_track: the state, the two corners it computes, the
   effect track and the copy of the actor's aim. */
typedef struct {
    MobyEffectTrackState st;
    VecQuad q30;
    VecQuad q40;
    VecQuad v[3];
    VecQuad q80;
} Body;

extern int coll_sweep_from_object(void *moby, void *a1, f32 a3, s32 a2, f32 a4, f32 a5, s32 a6, s32 a7, s32 a8);
extern Vec4f g_effect_track_vectors[];

/* Seeds the actor's effect: the state, the aim, the effect track and then the
   four corners of the level's table. */
void moby_init_effect_track(Moby *moby)
{
    Body b;
    VecQuad *aim = (VecQuad *)moby->position;
    Vec4f *p;
    int i;

    part_init_effect_record(&b.st, moby, 0x10000, 2.0f);
    coll_sweep_from_object(moby, aim, 1.25f, 0x10000, 100.0f, 1.0f, 0, 1, 0);
    copy_matrix_rotation(b.v, moby->rot_rows);
    qcopy(&b.q80, aim);
    *(f32 *)((u8 *)&b.q80 + 12) = 1.0f;
    transform_vector(&b.q30, g_effect_track_vectors, b.v);
    p = &g_effect_track_vectors[1];
    for (i = 3; i >= 0; i--) {
        transform_vector(&b.q40, p, b.v);
        CollLine(&b.q30, &b.q40, 0, moby, &b.st);
        qcopy(&b.q30, &b.q40);
        p++;
    }
}
