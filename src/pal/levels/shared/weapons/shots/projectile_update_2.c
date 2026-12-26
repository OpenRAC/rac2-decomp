#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
extern void gravity_get_up_direction(void *pos, void *out, int mode);
extern void FastVecAdd(void *dst, void *a, void *b);
extern void vec_scale_to_length(void *dst, void *src, float scale);
extern int CollLine(void *from, void *to, int mode, int filter, void *hit);
extern int coll_test_point(float radius, void *pos, int mode, int filter);
extern int PlayMobySound(int a, int b, void *object);
extern int FloatToInt(float x);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float,
                          int, float, int, int, int, int, int);
extern int coll_process_hit(void *pos, int kind, int filter, void *hit, float amount);
extern int fast_dec_word_timer(void *timer);
extern void DeleteMoby(void *object);
extern void projectile_update_orientation_pal(void *object);

/* Moves the projectile, then explodes it on a hit or when its timer runs out, and destroys
   it then or once it leaves the 2..1021 world box; otherwise refreshes its orientation. */
void projectile_l16_update_pal(Moby *object)
{
    char *vars = object->pvars;
    float old[4] __attribute__((aligned(16)));
    float scratch[4] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    HitInfo hit __attribute__((aligned(16)));

    qcopy(old, object->position);
    gravity_get_up_direction(object->position, scratch, 1);
    qcopy(start, object->position);
    if (object->state == 0) {
        FastVecAdd(object->position, object->position, vars + 0x30);
        hit.source = object;
        hit.flags = 0x10001;
        hit.damage = *(float *)(vars + 0x54);
        hit.has_push = 1;
        qcopy(hit.push.f, vars + 0x30);
        vec_scale_to_length(hit.push.f, hit.push.f, *(float *)(vars + 0x60));
        hit.push.f[3] = HIT_PUSH_MARK;
        hit.kind = *(unsigned char *)(vars + 0x64);
        hit.strength = *(unsigned char *)(vars + 0x68);
        hit.source_class = (u16)object->oclass;
        if (CollLine(start, object->position, 0, *(int *)(vars + 0x40), &hit)
            || coll_test_point(0.2f, object->position, 0, *(int *)(vars + 0x40))) {
            int r, g, b;

            PlayMobySound(0, 0, object);
            r = FloatToInt(*(float *)(vars + 0x50) * 5.0f);
            g = FloatToInt(*(float *)(vars + 0x50) * 4.0f);
            b = FloatToInt(*(float *)(vars + 0x50) * 10.0f);
            SpawnExplosionEffects_pal(object, vars + 0x30, 0, 0.0f, 0.0f, r, g, b, 0.0f, 0.0f, 9.0f, *(float *)(vars + 0x50),
                          -1, 0.0f, 0, 1, -1, 0, 0x810001);
            coll_process_hit(object->position, 16, *(int *)(vars + 0x40), &hit, 1.0f);
            DeleteMoby(object);
            return;
        }
    }
    if (fast_dec_word_timer(vars + 0x48)) {
        int r, g, b;

        r = FloatToInt(*(float *)(vars + 0x50) * 5.0f);
        g = FloatToInt(*(float *)(vars + 0x50) * 4.0f);
        b = FloatToInt(*(float *)(vars + 0x50) * 10.0f);
        SpawnExplosionEffects_pal(object, vars + 0x30, 0, 2.0f, *(float *)(vars + 0x54), r, g, b, 0.0f, 0.0f, 9.0f, *(float *)(vars + 0x50),
                      -1, 0.0f, 0, 1, -1, 0, 0x810001);
        DeleteMoby(object);
        return;
    }
    if (object->position[0] < 2.0f || object->position[0] > 1021.0f || object->position[1] < 2.0f
        || object->position[1] > 1021.0f || object->position[2] < 2.0f || object->position[2] > 1021.0f) {
        DeleteMoby(object);
        return;
    }
    projectile_update_orientation_pal(object);
}

