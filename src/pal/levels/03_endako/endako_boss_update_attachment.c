#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/endako_boss.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"

extern void value_set_and_smooth_pal(void *, void *, int, int, float);
extern void anim_start_blended_pal(void *, int, int, int);

/* Keeps the boss attachment object spawned and following the boss, hides it when the boss is
   hidden, and turns it toward the hero. */
void endako_boss_update_attachment_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    Moby *obj = state->eased_child;

    if (obj == 0) {
        Moby *made = CreateMoby(0xC49);
        state->eased_child = made;
        if (made != 0) {
            moby_init_child_from_parent(made, 0);
        }
        return;
    }
    vec_copy(obj->position, entity->position);
    vec_copy(obj->rot, entity->rot);
    if (entity->flags & MOBY_HIDDEN) {
        obj->flags |= MOBY_HIDDEN;
        (((char *)state->eased_child))[0x31] = 0;
    } else {
        Moby *cur;
        obj->flags &= ~MOBY_HIDDEN;
        (((char *)state->eased_child))[0x31] = 1;
        cur = state->eased_child;
        state->child_turn.goal[2] = fast_subtract_rotations(
            fast_arc_tan(g_hero.motion.pos[0] - cur->position[0],
                          g_hero.motion.pos[1] - cur->position[1]),
            entity->rot[2]);
        joint_turn_update(state->eased_child, &state->child_turn, 0, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
        value_set_and_smooth_pal(state->eased_child, &state->child_turn, 0, 1, 2.5f);
    }
    {
        Moby *last = state->eased_child;
        if ((last->anim_flags & MOBY_ANIM_ENDED) && last->next_seq == 1) {
            anim_start_blended_pal(last, 0, 0, 8);
        }
    }
}
