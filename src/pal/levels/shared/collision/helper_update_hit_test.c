#include "common.h"
#include "structs/vector.h"
#include "structs/pair_game_node.h"


extern Vec2f g_helper_hit_position;
extern void part_draw_spinning_billboard_pair_pal(void *, void *, float, void *);

/* Updates the helper object by testing its position, with an extra offset when one is set. (PAL) */
void helper_update_hit_test_pal(PairGameNode *object)
{
    PairGameNode *vars = object->f68;

    if (vars->f24 == 0)
        return;
    if (vars->f2C == 0) {
        part_draw_spinning_billboard_pair_pal(vars, (char *)vars + 0x10, 1.0f, 0);
    } else {
        Vec2f v = g_helper_hit_position;

        part_draw_spinning_billboard_pair_pal(vars, (char *)vars + 0x10, 1.0f, &v);
    }
}
