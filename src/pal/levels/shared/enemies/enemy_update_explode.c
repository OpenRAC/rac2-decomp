#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/gameplay.h"

/* enemy_update_explode_pal, the PAL copy of enemy_update_explode: the same C with the callees are PAL's
   moby_apply_damage_to_object_pal and SpawnExplosion_pal. */

#ifndef RAC2_T_OBJ_389848
#endif

extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);

typedef struct {
    unsigned char pad0[0x20];
    float f20;
    unsigned char pad24[0x50 - 0x24];
    unsigned char sub50[0x11];
    unsigned char b61;
    unsigned char b62;
    unsigned char pad63[0x6A - 0x63];
    unsigned char b6A;
    unsigned char pad6B[0xA8 - 0x6B];
    float fA8;
} EnemyUpdateExplodeVars;

/* Updates an enemy that explodes as soon as its health has run out (PAL). */
void enemy_update_explode_pal(Moby *moby)
{
    EnemyUpdateExplodeVars *vars = moby->pvars;
    float explosion_pos[4] __attribute__((aligned(16)));
    float offset_axis_c0[4] __attribute__((aligned(16)));
    float offset_axis_d0[4] __attribute__((aligned(16)));

    if (moby->state == 0) {
        level_list_add_key((Moby *)moby);
        moby->state = 1;
    }
    vars->b6A = 2;
    vars->fA8 = 0.01f;
    vars->b61 = 0xFF;
    vars->b62 = 0xFF;
    if (moby_apply_damage_to_object_pal(moby, vars->sub50, 0) != 0) {
        PlayMobySound(0, 0, moby);
    }
    if (vars->f20 <= 0.0f) {
        qcopy(explosion_pos, moby->position);
        vec_scale_to_length(offset_axis_d0, moby->rot_rows[1], -2.0f);
        FastVecAdd(explosion_pos, offset_axis_d0, explosion_pos);
        vec_scale_to_length(offset_axis_c0, moby->rot_rows, 1.5f);
        FastVecAdd(explosion_pos, offset_axis_c0, explosion_pos);
        SpawnExplosion_pal(explosion_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.75f, 20.0f, 1, 0, 0, 0);
        DeleteMoby(moby);
    }
}
