/* snivelak_curved_projectile_update: own -G8 unit (default game profile by name). */
#include "common.h"
#include "pvars/curved_projectile.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/particles.h"

/* Per-segment tuning tables (three entries each), read $gp-relative through explicit SDATA
   views: the blend limits in degrees and the blend gains per second, then the weight above
   which the next segment starts blending. */
extern f32 g_level_float_table_a_gp[] SDATA(D_L16_001B1C40);
extern f32 g_level_float_table_b_gp[] SDATA(D_L16_001B1C50);
extern f32 g_curved_projectile_weight_limit __attribute__((sda));
extern char g_camera_l16_position[];
extern void EmitSnivelakFallingParticles(char *);
extern char *SpawnExplosion(char *, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 coll_sweep_from_object(char *, char *, f32, u32, f32, f32, s32, s32, s32);

/* Blends three motion segments and finishes with the object's destruction effect. */
void snivelak_curved_projectile_update(Moby *self) {
    char delta[16] __attribute__((aligned(16)));
    CurvedProjectileVars *vars = self->pvars;
    char *current;
    char *next;
    f32 *weight, *rate;
    f32 *w;
    s32 i;
    switch (self->state) {
    case 0:
        qcopy(self->position, vars);
        i = 0;
        current = vars;
        next = vars->next_point;
        weight = (f32 *)(&vars->weight);
        rate = (f32 *)((char *)vars + 0x50);
        w = weight;
        for (; i < 3; current += 16, weight++, next += 16, rate++, w++, i++) {
            if (i == 0 || weight[-1] > g_curved_projectile_weight_limit)
                math_step_value_toward_target((char *)w, (char *)rate, 1.0f,
                              g_level_float_table_a_gp[i] * 0.00027777778450399637f,
                              g_level_float_table_a_gp[i] * 0.00027777778450399637f,
                              g_level_float_table_b_gp[i] * 0.01666666753590107f);
            FastVecSub(delta, next, current);
            FastVecScale(delta, delta, *weight);
            FastVecAdd(self->position, self->position, delta);
        }
        EmitSnivelakFallingParticles(self);
        if (moby_get_hit(self, 0x10000, 0)) {
            SpawnExplosion(self->position, 1.0f, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 20.0f);
            DeleteMoby(self);
        } else if (vars->target_progress >= 1.0f || (vars->progress >= 0.5f && coll_test_point(self->position, 0, self, 0.5f)))
            moby_set_state(self, 1, -1);
        break;
    case 1:
    {
        char *endPosition = self->position;
        FastVecSub(delta, g_camera_l16_position, endPosition);
        vec_scale_to_length(delta, delta, 1.0f);
        part_spawn_blast_effect_moby(self, endPosition, delta, 0.0f);
        /* radius 2.0f is the first FP argument: each register bank keeps its order */
        coll_sweep_from_object(self, endPosition, 2.0f, 0x10001, 5.0f, 1.0f, 0, 1, 0);
        DeleteMoby(self);
        break;
    }
    }
}
