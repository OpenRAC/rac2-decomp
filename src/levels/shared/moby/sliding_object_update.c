#include "common.h"
#include "pvars/sliding_object.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern void moby_set_state(char *, int, int);
extern void anim_start_blended(char *, int, int, int);
extern void *moby_get_hit(char *, int, int);

/* Moves a sliding object between its rest position and its moved position when triggered, and puts it back when its animation ends. */
void sliding_object_update(Moby *moby) {
    SlidingObjectVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        *(VecQuad *)vars->unk_100 = *(VecQuad *)moby->position;
        moby_set_state(moby, 1, -1);
        if (moby->next_seq != 1) {
            anim_start_blended(moby, 1, 0, 1);
        }
        moby->anim_speed = 0.0f;
        break;
    case 1:
        if (moby_get_hit(moby, 0x10000, 0) != 0) {
            moby_set_state(moby, 2, -1);
            if (moby->next_seq != 1) {
                anim_start_blended(moby, 1, 0, 1);
            }
            moby->anim_speed = 1.0f;
        }
        break;
    case 2:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            *(VecQuad *)moby->position = *(VecQuad *)vars->unk_100;
            moby_set_state(moby, 1, -1);
            if (moby->next_seq != 0) {
                anim_start_blended(moby, 0, 0, 1);
            }
            moby->anim_speed = 0.0f;
        }
        break;
    }
    moby->hit_slot = MOBY_NO_HIT;
}
