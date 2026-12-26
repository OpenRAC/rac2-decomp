#include "names.h"
/* func_L26_003D4590 reaches its small globals through $gp (-G8) and clears a stack vector with
 * por (-frac2-zero-ti-por). As in the level-2 state machine (L02_003C43F0-state-g8.c), each
 * random range reads its upper bound, absolutely, before its lower bound.
 */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OrbitingMobyVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ u8 pad_80[0x100];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ s32 timer;
} OrbitingMobyVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
extern int g_hero_tether_enabled;
extern Vector g_trail_ribbon_template[6];
extern Vector g_orbit_center_offset MACRO_ADDR;
extern float g_orbit_tilt_min __attribute__((sda));
/* Upper bounds, snapshotted before the lower bounds are read. */
extern volatile float g_orbit_tilt_max MACRO_ADDR;
extern float g_orbit_spin_min __attribute__((sda));
extern volatile float g_orbit_spin_max MACRO_ADDR;
extern int g_orbit_object_values[2] __attribute__((sda));
extern int g_orbit_private_values[2] __attribute__((sda));
extern int g_frame_l26_counter;
extern void euler_rotation_basis(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float math_random_signed_float_range(float, float);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern void moby_set_state(unsigned char *, int, int);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern void mat_align_to_dir(void *, void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void vec_scale_triangle_vertices(unsigned char *, int);
extern int fast_dec_word_timer(int *);
extern void trail_advance_samples(unsigned char *);

/* Per-frame update for the moby of class 3072: it moves around a circle centred on a fixed point,
   turning to face along its path and switching between two animation modes now and then. It is
   hidden while the level is not active. */
void orbiting_moby_update(Moby *object) {
    Vector position;
    union {
        float init_matrix[12];
        struct { Vector tangent; Vector rotation; Vector rotation_seed; } motion;
    } workspace;
    float matrix[12];
    OrbitingMobyVars *private;
    float radius;
    float upper;
    float angle;
    unsigned int selection;
    if (!g_hero_tether_enabled && object->state) {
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
            position.f[2] = 2.0943954f;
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
        FastVecSub(private->unk_50, object->position, &g_orbit_center_offset);
        radius = FastVecLength(private->unk_50);
        vec_scale_to_length(private->unk_60, object->rot_rows, radius);
        FastVecCross(private->unk_70, private->unk_60, private->unk_50);
        vec_scale_to_length(private->unk_70, private->unk_70, radius);
        FastVecCross(private->unk_60, private->unk_50, private->unk_70);
        vec_scale_to_length(private->unk_60, private->unk_60, radius);
        upper = g_orbit_tilt_max;
        *(float *)((char *)private + 0x188) = math_random_signed_float_range(g_orbit_tilt_min, upper) * 0.00029088825f;
        upper = g_orbit_spin_max;
        private->unk_180 = math_random_float_range(g_orbit_spin_min, upper) * 0.00029088825f;
        private->unk_184 = math_random_angle();
        moby_set_state(object, 1, -1);
        break;
    case 1:
        private->unk_184 = FastAddRotations(private->unk_184, private->unk_180);
        position.f[0] = FastCos(private->unk_184);
        position.f[1] = FastSin(private->unk_184);
        position.f[2] = 0.0f;
        matrix_mul_vec3(object->position, &position, private->unk_50);
        FastVecAdd(object->position, object->position, &g_orbit_center_offset);
        angle = FastAddRotations(private->unk_184, 1.5707965f);
        workspace.motion.tangent.f[0] = FastCos(angle);
        workspace.motion.tangent.f[1] = FastSin(angle);
        workspace.motion.tangent.f[2] = 0.0f;
        matrix_mul_vec3(&workspace.motion.tangent, &workspace.motion.tangent, private->unk_50);
        mat_align_to_dir(object->rot_rows, &workspace.motion.tangent, 0);
        workspace.motion.rotation_seed.q = 0;
        workspace.motion.rotation_seed.f[2] = private->unk_188;
        workspace.motion.rotation.q = workspace.motion.rotation_seed.q;
        euler_rotation_basis(matrix, &workspace.motion.rotation);
        multiply_matrix3x3(object->rot_rows, object->rot_rows, matrix);
        if ((g_frame_l26_counter & 0xFF) == 0) vec_scale_triangle_vertices(object->rot_rows, 0);
        if (fast_dec_word_timer((int *)&private->timer)) {
            selection = (object->unk_BC + 1) & 1;
            object->unk_BC = selection;
            object->glow_color = g_orbit_object_values[object->unk_BC];
            private->timer = g_orbit_private_values[object->unk_BC];
        }
        trail_advance_samples(object);
        break;
    }
}
