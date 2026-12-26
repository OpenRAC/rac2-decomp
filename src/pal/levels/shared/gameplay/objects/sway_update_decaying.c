#include "common.h"
#include "pvars/barrier_pieces.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern float g_sway_amplitude_decay_rate __attribute__((sda));
extern u8 g_camera_l22_position[];
extern f32 g_linked_toggle_near_b __attribute__((sda));
extern f32 g_linked_toggle_far_b __attribute__((sda));
extern f32 g_linked_toggle_near_a __attribute__((sda));
extern f32 g_linked_toggle_far_a __attribute__((sda));
extern u8 *g_toggle_link_table_b;
extern u8 *g_toggle_link_table_a;

/* Scales the controller of the object: when the controller is idle its position is copied to
 * the object, otherwise the controller's values are scaled and written back.
 */
void sway_update_decaying_pal(Moby *obj) {
    BarrierPiecesVars *vars = obj->pvars;
    f32 offset[4];
    f32 phase_sin, amount, dx, dy, decay_rate, new_phase;

    if (vars->amplitude == 0.0f) {
        if (vars->turn_speed == 0.0f)
            return;
        *(VecQuad *)obj->rot_rows[2] = *(VecQuad *)vars->up;
        vars->turn_speed = 0.0f;
        return;
    }
    phase_sin = FastSin(vars->phase);
    amount = vars->amplitude;
    dx = FastCos(vars->angle);
    amount = amount * phase_sin;
    dx = dx * amount;
    offset[0] = dx;
    dy = FastSin(vars->angle);
    dy = dy * amount;
    offset[1] = dy;
    offset[2] = 0.0f;
    matrix_mul_vec3(offset, offset, obj->rot_rows);
    offset[3] = 0.0f;
    FastVecAdd(obj->rot_rows[2], offset, vars);
    new_phase = FastAddRotations(vars->phase, vars->turn_speed);
    decay_rate = g_sway_amplitude_decay_rate;
    vars->phase = new_phase;
    ApproachValue(&vars->amplitude, 0.0f, decay_rate * (0.020000001f));
}
