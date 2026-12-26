#include "common.h"
#include "pvars/timed_ground_actor.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* -ffast-math gives retail's min.s for the radius; D_001B0954 is reached through $gp. */

typedef struct {
    Vec4 vector;
    char pad10[8];
    unsigned char type;
    unsigned char subtype;
    unsigned short id;
    int pad1C;
    int flag;
    char pad24[12];
} Damage;



extern float g_shockwave_ring_duration __attribute__((sda));
extern char *g_nearby_mobys[];
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];

extern int coll_process_hit(float, void *, int, void *, int);
extern char *moby_get_private_value_0(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void QueueMobyImpact(void *, void *);
extern int StartAttachedEffect(void *, int, int);

/* Hurts every enemy and breakable thing near the object, pushing it away from the blast. It skips the player's own vehicle. */
void QueueRadialMobyImpacts(Moby *object)
{
    Vec4 delta;
    Damage damage;
    int count;
    int i;
    Moby *target;
    float radius = ((TimedGroundActorVars *)object->pvars)->radius_64;

    count = coll_process_hit(radius < g_shockwave_ring_duration ? radius : g_shockwave_ring_duration, object->position, 0, object, 0);
    for (i = 0; i < count; i++) {
        target = g_nearby_mobys[i];
        if ((moby_get_private_value_0(target) || (target->flags & MOBY_TAKES_HITS))
            && target != g_hero.moby) {
            FastVecSub(&delta, target->position, object->position);
            vec_scale_to_length(&delta, &delta, 1.0f);
            vec_scale_to_length(&damage, &damage, 1.0f);
            make_hit_descriptor(&damage, object, 0x810000, &delta, (&g_weapon_table[g_item_slot_to_record[ITEM_SPIDERBOT_GLOVE]])->damage);
            damage.flag = 1;
            damage.vector.q = (VecQuad)delta.q;
            damage.vector.f[3] = HIT_PUSH_MARK;
            damage.type = 5;
            damage.subtype = 3;
            damage.id = (u16)target->oclass;
            QueueMobyImpact(target, &damage);
            StartAttachedEffect(target, 0x4E, (int)object->parent);
        }
    }
}
