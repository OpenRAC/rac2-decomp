#include "common.h"
#include "structs/collision.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
typedef struct {
    char pad00[0x14];
    float life;
    float fade;
    char pad1C[0x26 - 0x1C];
    s16 timer;
    char pad28[0x34 - 0x28];
    s32 stuck;
} Shard;
extern CollisionHit g_collision_hit_l00;
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void shot_damage_around(void *, void *, void *);

/* Moves a museum shard along its direction, explodes it and damages things around it when it hits something, leaves the level box or runs out of life, and queues its ground shadow (PAL version). */
void museum_shard_update_pal(Moby *obj)
{
    Shard *st;
    Vec4 from, dir, at;

    st = obj->pvars;
    dir.q = 0;
    dir.f[2] = 0.16000001f;
    qcopy(&from, obj->position);
    vec_build_spherical_offset(st, st->fade, obj->rot[2], -obj->rot[1]);
    FastVecAdd(obj->position, obj->position, st);
    if (CollLine(&from, obj->position, 0, g_hero.moby, 0)
        || coll_test_point(obj->position, 1, g_hero.moby, 0.3f)) {
        qcopy(&at, g_collision_hit_l00.point.i);
        reflect_vector(&dir, st, g_collision_hit_l00.normal.i);
        vec_scale_to_length(&dir, &dir, 0.040000003f);
        SpawnExplosionEffects_pal(obj, &dir, &at, 0.0f, 0.0f, 0, 0, 4, 0.0f, 0.0f, 9.0f, 0.4f, -1, 0.0f, 0, 0, -1, 0, 0x810001);
        shot_damage_around(obj, st, &at);
        DeleteMoby(obj);
        return;
    }
    if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f
        || obj->position[1] < 2.0f || obj->position[1] > 1021.0f
        || obj->position[2] < 2.0f || obj->position[2] > 1021.0f) {
        DeleteMoby(obj);
        return;
    }
    if (st->stuck == 0 && (FastDecTimer(&st->timer) || st->life < 0.0f)) {
        SpawnExplosionEffects_pal(obj, &dir, 0, 0.0f, 0.0f, 0, 0, 4, 0.0f, 0.0f, 9.0f, 0.4f, -1, 0.0f, 0, 0, -1, 0, 0x810001);
        DeleteMoby(obj);
        return;
    }
    {
        float fade = st->fade;
        st->life -= fade;
    }
    part_queue_ground_shadow(obj, 0.2f);
}
