#include "include_asm.h"
#include "common.h"

/* Matched in its own unit: the timer test needs an int-returning func_00282948, which
   L09_002B7238.c declares void. */
extern void cam_compute_view_direction(void *pos, void *out, int mode);
extern void FastVecAdd(void *dst, void *a, void *b);
extern void vec_scale_to_length(void *dst, void *src, float scale);
extern int CollLine(void *from, void *to, int mode, int filter, void *hit);
extern int coll_test_point(float radius, void *pos, int mode, int filter);
extern int PlayMobySound(int a, int b, void *object);
extern int FloatToInt(float x);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float,
                          int, float, int, int, int, int, int);
extern int coll_process_hit(void *pos, int kind, int filter, void *hit, float amount);
extern int math_fast_float_d(void *timer);
extern void moby_mark_spawned(void *object);
extern void projectile_update_orientation(void *object);

#define I(p, o) (*(int *)((p) + (o)))
#define F(p, o) (*(float *)((p) + (o)))
#define B(p, o) (*(unsigned char *)((p) + (o)))

typedef struct {
    float v[4];
    void *object;
    int flags;
    u8 a, b;
    u16 id;
    float radius;
    int mode;
} Hit;

/* Moves the projectile, then explodes it on a hit or when its timer runs out, and destroys
   it then or once it leaves the 2..1021 world box; otherwise refreshes its orientation. */
void projectile_l09_update(char *moby)
{
    char *vars = *(char **)(moby + 0x68);
    float previous_position[4] __attribute__((aligned(16)));
    float view_dir[4] __attribute__((aligned(16)));
    float start_position[4] __attribute__((aligned(16)));
    Hit hit __attribute__((aligned(16)));

    qcopy(previous_position, moby + 0x10);
    cam_compute_view_direction(moby + 0x10, view_dir, 1);
    qcopy(start_position, moby + 0x10);
    if (B(moby, 0x20) == 0) {
        FastVecAdd(moby + 0x10, moby + 0x10, vars + 0x30);
        hit.object = moby;
        hit.flags = 0x10001;
        hit.radius = F(vars, 0x54);
        hit.mode = 1;
        qcopy(hit.v, vars + 0x30);
        vec_scale_to_length(hit.v, hit.v, F(vars, 0x60));
        hit.v[3] = 5627.925f;
        hit.a = B(vars, 0x64);
        hit.b = B(vars, 0x68);
        hit.id = *(u16 *)(moby + 0xAA);
        if (CollLine(start_position, moby + 0x10, 0, I(vars, 0x40), &hit)
            || coll_test_point(0.2f, moby + 0x10, 0, I(vars, 0x40))) {
            int effect_count_a, effect_count_b, effect_count_c;

            PlayMobySound(0, 0, moby);
            effect_count_a = FloatToInt(F(vars, 0x50) * 5.0f);
            effect_count_b = FloatToInt(F(vars, 0x50) * 4.0f);
            effect_count_c = FloatToInt(F(vars, 0x50) * 10.0f);
            SpawnExplosionEffects(moby, vars + 0x30, 0, 0.0f, 0.0f, effect_count_a, effect_count_b, effect_count_c, 0.0f, 0.0f, 9.0f, F(vars, 0x50),
                          -1, 0.0f, 0, 1, -1, 0, 0x810001);
            coll_process_hit(moby + 0x10, 16, I(vars, 0x40), &hit, 1.0f);
            moby_mark_spawned(moby);
            return;
        }
    }
    if (math_fast_float_d(vars + 0x48)) {
        int effect_count_a, effect_count_b, effect_count_c;

        effect_count_a = FloatToInt(F(vars, 0x50) * 5.0f);
        effect_count_b = FloatToInt(F(vars, 0x50) * 4.0f);
        effect_count_c = FloatToInt(F(vars, 0x50) * 10.0f);
        SpawnExplosionEffects(moby, vars + 0x30, 0, 2.0f, F(vars, 0x54), effect_count_a, effect_count_b, effect_count_c, 0.0f, 0.0f, 9.0f, F(vars, 0x50),
                      -1, 0.0f, 0, 1, -1, 0, 0x810001);
        moby_mark_spawned(moby);
        return;
    }
    if (F(moby, 0x10) < 2.0f || F(moby, 0x10) > 1021.0f || F(moby, 0x14) < 2.0f
        || F(moby, 0x14) > 1021.0f || F(moby, 0x18) < 2.0f || F(moby, 0x18) > 1021.0f) {
        moby_mark_spawned(moby);
        return;
    }
    projectile_update_orientation(moby);
}
