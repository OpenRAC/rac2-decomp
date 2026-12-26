#include "common.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
typedef struct {
    char pad00[0x30];
    float velocity[4];
    void *owner;
    int pad44;
    int timer;
    int pad4C;
    float size;
    float radius;
    char pad58[8];
    float speed;
    int mode;
    int enabled;
} ShotState;
extern void gravity_get_up_direction(void *, void *, int);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_test_point(void *, int, float, void *);
extern int PlayMobySound(void *, int, void *);
extern int FloatToInt(float);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern int coll_process_hit(void *, int, void *, void *, float);
extern int fast_dec_word_timer(void *);
extern void DeleteMoby(void *);
extern void projectile_update_orientation(void *);

/* Moves a shot, tests it against the level and its targets, and explodes it on contact or timeout. */
/* This is the update of the shot moby of class 1502. */
void shot_l16_update(Moby *m)
{
    float start[4], scratch[4], old[4];
    HitInfo probe;
    ShotState *v = m->pvars;
    qcopy(start, m->position);
    gravity_get_up_direction(m->position, scratch, 1);
    qcopy(old, m->position);
    if (m->state == 0) {
        FastVecAdd(m->position, m->position, v->velocity);
        probe.source = m;
        probe.flags = 0x10001;
        probe.damage = v->radius;
        probe.has_push = 1;
        qcopy(probe.push.f, v->velocity);
        vec_scale_to_length(&probe, &probe, v->speed);
        probe.push.f[3] = HIT_PUSH_MARK;
        probe.kind = v->mode;
        probe.strength = v->enabled;
        probe.source_class = (unsigned short)m->oclass;
        if (CollLine(old, m->position, 0, v->owner, &probe) ||
            coll_test_point(m->position, 0, 0.2f, v->owner)) {
            PlayMobySound(0, 0, m);
            SpawnExplosionEffects(m, v->velocity, 0, 0.0f, 0.0f, FloatToInt(v->size * 5.0f),
                         FloatToInt(v->size * 4.0f), FloatToInt(v->size * 10.0f),
                         0.0f, 0.0f, 9.0f, v->size, -1, 0.0f, 0, 1, -1, 0, 0x810001);
            coll_process_hit(m->position, 0x10, v->owner, &probe, 1.0f);
            DeleteMoby(m);
            return;
        }
    }
    if (fast_dec_word_timer(&v->timer)) {
        SpawnExplosionEffects(m, v->velocity, 0, 2.0f, v->radius, FloatToInt(v->size * 5.0f),
                     FloatToInt(v->size * 4.0f), FloatToInt(v->size * 10.0f),
                     0.0f, 0.0f, 9.0f, v->size, -1, 0.0f, 0, 1, -1, 0, 0x810001);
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
