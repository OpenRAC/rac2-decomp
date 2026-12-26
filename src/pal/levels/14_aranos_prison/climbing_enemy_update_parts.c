#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ClimbingEnemyUpdatePartsVars {
    /* 0x00 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ u8 pad_2E0[0x1C];
    /* 0x2FC */ f32 unk_2FC;
} ClimbingEnemyUpdatePartsVars;

extern int fast_dec_word_timer(void *);
extern void group_sync_counter(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastAddRotations(float, float);
extern void enemy_attach_turn_child_parts_pal(void *, void *, int, void *, float);
extern void value_set_and_smooth_pal(void *, void *, int, int, float);
extern int fast_dec_word_timer(void *);

/* Spins the climbing enemy's parts to follow its movement each frame (faster while in state 1). */
void climbing_enemy_update_parts_pal(Moby *moby) {
    ClimbingEnemyUpdatePartsVars *vars = moby->pvars;
    float delta[4] __attribute__((aligned(16)));
    fast_dec_word_timer((unsigned char *)vars + 0x30c);
    fast_dec_word_timer((unsigned char *)vars + 0x310);
    if (moby->state_time < 65535)
        ++moby->state_time;
    group_sync_counter(moby, (unsigned char *)vars + 0x308);
    FastVecSub(delta, moby->position, vars->unk_2D0);
    qcopy(vars->unk_2D0, moby->position);
    if (moby->behavior == 1) {
        vars->unk_2FC = FastAddRotations(vars->unk_2FC, 0.25132746f);
        enemy_attach_turn_child_parts_pal(moby, (unsigned char *)vars + 0x300, 1, delta, vars->unk_2FC);
    } else {
        vars->unk_2FC = FastAddRotations(vars->unk_2FC, 0.013962637f);
        enemy_attach_turn_child_parts_pal(moby, (unsigned char *)vars + 0x300, 0, delta, vars->unk_2FC);
    }
    value_set_and_smooth_pal(moby, (unsigned char *)vars + 0x230, 7, 1, 2.0f);
}


