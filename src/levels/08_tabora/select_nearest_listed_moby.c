#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/collision.h"

/* SelectNearestListedMoby sits in its own unit: it needs common.h's quadword helpers, which the
   parent file moby_set_ease_target_height.c does not include. */


/* A moby index list (count in element 0) and the moby array base: retail reads both
   through the absolute macro form, and the count through $gp in one delay slot. */
extern short g_decoy_moby_index_list_l08[] __attribute__((sda));
extern Moby *g_moby_pool_start_l08[] __attribute__((sda));


typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ u8 *selected;
    /* 0x44 */ s32 unk_44;
} SelectNearestListedMobyOutData;

/* Picks the listed moby of class 0xCB, 0x76C or 0xEB0 in state 3 nearest to input+0x10
   and closer than `minimum`; one at or beyond `limit` must also pass coll_test_point_against_shapes.
   The starting candidate is the pointer at g_hero.moby, dropped (result 2) when the
   state word is 0x18, the mode word is 0x6F, or the point at g_hero.motion.pos fails
   coll_test_point_against_shapes and lies beyond `limit`. Writes the choice, its position, its +0xF0
   vector and two more vectors to `out` (or clears them) and returns 0 (none), 1 (a
   listed moby) or 2 (the starting candidate dropped). */
/* Finds the closest decoy or sheep target near a point so the hero can lock on to it, and fills in the target data. Returns 0 for no target, 1 for a new target, 2 for dropping the current one. */
int SelectNearestListedMoby(Moby *center, SelectNearestListedMobyOutData *out_data, int plane_list_index, int corner_box_index, int face_box_index, int edge_box_index, float minimum, float limit)
{
    Moby *selected = g_hero.moby;
    int result = 0;
    int i;

    if (g_hero.state.control_mode == HERO_MODE_CUTSCENE || g_hero.state.current == HERO_STATE_STAND_STILL) {
        selected = 0;
        result = 2;
    } else if (!coll_test_point_against_shapes(g_hero.motion.pos, plane_list_index, corner_box_index, face_box_index, edge_box_index)) {
        if (limit < vec_distance_xy(center->position, g_hero.motion.pos)) {
            selected = 0;
            result = 2;
        }
    }
    for (i = 1; i <= g_decoy_moby_index_list_l08[0]; i++) {
        Moby *object = &g_moby_pool_start_l08[0][g_decoy_moby_index_list_l08[i]];
        if (object && (object->oclass == MOBY_CLASS_DECOY || object->oclass == MOBY_CLASS_GOLD_DECOY ||
                       object->oclass == MOBY_CLASS_DARK_SHEEP) &&
            object->state != MOBY_FREE && object->state != MOBY_DELETED &&
            object->state == 3) {
            float distance = vec_distance_xy(center->position, object->position);
            int valid = 1;
            if (minimum <= distance)
                valid = 0;
            else if (!(distance < limit)) {
                if (!coll_test_point_against_shapes(object->position, plane_list_index, corner_box_index, face_box_index, edge_box_index))
                    valid = 0;
            }
            if (valid) {
                selected = object;
                result = 1;
                minimum = distance;
            }
        }
    }
    if (selected) {
        out_data->selected = selected;
        qcopy(out_data, selected->position);
        qcopy((u8 *)out_data + 0x10, selected->rot);
        if (selected == g_hero.moby) {
            qcopy((u8 *)out_data + 0x20, g_hero.motion.near_ground_point);
            qcopy((u8 *)out_data + 0x30, g_hero.motion.body_center);
        } else {
            qcopy((u8 *)out_data + 0x30, out_data);
            out_data->unk_38 += 0.6f;
            qcopy((u8 *)out_data + 0x20, (u8 *)out_data + 0x30);
        }
    } else {
        *(int *)&out_data->selected = 0;
        qzero(out_data);
        qzero((u8 *)out_data + 0x10);
        qzero((u8 *)out_data + 0x30);
        qzero((u8 *)out_data + 0x20);
    }
    out_data->unk_44 = result;
    return result;
}
