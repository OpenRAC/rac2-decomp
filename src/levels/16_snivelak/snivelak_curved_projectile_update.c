/* func_L16_00418E38: own -G8 unit (default game profile by name). */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CurvedProjectileVars {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
} CurvedProjectileVars;

/* Per-segment tuning tables (three entries each), read $gp-relative through explicit SDATA
   views: the blend limits in degrees and the blend gains per second, then the weight above
   which the next segment starts blending. */
extern f32 D_L16_001B1C40_gp[] SDATA(D_L16_001B1C40);
extern f32 D_L16_001B1C50_gp[] SDATA(D_L16_001B1C50);
extern f32 g_curved_projectile_weight_limit __attribute__((sda));
extern char g_camera_l16_position[];
extern float math_step_value_toward_target(char *, char *, f32, f32, f32, f32);
extern void FastVecSub(char *, char *, char *);
extern void FastVecScale(char *, char *, f32);
extern void FastVecAdd(char *, char *, char *);
extern void EmitSnivelakFallingParticles(char *);
extern void *moby_get_hit(char *, u32, s32);
extern char *SpawnExplosion(char *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void DeleteMoby(char *);
extern s32 coll_test_point(char *, s32, char *, f32);
extern void moby_set_state(char *, s32, s32);
extern void vec_scale_to_length(char *, char *, f32);
extern char *part_spawn_blast_effect_moby(char *, char *, char *, f32);
extern s32 coll_sweep_from_object(char *, char *, f32, u32, s32, s32, s32, f32, f32);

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
        next = (char *)vars + 16;
        weight = (f32 *)((char *)vars + 0x40);
        rate = (f32 *)((char *)vars + 0x50);
        w = weight;
        for (; i < 3; current += 16, weight++, next += 16, rate++, w++, i++) {
            if (i == 0 || weight[-1] > g_curved_projectile_weight_limit)
                math_step_value_toward_target((char *)w, (char *)rate, 1.0f,
                              D_L16_001B1C40_gp[i] * 0.00027777778450399637f,
                              D_L16_001B1C40_gp[i] * 0.00027777778450399637f,
                              D_L16_001B1C50_gp[i] * 0.01666666753590107f);
            FastVecSub(delta, next, current);
            FastVecScale(delta, delta, *weight);
            FastVecAdd(self->position, self->position, delta);
        }
        EmitSnivelakFallingParticles(self);
        if (moby_get_hit(self, 0x10000, 0)) {
            SpawnExplosion(self->position, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 1.0f, 20.0f);
            DeleteMoby(self);
        } else if (vars->unk_48 >= 1.0f || (vars->unk_44 >= 0.5f && coll_test_point(self->position, 0, self, 0.5f)))
            moby_set_state(self, 1, -1);
        break;
    case 1:
    {
        char *endPosition = self->position;
        FastVecSub(delta, g_camera_l16_position, endPosition);
        vec_scale_to_length(delta, delta, 1.0f);
        part_spawn_blast_effect_moby(self, endPosition, delta, 0.0f);
        /* radius 2.0f is the first FP argument: each register bank keeps its order */
        coll_sweep_from_object(self, endPosition, 2.0f, 0x10001, 0, 1, 0, 5.0f, 1.0f);
        DeleteMoby(self);
        break;
    }
    }
}
