#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/endako_boss.h"
#include "structs/vector.h"

extern void moby_init_child_from_parent(void *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void value_set_and_smooth_pal(void *, void *, int, int, float);
extern void anim_start_blended_pal(void *, int, int, int);

/* Keeps the boss attachment object spawned and following the boss, hides it when the boss is
   hidden, and turns it toward the hero. */
void endako_boss_update_attachment_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    Moby *obj = state->eased_child;

    if (obj == 0) {
        char *made = CreateMoby(0xC49);
        state->eased_child = made;
        if (made != 0) {
            moby_init_child_from_parent(made, 0);
        }
        return;
    }
    *(VecQuad *)obj->position = *(VecQuad *)entity->position;
    *(VecQuad *)obj->rot = *(VecQuad *)entity->rot;
    if (entity->flags & MOBY_HIDDEN) {
        obj->flags |= MOBY_HIDDEN;
        (((char *)state->eased_child))[0x31] = 0;
    } else {
        char *cur;
        obj->flags &= ~MOBY_HIDDEN;
        (((char *)state->eased_child))[0x31] = 1;
        cur = state->eased_child;
        state->child_turn.goal[2] = fast_subtract_rotations(
            fast_arc_tan(g_hero.motion.pos[0] - *(float *)(cur + 0x10),
                          g_hero.motion.pos[1] - *(float *)(cur + 0x14)),
            entity->rot[2]);
        moby_update_eased_node(state->eased_child, &state->child_turn, 0, 0.0432f, 0.43200004f);
        value_set_and_smooth_pal(state->eased_child, &state->child_turn, 0, 1, 2.5f);
    }
    {
        u8 *last = state->eased_child;
        if ((last[0x60] & 2) && last[0x43] == 1) {
            anim_start_blended_pal(last, 0, 0, 8);
        }
    }
}
