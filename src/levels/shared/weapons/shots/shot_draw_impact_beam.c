#include "common.h"
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "enums/item_id.h"


extern void FastVecScale(void *, void *, float);
extern int coll_process_hit(float, int, int, int, int);
extern void moby_queue_knockback_for_nodes(void *, void *, int *, int, int, int, int, int, float, float, float);
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern int g_area_hit_targets[];

/* Draws a short beam effect from the object, sized by the current weapon. */
void shot_draw_impact_beam(Moby *obj, void *source, int flags)
{
    float headVec[4];
    float startPos[4];
    float scale;
    int pointCount;

    FastVecScale(headVec, source, -3.0f);
    scale = (&g_weapon_l00_table[g_item_slot_to_record[ITEM_RYNO_II]])->damage_more[0];
    pointCount = coll_process_hit((&g_weapon_l00_table[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]])->level != 0 ? 3.0f : 4.0f, (int)obj->position, 0x10, (int)obj, 0);
    *(VecQuad *)startPos = *(VecQuad *)obj->position;
    moby_queue_knockback_for_nodes(obj, startPos, g_area_hit_targets, pointCount, flags, 0x810000, 3, 1, scale, 1.0f, 1.0f);
}
