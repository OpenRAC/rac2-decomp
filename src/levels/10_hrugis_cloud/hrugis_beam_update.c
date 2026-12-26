#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HrugisBeamVars {
    /* 0x00 */ u8 pad_00[0x260];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ u8 pad_264[0x4];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 joint_index;
    /* 0x270 */ u8 pad_270[0xC];
    /* 0x27C */ f32 angle;
} HrugisBeamVars;

typedef int TI128 __attribute__((mode(TI)));
extern u8 *g_moby_pool_base[] __attribute__((sda));
extern void hrugis_beam_init(u8 *);
extern void DrawHrugisBeamEffect(u8 *);
extern void moby_l00_update_empty_3(void);
extern void *state_get_stored_pointer_value();
extern u8 *moby_get_motion_data(u8 *);
extern void level_append_object(u8 *, void *, int, int);
extern int moby_process_collision_hit(u8 *, int, int, int);
extern f32 math_random_angle(void);
extern f32 FastSin(f32);
extern f32 FastCos(f32);
extern f32 func_00309B38(f32, f32);
extern void moby_transform_joint_point(u8 *, int, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void FastVecScale(void *, void *, f32);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void gfx_add_draw_callback_third(void *, void *);

/* Update of the beam moby. It starts up, then each frame it follows a joint of its target
   moby, slowly turns around its own axis and draws the beam. */
void hrugis_beam_update(Moby *moby) {
    f32 up_vector[4] __attribute__((aligned(16)));
    f32 joint_matrix[4][4] __attribute__((aligned(16)));
    f32 new_position[4] __attribute__((aligned(16)));
    f32 spin_quat[4] __attribute__((aligned(16)));
    f32 spin_matrix[12] __attribute__((aligned(16)));
    HrugisBeamVars *vars = moby->pvars;
    u8 *forward;
    f32 *right;
    f32 angle;
    u8 *target;

    *(TI128 *)up_vector = 0;
    up_vector[2] = 1.0f;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (state_get_stored_pointer_value() == 0) {
            return;
        }
        hrugis_beam_init(moby);
        if (vars->unk_268 != 0) {
            level_append_object(moby, moby_l00_update_empty_3, 0, 0);
        }
        vars->angle = math_random_angle();
        break;
    case 1:
        forward = moby->rot_rows;
        right = moby->rot_rows[1];
        *(int *)(moby_get_motion_data(moby) + 0x14C) = 0;
        angle = func_00309B38(vars->angle, 0.011635531f);
        target = g_moby_pool_base[0] + (vars->unk_260 << 8);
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
