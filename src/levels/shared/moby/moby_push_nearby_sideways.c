#include "common.h"
#include "pvars/snd_emitter.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"

extern float g_sideways_push_hit_param __attribute__((sda));
extern float g_sideways_push_length __attribute__((sda));
extern u8 *g_moby_pointer_list_2[];

extern int coll_process_hit(float, void *, int, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void moby_queue_hit(void *, void *, int, void *, void *, float);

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
    Hero *game;

    n = coll_process_hit(g_sideways_push_hit_param, self->position, 0, self, 0);
    if (n == 0)
        return;
    for (i = 0; i < n; i++) {
        game = &g_hero;
        obj = g_moby_pointer_list_2[i];
        if (obj == game->moby) {
            qcopy(seen, game->motion.pos);
            if (game->grounded_frames == 0)
                continue;
            pos = obj->position;
        } else {
            qcopy(seen, obj->position);
            pos = obj->position;
            if (obj->flags & MOBY_HAS_BLOCKS) {
                u8 *other = *(u8 **)(obj->pvars + 0x18);

                if (other != 0 && *(s16 *)(other + 0xC0) == 0)
                    continue;
                if (self->in_view == 0)
                    continue;
                if (obj->in_view == 0)
                    continue;
                if (obj->oclass == 0xA44 /* moby class 2628 */)
                    continue;
                if (obj->oclass == 0xA4B /* moby class 2635 */)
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
        moby_queue_hit(obj, self, 0x10001, pos, push, (float)state->unk_14);
    }
}
