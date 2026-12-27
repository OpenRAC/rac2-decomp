#include "common.h"
#include "game/moby.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/trailing_projectile.h"
#include "structs/moby.h"
#include "structs/hit_info.h"

extern Moby *g_target_list_l05[];
extern float g_moby_explode_damage_radius SDATA(D_L05_001B1578);
extern void *part_spawn_limited_blast(void *, void *, int, int, int, int, int, int,
                            int, int, int, int, int, float);
extern int coll_process_hit(void *, float, int, int, void *);

void moby_explode_damage_nearby(Moby *object)
{
    TrailingProjectileVars *state = object->pvars;
    int i;
    Moby *target;
    HitInfo impact;
    impact.flags = 0x810000;
    impact.has_push = 1;
    impact.damage = 100.0f;
    impact.source = object;
    qcopy(impact.push.f, state);
    vec_scale_to_length(impact.push.f, impact.push.f, 1.0f);
    impact.push.f[3] = HIT_PUSH_MARK;
    impact.kind = 3;
    impact.strength = 2;
    impact.source_class = (u16)object->oclass;
    for (i = 0; (target = g_target_list_l05[i]) != 0; i++) {
        if (target->in_view != 0 && target != 0 && target->state != MOBY_FREE &&
            target->state != MOBY_DELETED && target->oclass != MOBY_CLASS_HRUGIS_BEAM &&
            target->oclass != MOBY_CLASS_PULSING_LIGHT)
            QueueMobyImpact(target, &impact);
    }
    part_spawn_limited_blast(object->position, object, 0, 50, 30, 30, 30, 40,
                      1, 1, 1, 1, 67, 4.0f);
    coll_process_hit(object->position, g_moby_explode_damage_radius, 1, (s32)state->target, &impact);
}
