#include "names.h"
/* func_PAL_L01_003C0A98, the PAL copy of func_L01_003BCEC8: the same C. */
#include "common.h"
#include "structs/moby.h"

/* Small data reached through $gp: these are only one instruction at -G8. */
/* Oozla debris update. */
extern int fast_dec_word_timer(void *);
extern void DeleteMoby(void *);
extern int FloatToInt(float);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern float FastCos(float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern float g_debris_drift_scale __attribute__((sda));
extern char g_coll_line_hit_point[];

/* Updates a falling debris piece. It drifts, tilts, bounces off walls, fades out near the end of its life and is then removed (PAL version). */
void debris_l01_piece_update_pal(Moby *moby)
{
    char *state = moby->pvars;
    float pos[4] __attribute__((aligned(16)));
    float saved, scale, tilt;

    qcopy(pos, moby->position);
    switch (moby->state) {
    case 0:
        DeleteMoby(moby);
        return;
    case 1:
        if (fast_dec_word_timer(state + 0x30)) {
            moby->state = 2;
            *(int *)(state + 0x30) = FloatToInt(8.666667f);
            moby->flags |= 0x2000;
            return;
        }
        break;
    case 2:
        if (fast_dec_word_timer(state + 0x30)) {
            DeleteMoby(moby);
            return;
        }
        /* Fade while the removal timer runs. */
        moby->alpha = FloatToInt((float)*(int *)(state + 0x30) * 14.76923f);
        break;
    }
    *(float *)(state + 0x40) = FastAddRotations(*(float *)(state + 0x40), 0.04188791f);
    moby->rot[2] = FastAddRotations(moby->rot[2],
                                           *(float *)(state + 0x18) * FastSin(*(float *)(state + 0x40)));
    moby->rot[0] += (*(float *)(state + 0x44) - moby->rot[0]) * 0.02f;
    if (moby->state != 2) {
        tilt = FastCos(*(float *)(state + 0x40)) * 0.17453295f;
        scale = g_debris_drift_scale;
        moby->rot[1] = tilt;
        saved = *(float *)(state + 8);
        *(float *)(state + 8) = 0.0f;
        FastVecScale(state, state, scale);
        *(float *)(state + 8) = saved;
        FastVecAdd(moby->position, moby->position, state);
        *(float *)(state + 8) -= *(float *)(state + 0x38);
        if (*(float *)(state + 8) < *(float *)(state + 0x3C))
            *(float *)(state + 8) = *(float *)(state + 0x3C);
    } else {
        moby->rot[1] += (0.17453295f - moby->rot[1]) * 0.1f;
    }
    pos[2] += 1.0f;
    if (CollLine(pos, moby->position, 2, moby, 0)) {
        qcopy(moby->position, g_coll_line_hit_point);
        /* qzero(state + 8): retail passes a misaligned pointer here (original bug; sq ignores the low four address bits). Allowed by owner ruling (2026-11-09). */
        qzero(state + 8);
        *(int *)(state + 0x38) = 0;
        qzero(state + 0x10);
        if (moby->state != 2) {
            moby->state = 2;
            *(int *)(state + 0x30) = FloatToInt(8.666667f);
            moby->flags |= 0x2000;
        }
    }
}
