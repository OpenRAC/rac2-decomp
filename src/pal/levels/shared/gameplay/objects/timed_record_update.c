#include "include_asm.h"

#include "common.h"
#include "pvars/timed_record.h"
#include "structs/moby.h"
extern void part_update_scrolling_effect(char *object);
extern void FastVecAdd(char *out, char *first, char *second);
extern void projectile_check_hit_explode_pal(char *a0, char *a1);
extern int fast_dec_word_timer(char *a0);
extern void DeleteMoby(char *a0);
extern void gfx_add_draw_callback_third(void (*callback)(char *), char *object);

/* Three-state gate on the record's byte 0x20. State 0 stamps itself state 1 and falls into the
 * state-1 body (a 16-byte copy of the record's vector, the pair update and the shared sub-object
 * test that promotes the record to state 2); state 2 destroys the record and returns; every other
 * state, and the end of the state-1 body, re-arms the record through the level callback. */
void timed_record_update_pal(Moby *moby)
{
    TimedRecordVars *handle = moby->pvars;
    char local[16];

    switch (moby->state) {
    case 0:
        moby->state = 1;
    case 1: {
        char *p = moby->position;

        qcopy(local, p);
        FastVecAdd(p, handle, p);
        projectile_check_hit_explode_pal(moby, local);
        if (fast_dec_word_timer(&handle->hit_delay) != 0)
            moby->state = 2;
        break;
    }
    case 2:
        DeleteMoby(moby);
        return;
    default:
        break;
    }
    gfx_add_draw_callback_third(part_update_scrolling_effect, moby);
}
