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
} WeaponTableRecord;

extern void FastVecScale(void *, void *, float);
extern int coll_process_hit(float, int, int, int, int);
extern int StartAttachedEffect(int, int, int);
extern void moby_queue_knockback_for_nodes(void *, void *, int *, int, int, int, int, int, float, float, float);
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern int g_area_hit_targets[];

typedef struct {
    float head[4];
    float vec[4];
    int arg;
} Trail;

/* Makes the blast of a homing shot: hurts everything close by and shows the explosion. */
void homing_shot_spawn_explosion(Moby *moby, void *normal, int hitTarget)
{
    Trail blast;
    WeaponTableRecord *entry;
    float scale;
    int count;
    int i;

    blast.arg = hitTarget;
    FastVecScale(blast.head, normal, -3.0f);
    entry = (WeaponTableRecord *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]];
    scale = entry->scale;
    count = coll_process_hit(entry->flag != 0 ? 3.0f : 4.0f, (int)moby->position, 0x10, (int)moby, 0);
    for (i = 0; i < count; i++) {
        if ((&g_weapon_l00_table[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]])->level != 0)
            StartAttachedEffect(g_area_hit_targets[i], 0x45, (int)moby->parent);
        else
            StartAttachedEffect(g_area_hit_targets[i], 0x1B, (int)moby->parent);
    }
    *(VecQuad *)blast.vec = *(VecQuad *)moby->position;
    moby_queue_knockback_for_nodes(moby, blast.vec, g_area_hit_targets, count, blast.arg, 0x810000, 3, 1, scale, 1.0f, 1.0f);
}
