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

extern int StartAttachedEffect(int, int, int);


extern u8 g_item_slot_to_record[];

extern WeaponRow g_weapon_l00_table[];

extern unsigned int g_area_hit_targets[];


#ifndef RAC2_T_TRAIL_3A9798
#define RAC2_T_TRAIL_3A9798
#endif

#ifndef RAC2_T_ENTRY262570
#define RAC2_T_ENTRY262570
#endif

/* Hurts everything near a projectile when it blows up, and plays the hit sound for each thing hit. */
void projectile_damage_nearby_on_hit(Moby *moby, HoverbombProjectileVars *vars, char *position)
{
    HitInfo s;
    int count;
    int i;
    unsigned int *p;

    s.flags = 0x810000;
    s.damage = vars->damage;
    s.has_push = 1;
    *(unsigned int *)&s.source = (unsigned int)moby;
    *(VecQuad *)s.push.f = *(VecQuad *)vars->velocity;
    vec_scale_to_length(&s, &s, 1.0f);
    s.push.f[3] = HIT_PUSH_MARK;
    s.kind = 3;
    s.strength = 2;
    s.source_class = (u16)moby->oclass;
    count = coll_process_hit(6.0f, (int)position, 1, (int)g_hero.moby, (int)&s);
    if (g_weapon_l00_table[g_item_slot_to_record[ITEM_HOVERBOMB_GUN]].level != 0) {
        p = g_area_hit_targets;
        for (i = 0; i < count; i++)
            StartAttachedEffect(g_area_hit_targets[i], 0x46, (int)moby->parent);
    } else {
        p = g_area_hit_targets;
        for (i = 0; i < count; i++)
            StartAttachedEffect(g_area_hit_targets[i], 0x19, (int)moby->parent);
    }
}
