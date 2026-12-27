#include "common.h"
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/moby.h"


extern int coll_process_hit(float, f32 *, int, Moby *, int);
extern int g_nearby_mobys_l00[];

/* Draws a short beam effect from the object, sized by the current weapon. */
void shot_draw_impact_beam(Moby *obj, void *source, struct Moby *flags)
{
    float headVec[4];
    float startPos[4];
    float scale;
    int pointCount;

    FastVecScale(headVec, source, -3.0f);
    scale = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_RYNO_II]])->damage_more[0];
    pointCount = coll_process_hit((&g_weapon_table_l00[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]])->level != 0 ? 3.0f : 4.0f, obj->position, 0x10, obj, 0);
    vec_copy(startPos, obj->position);
    moby_queue_knockback_for_nodes(obj, startPos, g_nearby_mobys_l00, pointCount, flags, 0x810000, 3, 1, scale, 1.0f, 1.0f);
}
