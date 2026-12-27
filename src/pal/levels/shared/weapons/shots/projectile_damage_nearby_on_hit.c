#include "common.h"
#include "pvars/hoverbomb_projectile.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"

extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern int StartAttachedEffect_pal(int, int, int);
extern unsigned int g_nearby_mobys_l00[];

/* Damages everything near a projectile hit and starts the weapon's attached effect on each target. */
void projectile_damage_nearby_on_hit_pal(Moby *moby, HoverbombProjectileVars *vars, char *position)
{
    HitInfo s;
    int count;
    int i;
    unsigned int *p;

    s.flags = 0x810000;
    s.damage = vars->damage;
    s.has_push = 1;
    s.source = moby;
    vec_copy(s.push.f, vars->velocity);
    vec_scale_to_length(&s, &s, 1.0f);
    s.push.f[3] = HIT_PUSH_MARK;
    s.kind = 3;
    s.strength = 2;
    s.source_class = (u16)moby->oclass;
    count = coll_process_hit(6.0f, (int)position, 1, (int)g_hero.moby, (int)&s);
    if (g_weapon_table_l00[g_item_slot_to_record[ITEM_HOVERBOMB_GUN]].level != 0) {
        p = g_nearby_mobys_l00;
        for (i = 0; i < count; i++)
            StartAttachedEffect_pal(g_nearby_mobys_l00[i], 0x46, (int)moby->parent);
    } else {
        p = g_nearby_mobys_l00;
        for (i = 0; i < count; i++)
            StartAttachedEffect_pal(g_nearby_mobys_l00[i], 0x19, (int)moby->parent);
    }
}
