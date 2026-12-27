#include "common.h"
#include "game/animation.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/vector.h"
extern int coll_process_hit(float, void *, int, int, int);
void part_kill(void *);
int FastDecTimer(short *);
extern int coll_process_hit(float, void *, int, int, int);
extern int g_nearby_mobys[];

/* Updates one object: it copies its vector into a local, adds the two motion
   floats and hands the result with the motion's third float to a helper, then
   bails out through the second helper when the halfword at offset 10 is
   taken. Otherwise it packs a colour from the halfword and pushes the object
   through a vector helper with the table at g_nearby_mobys. The two words the
   first helper writes (n and f) are the retail's scratch out-parameters: it
   never reads them back. The words at offsets 0x20 and 0x34 are 32-bit in the
   object and the helpers take them as pointers, so they are cast on the way
   out. */
void part_update_path_fire_pal(char *particle)
{
    char *motion = particle + 0x20;
    char *vec = particle + 0x10;
    VecQuad local[2];
    int n;
    float f;
    int count;

    local[0] = *(VecQuad *)(particle + 0x10);
    *(float *)(motion + 4) = *(float *)(motion + 4) + *(float *)(motion + 8);
    anim_sample_key_track(*(float *)(motion + 4), *(float *)(motion + 0xC),
                  (void *)*(int *)(particle + 0x20), &n, &f, vec);

    if (FastDecTimer((short *)(particle + 0xA)) != 0) {
        part_kill(particle);
        return;
    }

    {
        int index = *(short *)(particle + 0xA);

        if ((float)index < 6.25f)
            *(int *)(particle + 4) = gfx_pack_color_floats(0.7f, 0.7f, 0.7f,
                                             IntToFloat(index) * 0.0128f);
    }

    count = coll_process_hit(0.15f, vec, 16, *(int *)(motion + 0x14), 0);
    local[1] = *(VecQuad *)(particle + 0x10);
    moby_queue_knockback_for_nodes((void *)*(int *)(motion + 0x14), (Vec4f *)&local[1],
                   g_nearby_mobys, count, 0, 0x810001, 2, 1, 2.0f, 1.0f, 1.0f);
}
