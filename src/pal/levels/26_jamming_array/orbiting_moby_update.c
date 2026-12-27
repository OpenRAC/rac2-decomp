#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
/* orbiting_moby_update_pal, the PAL copy of orbiting_moby_update: the same C, where the angular scale
 * 0.00029088825f becomes 0.0003490659f (6/5) and the reset timer is scaled for 50 Hz. It reaches
 * its small globals through $gp (-G8) and clears a stack vector with por (-frac2-zero-ti-por).
 * Each random range is a two-float block: a read at a nonzero offset of an sda block is a tied
 * macro load that stays out of delay slots, so the upper bound loads before the lower.
 */
#include "pvars/orbiting_moby.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_spherical_world_l26;
extern Vec4 g_trail_ribbon_template[6];
extern Vec4 g_spherical_world_center_l26 MACRO_ADDR;
/* Random ranges, { lower, upper }. */
extern float g_orbit_tilt_min[] __attribute__((sda));
extern float g_orbit_spin_min[] __attribute__((sda));
extern int g_orbit_object_values[2] __attribute__((sda));
extern int g_orbit_private_values[2] __attribute__((sda));
extern int g_level_frame_count_l26;
extern void vec_scale_triangle_vertices(unsigned char *, int);
extern void trail_advance_samples(unsigned char *);

void orbiting_moby_update_pal(Moby *object) {
    Vec4 position;
    union {
        float init_matrix[12];
        struct { Vec4 tangent; Vec4 rotation; Vec4 rotation_seed; } motion;
    } workspace;
    float matrix[12];
    OrbitingMobyVars *private;
    float radius;
    float angle;
    unsigned int selection;
    if (!g_spherical_world_l26 && object->state) {
        object->in_view = 0;
        object->flags |= MOBY_HIDDEN;
        return;
    }
    object->in_view = 1;
    object->flags &= ~MOBY_HIDDEN;
    private = object->pvars;
    switch (object->state) {
    case 0:
        if (g_trail_ribbon_template[0].f[3] == 0.0f) {
            position.q = 0;
            position.f[2] = DEG(120);
            euler_rotation_basis(workspace.init_matrix, &position);
            g_trail_ribbon_template[0].f[3] = 1.0f;
            g_trail_ribbon_template[1].f[3] = 1.0f;
            matrix_mul_vec3(g_trail_ribbon_template + 2, g_trail_ribbon_template, workspace.init_matrix);
            matrix_mul_vec3(g_trail_ribbon_template + 3, g_trail_ribbon_template + 1, workspace.init_matrix);
            matrix_mul_vec3(g_trail_ribbon_template + 4, g_trail_ribbon_template + 2, workspace.init_matrix);
            matrix_mul_vec3(g_trail_ribbon_template + 5, g_trail_ribbon_template + 3, workspace.init_matrix);
        }
        object->update_dist = 0xFF;
        object->draw_dist = 0x200;
        object->flags |= MOBY_GLOWS | MOBY_OWN_MATRIX;
        FastVecSub(private->orbit_out, object->position, &g_spherical_world_center_l26);
        radius = FastVecLength(private->orbit_out);
        vec_scale_to_length(private->orbit_forward, object->rot_rows, radius);
        FastVecCross(private->orbit_side, private->orbit_forward, private->orbit_out);
        vec_scale_to_length(private->orbit_side, private->orbit_side, radius);
        FastVecCross(private->orbit_forward, private->orbit_out, private->orbit_side);
        vec_scale_to_length(private->orbit_forward, private->orbit_forward, radius);
        private->tilt = math_random_signed_float_range(g_orbit_tilt_min[0], g_orbit_tilt_min[1]) * PAL_SPEED(0.00029088825f);
        private->orbit_speed = math_random_float_range(g_orbit_spin_min[0], g_orbit_spin_min[1]) * PAL_SPEED(0.00029088825f);
        private->orbit_angle = math_random_angle();
        moby_set_state(object, 1, -1);
        break;
    case 1:
        private->orbit_angle = FastAddRotations(private->orbit_angle, private->orbit_speed);
        position.f[0] = FastCos(private->orbit_angle);
        position.f[1] = FastSin(private->orbit_angle);
        position.f[2] = 0.0f;
        matrix_mul_vec3(object->position, &position, private->orbit_out);
        FastVecAdd(object->position, object->position, &g_spherical_world_center_l26);
        angle = FastAddRotations(private->orbit_angle, DEG(90));
        workspace.motion.tangent.f[0] = FastCos(angle);
        workspace.motion.tangent.f[1] = FastSin(angle);
        workspace.motion.tangent.f[2] = 0.0f;
        matrix_mul_vec3(&workspace.motion.tangent, &workspace.motion.tangent, private->orbit_out);
        mat_align_to_dir(object->rot_rows, &workspace.motion.tangent, 0);
        workspace.motion.rotation_seed.q = 0;
        workspace.motion.rotation_seed.f[2] = private->tilt;
        workspace.motion.rotation.q = (VecQuad)workspace.motion.rotation_seed.q;
        euler_rotation_basis(matrix, &workspace.motion.rotation);
        multiply_matrix3x3(object->rot_rows, object->rot_rows, matrix);
        if ((g_level_frame_count_l26 & 0xFF) == 0) vec_scale_triangle_vertices(object->rot_rows, 0);
        if (fast_dec_word_timer((int *)&private->timer)) {
            selection = (object->command + 1) & 1;
            object->command = selection;
            object->glow_color = g_orbit_object_values[object->command];
            private->timer = PAL_FRAMES(g_orbit_private_values[object->command]);
        }
        trail_advance_samples(object);
        break;
    }
}
