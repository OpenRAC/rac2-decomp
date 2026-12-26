#include "common.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "pvars/projectile4.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"

extern void gravity_get_up_direction(void *, void *, int);
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_test_point(void *, int, float, void *);
extern int coll_process_hit(void *, float, int, void *, void *);
extern void projectile_update_orientation(void *);

/* Moves a shot, tests it against the level and its targets, and explodes it on contact or timeout. */
/* This is the update of the shot moby of class 1502. */
void shot_l16_update(Moby *m)
{
    float start[4], scratch[4], old[4];
    HitInfo probe;
    Projectile4Vars *v = m->pvars;
    qcopy(start, m->position);
    gravity_get_up_direction(m->position, scratch, 1);
    qcopy(old, m->position);
    if (m->state == 0) {
        FastVecAdd(m->position, m->position, v->velocity);
        probe.source = m;
        probe.flags = 0x10001;
        probe.damage = v->damage;
        probe.has_push = 1;
        qcopy(probe.push.f, v->velocity);
        vec_scale_to_length(&probe, &probe, v->push_strength);
        probe.push.f[3] = HIT_PUSH_MARK;
        probe.kind = (*(s32 *)(&v->hit_kind));
        probe.strength = (*(s32 *)(&v->hit_strength));
        probe.source_class = (unsigned short)m->oclass;
        if (CollLine(old, m->position, 0, v->owner, &probe) ||
            coll_test_point(m->position, 0, 0.2f, v->owner)) {
            PlayMobySound(0, 0, m);
            SpawnExplosionEffects(m, v->velocity, 0, 0.0f, 0.0f, FloatToInt(v->blast_radius * 5.0f),
                         FloatToInt(v->blast_radius * 4.0f), FloatToInt(v->blast_radius * 10.0f),
                         0.0f, 0.0f, 9.0f, v->blast_radius, -1, 0.0f, 0, 1, -1, 0, 0x810001);
            coll_process_hit(m->position, 1.0f, 0x10, v->owner, &probe);
            DeleteMoby(m);
            return;
        }
    }
    if (fast_dec_word_timer(&v->timer_48)) {
        SpawnExplosionEffects(m, v->velocity, 0, 2.0f, v->damage, FloatToInt(v->blast_radius * 5.0f),
                     FloatToInt(v->blast_radius * 4.0f), FloatToInt(v->blast_radius * 10.0f),
                     0.0f, 0.0f, 9.0f, v->blast_radius, -1, 0.0f, 0, 1, -1, 0, 0x810001);
        DeleteMoby(m);
        return;
    }
    if (m->position[0] < 2.0f || m->position[0] > 1021.0f ||
        m->position[1] < 2.0f || m->position[1] > 1021.0f ||
        m->position[2] < 2.0f || m->position[2] > 1021.0f) {
        DeleteMoby(m);
        return;
    }
    projectile_update_orientation(m);
}
