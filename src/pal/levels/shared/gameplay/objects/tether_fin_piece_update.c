#include "common.h"
#include "pvars/tether_fin_piece.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"

#define FIN_PHASE_ONE 0x1000
#define FIN_PHASE_STEP 0xC0

/* Fin piece update: follows its owner, steps its spin along the point pairs and adds a random scale flicker. (PAL: 0x15 fin limit) */
void tether_fin_piece_update_pal(Moby *moby)
{
    TetherFinPieceVars *vars = moby->pvars;
    Moby *owner = vars->owner;
    u8 owner_state = owner->state;

    if ((owner_state == 0) || ((owner_state & 0xF0) == 0xF0)) {
        DeleteMoby(moby);
        return;
    }
    if (owner != 0) {
        if ((moby->flags & MOBY_HIDDEN) != (owner->flags & MOBY_HIDDEN)) {
            u16 flags = moby->flags & ~MOBY_HIDDEN;

            moby->flags = flags;
            flags |= vars->owner->flags & MOBY_HIDDEN;
            moby->flags = flags;
        }
    }
    if (g_hero.items[0].ready_frames < 0x15) {
        moby->flags |= (MOBY_HIDDEN | MOBY_NO_ANIM);
    }
    {
        int phase = vars->phase;
        int next_phase = phase - FIN_PHASE_STEP;
        int delta = -FIN_PHASE_STEP;

        vars->phase = next_phase;
        if (next_phase >= FIN_PHASE_ONE + 1) {
            delta = -FIN_PHASE_STEP - FIN_PHASE_ONE;
            vars->phase = phase - FIN_PHASE_STEP - FIN_PHASE_ONE;
        } else if (next_phase < 0) {
            delta = FIN_PHASE_ONE - FIN_PHASE_STEP;
            vars->phase = phase + (FIN_PHASE_ONE - FIN_PHASE_STEP);
        }
        offset_moby_class_point_pairs(moby->pclass, 0, delta);
    }
    moby->scale = moby->pclass->scale * vars->size * math_random_float_range(0.5f, 1.0f);
    moby->rot[1] = FastAddRotations(moby->rot[1], math_wrap_angle_to_pi(vars->size));
    refresh_moby_spatial_bounds_from_basis(moby);
}
