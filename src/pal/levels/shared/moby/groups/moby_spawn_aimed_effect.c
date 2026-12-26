#include "include_asm.h"


#include "common.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
extern float fast_arc_tan(float x, float y);
extern float vec_length_xy(char *a);
extern void func_002A0F48(char *a);
extern char *part_spawn_sized(char *object, int direction, u32 position, int a3, float speed, float f13);

/* Creates a small moving effect object at a position, aims it along a direction and returns it. */
char *moby_spawn_aimed_effect_pal(char *object, char *direction, char *position, float speed)
{
    Moby *spawned = CreateMoby(0x3A6 /* moby class 934 */);
    char *vars;
    float length;

    if (spawned != 0) {
        spawned->update_dist = 0xFF;
        spawned->draw_dist = 0xFF;
        spawned->in_view = 1;
        spawned->state = 0;
        spawned->light = *(u64 *)(object + 0x38);
        qcopy(spawned->position, position);
        vars = spawned->pvars;
        qcopy(vars, direction);
        *(char **)(vars + 0x3C) = object;
        *(u32 *)(vars + 0x38) = 0xC8;
        *(float *)(vars + 0x40) = speed;
        spawned->rot[2] = fast_arc_tan(*(float *)direction, *(float *)(direction + 4));
        length = vec_length_xy(direction);
        spawned->rot[1] =
            -fast_arc_tan(length, *(float *)(direction + 8));
        *(char **)(vars + 0x48) =
            part_spawn_sized(spawned, -1, 0xF0208080, 0x60, 0.1f, 0.01f);
        func_002A0F48(spawned);
        spawned->in_view = 0;
        spawned->flags |= MOBY_HIDDEN;
    }
    return spawned;
}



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
void projectile_l09_update_pal(Moby *object)
{
    char *data = object->pvars;
    float old[4] __attribute__((aligned(16)));
    float scratch[4] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    HitInfo hit __attribute__((aligned(16)));

    qcopy(old, object->position);
    gravity_get_up_direction(object->position, scratch, 1);
    qcopy(start, object->position);
    if (object->state == 0) {
        FastVecAdd(object->position, object->position, data + 0x30);
        hit.source = object;
        hit.flags = 0x10001;
        hit.damage = *(float *)(data + 0x54);
        hit.has_push = 1;
        qcopy(hit.push.f, data + 0x30);
        vec_scale_to_length(hit.push.f, hit.push.f, *(float *)(data + 0x60));
        hit.push.f[3] = HIT_PUSH_MARK;
        hit.kind = *(unsigned char *)(data + 0x64);
        hit.strength = *(unsigned char *)(data + 0x68);
        hit.source_class = (u16)object->oclass;
        if (CollLine(start, object->position, 0, *(int *)(data + 0x40), &hit)
            || coll_test_point(0.2f, object->position, 0, *(int *)(data + 0x40))) {
            int r, g, b;

            PlayMobySound(0, 0, object);
            r = FloatToInt(*(float *)(data + 0x50) * 5.0f);
            g = FloatToInt(*(float *)(data + 0x50) * 4.0f);
            b = FloatToInt(*(float *)(data + 0x50) * 10.0f);
            SpawnExplosionEffects_pal(object, data + 0x30, 0, 0.0f, 0.0f, r, g, b, 0.0f, 0.0f, 9.0f, *(float *)(data + 0x50),
                          -1, 0.0f, 0, 1, -1, 0, 0x810001);
            coll_process_hit(object->position, 16, *(int *)(data + 0x40), &hit, 1.0f);
            DeleteMoby(object);
            return;
        }
    }
    if (fast_dec_word_timer(data + 0x48)) {
        int r, g, b;

        r = FloatToInt(*(float *)(data + 0x50) * 5.0f);
        g = FloatToInt(*(float *)(data + 0x50) * 4.0f);
        b = FloatToInt(*(float *)(data + 0x50) * 10.0f);
        SpawnExplosionEffects_pal(object, data + 0x30, 0, 2.0f, *(float *)(data + 0x54), r, g, b, 0.0f, 0.0f, 9.0f, *(float *)(data + 0x50),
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

