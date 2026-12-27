#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "globals/health_drain_slots.h"

extern void QueueMobyImpact(struct Moby *moby, struct HitInfo *request);
extern TargetInfo *moby_get_target_info(struct Moby *moby);

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
extern HealthDrainSlots g_health_l00_drain_slots[30];
extern void make_hit_descriptor(void *, void *, int, float, void *);
extern void part_copy_color_to_linked_record(void *);
extern void ref_L00_003F87B0_00(void (*)(char *), char *);
extern void SpawnHealthDrainSparks_pal(char *);

/* Per frame, for each occupied slot: advances the pulse phase, drains the attached moby's health
   and, when it runs out, sends a kill impact pointing back along the moby's facing. A slot whose
   moby is dead, gone or finished is released; otherwise the moby is tinted with the colour
   between the slot's two colours at the current pulse, unless the slot is on hold. Then it
   schedules SpawnHealthDrainSparks_pal for the object. */
void UpdateHealthDrainSlots_pal(Moby *object)
{
    Vec4 direction;
    HitInfo impact;
    int i;

    qcopy(object->position, &g_hero);
    for (i = 0; i < 30; i++) {
        if (g_health_l00_drain_slots[i].object != 0) {
            HealthDrainSlots *record = &g_health_l00_drain_slots[i];
            int remove;
            TargetInfo *health;

            record->phase = FastAddRotations(record->phase, PAL_SPEED(PER_SEC(DEG(720))));
            remove = 0;
            if (*(signed char *)(record->object + 0x20) < 0)
                remove = 1;
            if (*(int *)(record->object + 0x98) == 0)
                remove = 1;
            health = moby_get_target_info(record->object);
            if ((float *)health != 0) {
                health->health -= record->damage;
                if (health->health <= 0.0f) {
                    FastVecScale(&direction, record->object + 0xC0, -1.0f);
                    vec_scale_to_length(&impact, &impact, 0.002f);
                    *(int *)&object->parent = record->owner;
                    make_hit_descriptor(&impact, object, 0x810000, 0.001f, &direction);
                    impact.push.q = (VecQuad)direction.q;
                    impact.push.f[3] = HIT_PUSH_MARK;
                    impact.has_push = 1;
                    impact.kind = 5;
                    impact.strength = 1;
                    impact.source_class = *(unsigned short *)(record->object + 0xAA);
                    QueueMobyImpact(record->object, &impact);
                    remove = 1;
                }
            } else {
                remove = 1;
            }
            if (fast_dec_word_timer(record) != 0)
                remove = 1;
            if (remove) {
                part_copy_color_to_linked_record(record);
                record->object = 0;
            } else if (record->hold == 0) {
                int color = FastTweenColor(record->first, record->second,
                                          (FastCos(record->phase) + 1.0f) * 0.5f);

                set_moby_color(record->object, color & 255, (color >> 8) & 255, (color >> 16) & 255);
            } else {
                record->hold--;
            }
        }
    }
    ref_L00_003F87B0_00(SpawnHealthDrainSparks_pal, object);
}
