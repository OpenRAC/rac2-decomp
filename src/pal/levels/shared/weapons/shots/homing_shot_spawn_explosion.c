#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "enums/item_id.h"

typedef struct {
    unsigned char pad0[4];
    unsigned char flag;
    unsigned char pad1[0x74 - 5];
    float scale;
    unsigned char pad2[0xE0 - 0x78];
} Entry262570b;
extern void FastVecScale(void *, void *, float);
extern int coll_process_hit(float, int, int, int, int);
extern int StartAttachedEffect_pal(int, int, int);
extern void moby_queue_knockback_for_nodes(void *, void *, int *, int, int, int, int, int, float, float, float);
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern int g_area_hit_targets[];
typedef struct {
    float head[4];
    float vec[4];
    int arg;
} Trail;

/* Damages everything around a homing shot's explosion, starts an effect on each and knocks them back. */
void homing_shot_spawn_explosion_pal(Moby *moby, void *direction, int node_arg)
{
    Trail knockback;
    Entry262570b *entry;
    float scale;
    int count;
    int i;

    knockback.arg = node_arg;
    FastVecScale(knockback.head, direction, -3.0f);
    entry = (Entry262570b *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]];
    scale = entry->scale;
    count = coll_process_hit(entry->flag != 0 ? 3.0f : 4.0f, (int)moby->position, 0x10, (int)moby, 0);
    for (i = 0; i < count; i++) {
        if ((&g_weapon_l00_table[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]])->level != 0)
            StartAttachedEffect_pal(g_area_hit_targets[i], 0x45, (int)moby->parent);
        else
            StartAttachedEffect_pal(g_area_hit_targets[i], 0x1B, (int)moby->parent);
    }
    *(VecQuad *)knockback.vec = *(VecQuad *)moby->position;
    moby_queue_knockback_for_nodes(moby, knockback.vec, g_area_hit_targets, count, knockback.arg, 0x810000, 3, 1, scale, 1.0f, 1.0f);
}
