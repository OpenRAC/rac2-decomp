#include "common.h"
#include "pvars/barrier_pieces.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern float g_sway_amplitude_decay_rate __attribute__((sda));

/* Scales the controller of the object: when the controller is idle its position is copied to
 * the object, otherwise the controller's values are scaled and written back.
 */
void sway_update_decaying_pal(Moby *moby) {
    BarrierPiecesVars *vars = moby->pvars;
    f32 offset[4];
    f32 wave, amount, offset_x, offset_y, decay_rate, new_phase;

    if (vars->amplitude == 0.0f) {
        if (vars->turn_speed == 0.0f)
            return;
        vec_copy(moby->rot_rows[2], vars->up);
        vars->turn_speed = 0.0f;
        return;
    }
    wave = FastSin(vars->phase);
    amount = vars->amplitude;
    offset_x = FastCos(vars->angle);
    amount = amount * wave;
    offset_x = offset_x * amount;
    offset[0] = offset_x;
    offset_y = FastSin(vars->angle);
    offset_y = offset_y * amount;
    offset[1] = offset_y;
    offset[2] = 0.0f;
    matrix_mul_vec3(offset, offset, moby->rot_rows);
    offset[3] = 0.0f;
    FastVecAdd(moby->rot_rows[2], offset, vars);
    new_phase = FastAddRotations(vars->phase, vars->turn_speed);
    decay_rate = g_sway_amplitude_decay_rate;
    vars->phase = new_phase;
    ApproachValue(&vars->amplitude, 0.0f, decay_rate * (0.020000001f));
}
