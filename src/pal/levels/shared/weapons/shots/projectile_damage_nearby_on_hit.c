#include "common.h"
#include "pvars/hoverbomb_projectile.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern void vec_scale_to_length(void *, void *, float);
extern int StartAttachedEffect_pal(int, int, int);
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern unsigned int g_area_hit_targets[];

/* Damages everything near a projectile hit and starts the weapon's attached effect on each target. */
void projectile_damage_nearby_on_hit_pal(Moby *moby, HoverbombProjectileVars *direction, char *position)
{
    HitInfo damage;
    int count;
    int i;
    unsigned int *targets;

    damage.flags = 0x810000;
    damage.damage = direction->damage;
    damage.has_push = 1;
    *(unsigned int *)&damage.source = (unsigned int)moby;
    *(VecQuad *)damage.push.f = *(VecQuad *)direction->velocity;
    vec_scale_to_length(&damage, &damage, 1.0f);
    damage.push.f[3] = HIT_PUSH_MARK;
    damage.kind = 3;
    damage.strength = 2;
    damage.source_class = (u16)moby->oclass;
    count = coll_process_hit(6.0f, (int)position, 1, (int)g_hero.moby, (int)&damage);
    if (g_weapon_l00_table[g_item_slot_to_record[ITEM_HOVERBOMB_GUN]].level != 0) {
        targets = g_area_hit_targets;
        for (i = 0; i < count; i++)
            StartAttachedEffect_pal(g_area_hit_targets[i], 0x46, (int)moby->parent);
    } else {
        targets = g_area_hit_targets;
        for (i = 0; i < count; i++)
            StartAttachedEffect_pal(g_area_hit_targets[i], 0x19, (int)moby->parent);
    }
}
