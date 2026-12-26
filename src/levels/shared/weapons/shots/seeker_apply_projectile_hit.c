#include "common.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

typedef float HitVector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[4];
    unsigned char mode;
    char pad5[0x6B];
    float damage, area;
    char tail[0x68];
} WeaponDamageClass;

extern u8 g_item_slot_to_record[];
extern WeaponDamageClass ref_L00_003AB388_0[];
extern char *g_collision_result_moby;
extern char *ref_L00_003AB388_2[];
extern void *g_active_tether_object MACRO_ADDR;
extern void QueueMobyImpact(void *,void *);
extern int weapon_start_health_drain(void *,int,void *);
extern int coll_process_hit(void *,int,void *,void *,float);
extern int PlayMobySound(int,int,void *);
extern char *SpawnExplosion(void *, float, float, int, int, int, int, int, int, int, int, int, int, void *);
extern void func_3251D0();
extern void func_2EE178(void *,void *,float);
extern void func_2EE3D0(void *,void *,float);

/* Applies direct and area hits, then emits the weapon impact effects. */
void seeker_apply_projectile_hit(Moby *moby, void *direction, void *position)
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
    hit.damage = ((WeaponDamageClass *)(
        g_item_slot_to_record[ITEM_SEEKER_GUN] * 0xE0 + (unsigned int)ref_L00_003AB388_0))[0].damage;
    qcopy(hit.dir, direction);
    func_2EE3D0(hit.dir, hit.dir, 1.0f);
    target = g_collision_result_moby;
    hit.dir[3] = HIT_PUSH_MARK;
    hit.type = 3;
    hit.mode = 2;
    hit.id = (u16)moby->oclass;
    if (target) {
        QueueMobyImpact(target, &hit);
        if (((WeaponDamageClass *)(
        g_item_slot_to_record[ITEM_SEEKER_GUN] * 0xE0 + (unsigned int)ref_L00_003AB388_0))[0].mode)
            weapon_start_health_drain(target, 0x43, moby->parent);
        else
            weapon_start_health_drain(target, 0x18, moby->parent);
    }
    hit.damage = ((WeaponDamageClass *)(
        g_item_slot_to_record[ITEM_SEEKER_GUN] * 0xE0 + (unsigned int)ref_L00_003AB388_0))[0].area;
    count = coll_process_hit(position, 1, target, &hit, 2.0f);
    if (((WeaponDamageClass *)(
        g_item_slot_to_record[ITEM_SEEKER_GUN] * 0xE0 + (unsigned int)ref_L00_003AB388_0))[0].mode) {
        for (i = 0; i < count; i++)
            weapon_start_health_drain(ref_L00_003AB388_2[i], 0x43, moby->parent);
    } else {
        for (i = 0; i < count; i++)
            weapon_start_health_drain(ref_L00_003AB388_2[i], 0x18, moby->parent);
    }
    func_3251D0(moby->position, forward, 1);
    func_2EE178(forward, forward, -1.0f);
    PlayMobySound(2, 0, moby);
    SpawnExplosion(moby->position, 0.75f, 20.0f, 1, 0, 1, 0, 0x14, 0x2D,
                  1, 0, 1, 0, g_active_tether_object);
}
