#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"
/* debris_l01_piece_update_pal, the PAL copy of debris_l01_piece_update: the same C. */
#include "pvars/debris_piece.h"
#include "structs/moby.h"

/* Small data reached through $gp: these are only one instruction at -G8. */
/* Oozla debris update. */
extern float g_debris_drift_scale __attribute__((sda));
extern CollisionHit g_collision_hit_l01;

/* Updates a falling debris piece. It drifts, tilts, bounces off walls, fades out near the end of its life and is then removed (PAL version). */
void debris_l01_piece_update_pal(Moby *moby)
{
    DebrisPieceVars *state = moby->pvars;
    float pos[4] __attribute__((aligned(16)));
    float saved, scale, tilt;

    qcopy(pos, moby->position);
    switch (moby->state) {
    case 0:
        DeleteMoby(moby);
        return;
    case 1:
        if (fast_dec_word_timer(&state->timer)) {
            moby->state = 2;
            state->timer = FloatToInt(8.666667f);
            moby->flags |= 0x2000;
            return;
        }
        break;
    case 2:
        if (fast_dec_word_timer(&state->timer)) {
            DeleteMoby(moby);
            return;
        }
        /* Fade while the removal timer runs. */
        moby->alpha = FloatToInt((float)state->timer * 14.76923f);
        break;
    }
    state->sway_phase = FastAddRotations(state->sway_phase, 0.04188791f);
    moby->rot[2] = FastAddRotations(moby->rot[2],
                                           state->sway * FastSin(state->sway_phase));
    moby->rot[0] += (state->target_pitch - moby->rot[0]) * 0.02f;
    if (moby->state != 2) {
        tilt = FastCos(state->sway_phase) * DEG(10);
        scale = g_debris_drift_scale;
        moby->rot[1] = tilt;
        saved = state->height;
        state->height = 0.0f;
        FastVecScale(state, state, scale);
        state->height = saved;
        FastVecAdd(moby->position, moby->position, state);
        state->height -= state->fall_speed;
        if (state->height < state->floor_height)
            state->height = state->floor_height;
    } else {
        moby->rot[1] += (DEG(10) - moby->rot[1]) * 0.1f;
    }
    pos[2] += 1.0f;
    if (CollLine(pos, moby->position, 2, moby, 0)) {
        qcopy(moby->position, g_collision_hit_l01.point.i);
        /* qzero(state + 8): retail passes a misaligned pointer here (original bug; sq ignores the low four address bits). Allowed by owner ruling (2026-11-09). */
        qzero(&state->height);
        state->fall_speed = 0;
        qzero(state->velocity_10);
        if (moby->state != 2) {
            moby->state = 2;
            state->timer = FloatToInt(8.666667f);
            moby->flags |= 0x2000;
        }
    }
}
