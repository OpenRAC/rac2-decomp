#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/moby.h"

extern int coll_process_hit(float, int, int, int, int);
extern int StartAttachedEffect_pal(int, int, int);
extern int g_nearby_mobys_l00[];
typedef struct {
    float head[4];
    float vec[4];
    int arg;
} Trail;

/* Damages everything around a homing shot's explosion, starts an effect on each and knocks them back. */
void homing_shot_spawn_explosion_pal(Moby *moby, void *normal, int hitTarget)
{
    Trail blast;
    WeaponRow *entry;
    float scale;
    int count;
    int i;

    blast.arg = hitTarget;
    FastVecScale(blast.head, normal, -3.0f);
    entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]];
    scale = entry->damage_more[0];
    count = coll_process_hit(entry->level != 0 ? 3.0f : 4.0f, (int)moby->position, 0x10, (int)moby, 0);
    for (i = 0; i < count; i++) {
        if ((&g_weapon_table_l00[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]])->level != 0)
            StartAttachedEffect_pal(g_nearby_mobys_l00[i], 0x45, (int)moby->parent);
        else
            StartAttachedEffect_pal(g_nearby_mobys_l00[i], 0x1B, (int)moby->parent);
    }
    vec_copy(blast.vec, moby->position);
    moby_queue_knockback_for_nodes(moby, blast.vec, g_nearby_mobys_l00, count, blast.arg, 0x810000, 3, 1, scale, 1.0f, 1.0f);
}
