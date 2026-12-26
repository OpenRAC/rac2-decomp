#include "include_asm.h"
#include "common.h"
#include "pvars/projectile4.h"
#include "structs/moby.h"
#include "structs/hit_info.h"

/* Matched in its own unit: the timer test needs an int-returning func_00282948, which
   L09_002B7238.c declares void. */
extern void gravity_get_up_direction(void *pos, void *out, int mode);
extern void FastVecAdd(void *dst, void *a, void *b);
extern void vec_scale_to_length(void *dst, void *src, float scale);
extern int CollLine(void *from, void *to, int mode, int filter, void *hit);
extern int coll_test_point(float radius, void *pos, int mode, int filter);
extern int PlayMobySound(int a, int b, void *object);
extern int FloatToInt(float x);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float,
                          int, float, int, int, int, int, int);
extern int coll_process_hit(void *pos, int kind, int filter, void *hit, float amount);
extern int fast_dec_word_timer(void *timer);
extern void DeleteMoby(void *object);
extern void projectile_update_orientation(void *object);

/* Moves the projectile, then explodes it on a hit or when its timer runs out, and destroys
   it then or once it leaves the 2..1021 world box; otherwise refreshes its orientation. */
void projectile_l09_update(Moby *moby)
{
    Projectile4Vars *vars = moby->pvars;
    float previous_position[4] __attribute__((aligned(16)));
    float view_dir[4] __attribute__((aligned(16)));
    float start_position[4] __attribute__((aligned(16)));
    HitInfo hit __attribute__((aligned(16)));

    qcopy(previous_position, moby->position);
    gravity_get_up_direction(moby->position, view_dir, 1);
    qcopy(start_position, moby->position);
    if (moby->state == 0) {
        FastVecAdd(moby->position, moby->position, vars->unk_30);
        hit.source = moby;
        hit.flags = 0x10001;
        hit.damage = vars->damage;
        hit.has_push = 1;
        qcopy(hit.push.f, vars->unk_30);
        vec_scale_to_length(hit.push.f, hit.push.f, vars->unk_60);
        hit.push.f[3] = HIT_PUSH_MARK;
        hit.kind = vars->unk_64;
        hit.strength = vars->unk_68;
        hit.source_class = (u16)moby->oclass;
        if (CollLine(start_position, moby->position, 0, vars->unk_40, &hit)
            || coll_test_point(0.2f, moby->position, 0, vars->unk_40)) {
            int effect_count_a, effect_count_b, effect_count_c;

            PlayMobySound(0, 0, moby);
            effect_count_a = FloatToInt(vars->unk_50 * 5.0f);
            effect_count_b = FloatToInt(vars->unk_50 * 4.0f);
            effect_count_c = FloatToInt(vars->unk_50 * 10.0f);
            SpawnExplosionEffects(moby, vars->unk_30, 0, 0.0f, 0.0f, effect_count_a, effect_count_b, effect_count_c, 0.0f, 0.0f, 9.0f, vars->unk_50,
                          -1, 0.0f, 0, 1, -1, 0, 0x810001);
            coll_process_hit(moby->position, 16, vars->unk_40, &hit, 1.0f);
            DeleteMoby(moby);
            return;
        }
    }
    if (fast_dec_word_timer((char *)vars + 0x48)) {
        int effect_count_a, effect_count_b, effect_count_c;

        effect_count_a = FloatToInt(vars->unk_50 * 5.0f);
        effect_count_b = FloatToInt(vars->unk_50 * 4.0f);
        effect_count_c = FloatToInt(vars->unk_50 * 10.0f);
        SpawnExplosionEffects(moby, vars->unk_30, 0, 2.0f, vars->damage, effect_count_a, effect_count_b, effect_count_c, 0.0f, 0.0f, 9.0f, vars->unk_50,
                      -1, 0.0f, 0, 1, -1, 0, 0x810001);
        DeleteMoby(moby);
        return;
    }
    if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f || moby->position[1] < 2.0f
        || moby->position[1] > 1021.0f || moby->position[2] < 2.0f || moby->position[2] > 1021.0f) {
        DeleteMoby(moby);
        return;
    }
    projectile_update_orientation(moby);
}
