#include "common.h"
#include "game/animation.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/vector.h"
#include "structs/particle.h"
#include "structs/collision.h"

extern int coll_process_hit(float, void *, int, int, int);
void part_kill(void *);
extern int coll_process_hit(float, void *, int, int, int);
extern int g_nearby_mobys[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 unk_14;
} PartUpdatePathFireMotion;

/* Updates one object: it copies its vector into a local, adds the two motion
   floats and hands the result with the motion's third float to a helper, then
   bails out through the second helper when the halfword at offset 10 is
   taken. Otherwise it packs a colour from the halfword and pushes the object
   through a vector helper with the table at g_nearby_mobys. The two words the
   first helper writes (n and f) are the retail's scratch out-parameters: it
   never reads them back. The words at offsets 0x20 and 0x34 are 32-bit in the
   object and the helpers take them as pointers, so they are cast on the way
   out. */
void part_update_path_fire_pal(Particle *particle)
{
    PartUpdatePathFireMotion *motion = particle->data;
    char *vec = particle->position;
    VecQuad local[2];
    int n;
    float f;
    int count;

    local[0] = *(VecQuad *)particle->position;
    motion->unk_04 = motion->unk_04 + motion->unk_08;
    anim_sample_key_track(motion->unk_04, motion->unk_0C,
                  (void *)*(int *)(particle->data), &n, &f, vec);

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }

    {
        int index = particle->timer;

        if ((float)index < 6.25f)
            particle->color = gfx_pack_color_floats(0.7f, 0.7f, 0.7f,
                                             IntToFloat(index) * 0.0128f);
    }

    count = coll_process_hit(0.15f, vec, 16, motion->unk_14, 0);
    local[1] = *(VecQuad *)particle->position;
    moby_queue_knockback_for_nodes((void *)motion->unk_14, (Vec4f *)&local[1],
                   g_nearby_mobys, count, 0, 0x810001, 2, 1, 2.0f, 1.0f, 1.0f);
}
