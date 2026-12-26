#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/endako_boss.h"

typedef int TI128 __attribute__((mode(TI)));

extern void moby_init_child_from_parent(void *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void value_set_and_smooth(void *, void *, int, int, float);
extern void anim_start_blended(void *, int, int, int);

/* Keeps a helper object attached to the boss and points it at the hero. */
void endako_boss_update_attachment(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    Moby *obj = state->unk_2C4;

    if (obj == 0) {
        char *made = CreateMoby(0xC49 /* moby class 3145 */);
        state->unk_2C4 = made;
        if (made != 0) {
            moby_init_child_from_parent(made, 0);
        }
        return;
    }
    *(TI128 *)obj->position = *(TI128 *)entity->position;
    *(TI128 *)obj->rot = *(TI128 *)entity->rot;
    if (entity->flags & MOBY_HIDDEN) {
        obj->flags |= MOBY_HIDDEN;
        (((char *)state->unk_2C4))[0x31] = 0;
    } else {
        char *cur;
        obj->flags &= ~MOBY_HIDDEN;
        (((char *)state->unk_2C4))[0x31] = 1;
        cur = state->unk_2C4;
        state->unk_278 = fast_subtract_rotations(
            fast_arc_tan(g_hero.motion.pos[0] - *(float *)(cur + 0x10),
                          g_hero.motion.pos[1] - *(float *)(cur + 0x14)),
            entity->rot[2]);
        moby_update_eased_node(state->unk_2C4, (char *)state + 0x210, 0, 0.03f, 0.3f);
        value_set_and_smooth(state->unk_2C4, (char *)state + 0x210, 0, 1, 2.5f);
    }
    {
        u8 *last = state->unk_2C4;
        if ((last[0x60] & 2) && last[0x43] == 1) {
            anim_start_blended(last, 0, 0, 10);
        }
    }
}
