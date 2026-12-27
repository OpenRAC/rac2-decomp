#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"
/* debris_piece_update_l01_pal, the PAL copy of debris_piece_update_l01: the same C. */
#include "pvars/debris_piece.h"
#include "structs/moby.h"

/* Small data reached through $gp: these are only one instruction at -G8. */
/* Oozla debris update. */
extern float g_debris_drift_scale __attribute__((sda));
extern CollisionHit g_collision_hit_l01;

/* Updates a falling debris piece. It drifts, tilts, bounces off walls, fades out near the end of its life and is then removed (PAL version). */
void debris_piece_update_l01_pal(Moby *moby)
{
    DebrisPieceVars *vars = moby->pvars;
    float pos[4] __attribute__((aligned(16)));
    float saved_height, drift_scale, tilt;

    qcopy(pos, moby->position);
    switch (moby->state) {
    case 0:
        DeleteMoby(moby);
        return;
    case 1:
        if (fast_dec_word_timer(&vars->timer)) {
            moby->state = 2;
            vars->timer = FloatToInt(8.666667f);
            moby->flags |= 0x2000;
            return;
        }
        break;
    case 2:
        if (fast_dec_word_timer(&vars->timer)) {
            DeleteMoby(moby);
            return;
        }
        /* Fade while the removal timer runs. */
        moby->alpha = FloatToInt((float)vars->timer * 14.76923f);
        break;
    }
    vars->sway_phase = FastAddRotations(vars->sway_phase, 0.04188791f);
    moby->rot[2] = FastAddRotations(moby->rot[2],
                                           vars->sway * FastSin(vars->sway_phase));
    moby->rot[0] += (vars->target_pitch - moby->rot[0]) * 0.02f;
    if (moby->state != 2) {
        tilt = FastCos(vars->sway_phase) * DEG(10);
        drift_scale = g_debris_drift_scale;
        moby->rot[1] = tilt;
        saved_height = vars->height;
        vars->height = 0.0f;
        FastVecScale(vars, vars, drift_scale);
        vars->height = saved_height;
        FastVecAdd(moby->position, moby->position, vars);
        vars->height -= vars->fall_speed;
        if (vars->height < vars->floor_height)
            vars->height = vars->floor_height;
    } else {
        moby->rot[1] += (DEG(10) - moby->rot[1]) * 0.1f;
    }
    pos[2] += 1.0f;
    if (CollLine(pos, moby->position, 2, moby, 0)) {
        qcopy(moby->position, g_collision_hit_l01.point.i);
        /* qzero(state + 8): retail passes a misaligned pointer here (original bug; sq ignores the low four address bits). Allowed by owner ruling (2026-11-09). */
        qzero(&vars->height);
        vars->fall_speed = 0;
        qzero(vars->velocity_10);
        if (moby->state != 2) {
            moby->state = 2;
            vars->timer = FloatToInt(8.666667f);
            moby->flags |= 0x2000;
        }
    }
}
