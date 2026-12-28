#include "common.h"
#include "structs/flight_motion.h"
#include "units.h"
#include "pvars/hrugis_beam.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/particles.h"

extern void blast_hook_empty(void);

extern Moby *g_moby_pool_start_l10[] __attribute__((sda));
extern void hrugis_beam_init(u8 *);
extern void DrawHrugisBeamEffect(u8 *);

/* Update of the beam moby. It starts up, then each frame it follows a joint of its target
   moby, slowly turns around its own axis and draws the beam. */
void hrugis_beam_update_kr(Moby *moby) {
    f32 up_vector[4] __attribute__((aligned(16)));
    f32 joint_matrix[4][4] __attribute__((aligned(16)));
    f32 new_position[4] __attribute__((aligned(16)));
    f32 spin_quat[4] __attribute__((aligned(16)));
    f32 spin_matrix[12] __attribute__((aligned(16)));
    HrugisBeamVars *vars = moby->pvars;
    u8 *forward;
    f32 *right;
    f32 angle;
    Moby *target;

    *(VecQuad *)up_vector = 0;
    up_vector[2] = 1.0f;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (state_get_stored_pointer_value() == 0) {
            return;
        }
        hrugis_beam_init(moby);
        if (vars->is_leaving != 0) {
            space_add_enemy_kind(moby, blast_hook_empty, 0, 0);
        }
        vars->angle = math_random_angle();
        break;
    case 1:
        forward = moby->rot_rows;
        right = moby->rot_rows[1];
        moby_get_flight_motion(moby)->shows_marker = 0;
        angle = FastAddRotations(vars->angle, PER_SEC(DEG(40)));
        target = &g_moby_pool_start_l10[0][vars->linked_moby];
        vars->angle = angle;
        moby_transform_joint_point(target, vars->joint_index, joint_matrix);
        vec_scale_to_length(new_position, joint_matrix[1], 50.0f);
        FastVecAdd(new_position, joint_matrix[3], new_position);
        vec_scale_to_length(forward, joint_matrix[1], -1.0f);
        FastVecCross(right, forward, up_vector);
        vec_scale_to_length(right, right, 1.0f);
        FastVecCross(moby->rot_rows[2], right, forward);
        FastVecScale(spin_quat, forward, FastSin(vars->angle * 0.5f));
        spin_quat[3] = FastCos(vars->angle * 0.5f);
        quaternion_to_rotation_basis(spin_quat, spin_matrix);
        multiply_matrix3x3(forward, spin_matrix, forward);
        qcopy(moby->position, new_position);
        moby_process_collision_hit(moby, 0, 0, 0);
        break;
    }
    gfx_add_draw_callback_third(DrawHrugisBeamEffect, moby);
}
