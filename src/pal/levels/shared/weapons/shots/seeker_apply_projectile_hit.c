#include "common.h"
#include "structs/weapon_row.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/collision.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
typedef float HitVector[4] __attribute__((aligned(16)));
extern u8 g_item_slot_to_record[];
extern WeaponRow ref_L00_003AB388_0[];
extern char *g_collision_result_moby;
extern char *ref_L00_003AB388_2[];
extern void *g_turret_target_moby_l00 MACRO_ADDR;
extern int weapon_start_health_drain_pal(void *,int,void *);
extern int coll_process_hit(void *,int,void *,void *,float);
extern char *SpawnExplosion_pal(void *, float, float, int, int, int, int, int, int, int, int, int, int, void *);

/* Applies direct and area hits, then emits the weapon impact effects. */
void seeker_apply_projectile_hit_pal(Moby *moby, void *direction, void *position)
{
    struct {
        HitVector dir;
        char *owner;
        int flags;
        unsigned char type, mode;
        unsigned short id;
        float damage;
        int active;
    } hit;
    HitVector forward;
    char *target;
    int count, i;

    hit.flags = 0x810000;
    hit.active = 1;
    hit.owner = moby;
    hit.damage = ((WeaponRow *)(
        g_item_slot_to_record[ITEM_SEEKER_GUN] * 0xE0 + (unsigned int)ref_L00_003AB388_0))[0].damage;
    qcopy(hit.dir, direction);
    vec_scale_to_length(hit.dir, hit.dir, 1.0f);
    target = g_collision_result_moby;
    hit.dir[3] = HIT_PUSH_MARK;
    hit.type = 3;
    hit.mode = 2;
    hit.id = (u16)moby->oclass;
    if (target) {
        QueueMobyImpact(target, &hit);
        if (((WeaponRow *)(
        g_item_slot_to_record[ITEM_SEEKER_GUN] * 0xE0 + (unsigned int)ref_L00_003AB388_0))[0].level)
            weapon_start_health_drain_pal(target, 0x43, moby->parent);
        else
            weapon_start_health_drain_pal(target, 0x18, moby->parent);
    }
    hit.damage = ((WeaponRow *)(
        g_item_slot_to_record[ITEM_SEEKER_GUN] * 0xE0 + (unsigned int)ref_L00_003AB388_0))[0].damage_more[0];
    count = coll_process_hit(position, 1, target, &hit, 2.0f);
    if (((WeaponRow *)(
        g_item_slot_to_record[ITEM_SEEKER_GUN] * 0xE0 + (unsigned int)ref_L00_003AB388_0))[0].level) {
        for (i = 0; i < count; i++)
            weapon_start_health_drain_pal(ref_L00_003AB388_2[i], 0x43, moby->parent);
    } else {
        for (i = 0; i < count; i++)
            weapon_start_health_drain_pal(ref_L00_003AB388_2[i], 0x18, moby->parent);
    }
    gravity_get_up_direction(moby->position, forward, 1);
    FastVecScale(forward, forward, -1.0f);
    PlayMobySound(2, 0, moby);
    SpawnExplosion_pal(moby->position, 0.75f, 20.0f, 1, 0, 1, 0, 0x14, 0x2D,
                  1, 0, 1, 0, g_turret_target_moby_l00);
}
