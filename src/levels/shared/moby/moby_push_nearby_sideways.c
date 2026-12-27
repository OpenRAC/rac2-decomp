#include "common.h"
#include "moby_classes.h"
#include "pvars/snd_emitter.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/moby.h"

extern float g_sideways_push_hit_param __attribute__((sda));
extern float g_sideways_push_length __attribute__((sda));
extern u8 *g_nearby_mobys_alt[];

extern int coll_process_hit(void *, float, int, void *, void *);

/* Pushes every nearby object (and the player) sideways around this object, like a whirl. Some objects are skipped. */
void moby_push_nearby_sideways(Moby *self)
{
    f32 seen[4] __attribute__((aligned(16)));
    f32 diff[4] __attribute__((aligned(16)));
    f32 push[4] __attribute__((aligned(16)));
    SndEmitterVars *state = self->pvars;
    Moby *obj;
    u8 *pos;
    int n;
    int i;

    n = coll_process_hit(self->position, g_sideways_push_hit_param, 0, self, 0);
    if (n == 0)
        return;
    for (i = 0; i < n; i++) {
        obj = g_nearby_mobys_alt[i];
        if (obj == g_hero.moby) {
            qcopy(seen, g_hero.motion.pos);
            if (g_hero.grounded_frames == 0)
                continue;
            pos = obj->position;
        } else {
            qcopy(seen, obj->position);
            pos = obj->position;
            if (obj->flags & MOBY_HAS_BLOCKS) {
                SndEmitterVars *other = (SndEmitterVars *)(((SndEmitterVars *)obj->pvars)->unk_18);

                if (other != 0 && other->voice_index == 0)
                    continue;
                if (self->in_view == 0)
                    continue;
                if (obj->in_view == 0)
                    continue;
                if (obj->oclass == MOBY_CLASS_B2_BRAWLER_LEGS)
                    continue;
                if (obj->oclass == MOBY_CLASS_B2_BRAWLER_HEAD)
                    continue;
            }
        }
        FastVecSub(diff, pos, self->position);
        push[0] = -diff[1];
        push[1] = diff[0];
        push[2] = 0.0f;
        vec_scale_to_length(push, push, g_sideways_push_length);
        push[2] = 1.0f;
        push[3] = HIT_PUSH_MARK;
        moby_queue_hit(obj, self, 0x10001, pos, push, (float)state->damage);
    }
}
