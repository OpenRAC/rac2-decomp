/* func_PAL_003292E8, the PAL copy of func_00327B40: the same C, where rename func_0032D758 becomes func_PAL_0032F0B8; wrap ref_L00_00327B40_00 - 20 (((int)({e}) * 5 + 2) / 6). */
#include "common.h"
#include "pvars/spider_bot.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* The thresholds live in small data, so this unit is built with -G8 (and -ffast-math for the
   min.s); they differ from program to program, so they carry no level. */
extern int ref_L00_00327B40_00 __attribute__((sda));
extern float ref_L00_00327B40_01 __attribute__((sda));
extern int g_nearby_mobys[];
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern int coll_process_hit(void *, int, void *, int, float);
extern char *moby_get_private_value_0(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void QueueMobyImpact(void *, void *);
extern int StartAttachedEffect_pal(void *, int, int);


/* Pushes every object within range (the smaller of the state's radius and a global one) away
   from this object, unless it is the hero's current object or neither pushable nor flagged
   0x4000. */
void DamageNearbyMobys_pal(Moby *self)
{
    float direction[4];
    struct {
        float direction[4];
        char pad10[8];
        unsigned char kind, mode;
        short classid;
        int pad1C;
        int enabled;
        char tail[12];
    } hit;
    SpiderBotVars *state = self->pvars;
    int count, remaining;
    int *list;
    Moby *obj;
    float radius;

    if (state->spider_bot_state < (((int)(ref_L00_00327B40_00 - 20) * 5 + 2) / 6))
        return;
    radius = state->body_radius < ref_L00_00327B40_01 ? state->body_radius : ref_L00_00327B40_01;
    count = coll_process_hit(self->position, 0, self, 0, radius);
    if (count > 0) {
        list = g_nearby_mobys;
        remaining = count;
        do {
            obj = (char *)*list;
            if ((moby_get_private_value_0(obj) || (obj->flags & MOBY_TAKES_HITS))
                && obj != g_hero.moby) {
                FastVecSub(direction, obj->position, self->position);
                vec_scale_to_length(direction, direction, 1.0f);
                vec_scale_to_length(&hit, &hit, 1.0f);
                make_hit_descriptor(&hit, self, 0x830000, direction,
                              (&g_weapon_table[g_item_slot_to_record[ITEM_SPIDERBOT_GLOVE]])->damage);
                *(VecQuad *)hit.direction = *(VecQuad *)direction;
                hit.enabled = 1;
                hit.direction[3] = HIT_PUSH_MARK;
                hit.kind = 5;
                hit.mode = 3;
                hit.classid = obj->oclass;
                QueueMobyImpact(obj, &hit);
                StartAttachedEffect_pal(obj, 32, (int)self->parent);
            }
            list++;
        } while (--remaining);
    }
}
