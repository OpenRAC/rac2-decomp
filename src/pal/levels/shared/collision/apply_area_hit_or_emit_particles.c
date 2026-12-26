#include "include_asm.h"

#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[] __attribute__((nosda));
extern int g_active_tether_object;
extern char *g_area_hit_targets[] __attribute__((nosda));
extern void *SpawnExplosion_pal(void *, float, float, int, int, int, int, int, int, int, int, int, int, int);
extern void vec_scale_to_length(void *, void *, float);
extern int coll_process_hit(void *, int, void *, void *, float);
extern int weapon_start_health_drain_pal(char *, int, int);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
extern float math_random_signed_float_range(float, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Apply the configured area hit, or emit eight pairs of particles around the impact.
 * The hit request and particle vectors share one scratch area. Integer and FP
 * arguments retain the measured order within their independent EE register banks. */
void ApplyAreaHitOrEmitParticles_pal(Moby *object, Vec4 *source)
{
    char *state = object->pvars;
    struct {
        Vec4 position;
        union { HitInfo request; struct { Vec4 zero, jitter; } particles; } u;
    } scratch;
    int count, i;
    int particle;

    qcopy(&scratch.position, source);
    if (g_weapon_l00_table[g_item_slot_to_record[ITEM_PULSE_RIFLE]].level) {
        SpawnExplosion_pal(object->position, 1.0f, 20.0f, 1, 0x28, 0x14, 0x1E, 0x28, 0x32, 1,
                      1, 1, 0, g_active_tether_object);
        scratch.u.request.flags = 0x810000;
        scratch.u.request.has_push = 1;
        scratch.u.request.source = object;
        scratch.u.request.damage = g_weapon_l00_table[g_item_slot_to_record[ITEM_PULSE_RIFLE]].damage_more[0];
        qcopy(&scratch.u.request.push, state);
        vec_scale_to_length(&scratch.u.request.push, &scratch.u.request.push, 1.0f);
        scratch.u.request.push.f[3] = HIT_PUSH_MARK;
        scratch.u.request.kind = 3;
        scratch.u.request.strength = 2;
        scratch.u.request.source_class = (u16)object->oclass;
        count = coll_process_hit(&scratch.position, 1, g_hero.moby, &scratch.u.request, 2.0f);
        for (i = 0; i < count; i++)
            weapon_start_health_drain_pal(g_area_hit_targets[i], 0x42, (int)object->parent);
    } else {
        int negative;
        Vec4 *jitter, *zero;
        scratch.u.particles.zero.q = 0;
        negative = -1;
        jitter = &scratch.u.particles.jitter;
        zero = &scratch.u.particles.zero;
        particle = 7;
        do {
            int lifetime = math_random_int_range(6, 16);
            int sign = math_random_int_below(2) ? negative : 1;
            scratch.u.particles.jitter.f[0] = scratch.position.f[0] + math_random_signed_float_range(0.0f, 0.5f);
            scratch.u.particles.jitter.f[1] = scratch.position.f[1] + math_random_signed_float_range(0.0f, 0.5f);
            scratch.u.particles.jitter.f[2] = scratch.position.f[2] + math_random_signed_float_range(0.0f, 0.5f);
            part_spawn_ground_effect(jitter, lifetime, 10.0f, 0.1f, 0x4010FF10, 2, sign, zero, 0.0f, 1);
            part_spawn_ground_effect(jitter, lifetime, 2.0f, 0.1f, (int)0xC0FFFFFF, 2, sign, zero, 0.0f, 1);
        } while (--particle >= 0);
    }
}
