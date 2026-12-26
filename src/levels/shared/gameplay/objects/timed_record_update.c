#include "common.h"
#include "pvars/timed_record.h"
#include "structs/moby.h"
#include "structs/vector.h"



extern void part_update_scrolling_effect(char *object);

extern void FastVecAdd(char *out, char *first, char *second);

extern void projectile_check_hit_explode(char *a0, char *a1);

extern int fast_dec_word_timer(char *a0);

extern void DeleteMoby(char *a0);

extern void gfx_add_draw_callback_third(void (*callback)(char *), char *object);

/* Three-state gate on the record's byte 0x20. State 0 stamps itself state 1 and falls into the
 * state-1 body (a 16-byte copy of the record's vector, the pair update and the shared sub-object
 * test that promotes the record to state 2); state 2 destroys the record and returns; every other
 * state, and the end of the state-1 body, re-arms the record through the level callback. */
/* Per-frame update for moby class 3933 (also used for 4494): moves the object, hands it to the level callback and removes it once its sub-object finishes. */
void timed_record_update(Moby *a0)
{
    TimedRecordVars *handle = a0->pvars;
    char local[16];

    switch (a0->state) {
    case 0:
        a0->state = 1;
    case 1: {
        char *p = (char *)a0->position;

        qcopy(local, p);
        FastVecAdd(p, handle, p);
        projectile_check_hit_explode(a0, local);
        if (fast_dec_word_timer(&handle->unk_10) != 0)
            a0->state = 2;
        break;
    }
    case 2:
        DeleteMoby(a0);
        return;
    default:
        break;
    }
    gfx_add_draw_callback_third(part_update_scrolling_effect, a0);
}
