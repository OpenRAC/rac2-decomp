#include "names.h"
/* func_L22_003A4CA8 (576 bytes, levels 22 and 23): the dobbo-orbit twin of
 * func_L23_003C16D8, without the leading child-transform call and keyed on the
 * controller's mode byte (1..3). Same unit flags and the same qzero_nc spelling as
 * the twin: retail rebuilds the stack addresses after each quadword clear.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/space_ship.h"
#include "structs/vector.h"


extern int g_space_ship_tilt_value __attribute__((sda));

extern void moby_transform_joint_point(void *, int, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float vec_get_heading_angle(void *, void *, int);
extern float math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void func_002A05A8(void *);
extern void func_002A0F48(void *);
extern void FastVecScale(void *, void *, float);
extern void mat_align_to_dir(void *, void *, void *);
extern int FastDecTimer(short *);
extern void FastVecSub(void *, void *, void *);

/* Tilts and turns the ship's attached part to follow the ship, easing its roll toward the wanted angle. */
void space_ship_tilt_attached_part(Moby *moby) {
    VecQuad direction[1], matrix[3], angles[1], scratch[1], rotation[3], align_dir[1];
    float angle, return_angle;
    SpaceShipVars *pvars = moby->pvars;
    float target_angle;
    float accel;
    float brake;
    float max_speed;

    if ((unsigned)(*(unsigned char *)(((char *)(void *)pvars->child) + 0x43) - 1) < 3) {
        if (pvars->space_ship_tilt == 0)
            pvars->brake = 0;
        FastVecSub(direction, g_hero.motion.pos, ((char *)(void *)pvars->child) + 0x10);
        target_angle = vec_get_heading_angle((void *)pvars->child, direction, 0);
        brake = pvars->move.turn_braking + pvars->move.turn_braking;
        accel = pvars->move.turn_accel;
        max_speed = pvars->move.max_turn_speed;
        angle = 0;
        /* The turn speed kept at pvars+0x458 is what gets applied as the rotation about z. */
        math_approach_target_with_direction_mode(&angle, target_angle, accel, brake, max_speed, &pvars->brake, 0);
        qzero_nc(angles);
        ((float *)angles)[2] = *(float *)&pvars->brake;
        euler_rotation_basis(matrix, angles);
        multiply_matrix3x3(((char *)(void *)pvars->child) + 0xC0, ((char *)(void *)pvars->child) + 0xC0, matrix);
        func_002A05A8((void *)pvars->child);
        *(unsigned short *)(((char *)(void *)pvars->child) + 0x34) |= 0x106;
        func_002A0F48((void *)pvars->child);
        FastVecScale(scratch, pvars->unk_200, -1.0f);
        mat_align_to_dir(((char *)(void *)pvars->child) + 0xC0, scratch, 0);
        pvars->space_ship_tilt = g_space_ship_tilt_value;
        return;
    }
    {
        short return_timer = pvars->space_ship_tilt;

        if (return_timer != 0) {
            if (return_timer == g_space_ship_tilt_value)
                pvars->brake = 0;
            *direction = 0;
            ((float *)direction)[0] = 1.0f;
            ((float *)direction)[3] = 1.0f;
            moby_transform_joint_point(moby, 1, matrix);
            qzero_nc(angles);
            matrix_mul_vec3(direction, direction, matrix);
            target_angle = vec_get_heading_angle((void *)pvars->child, direction, 0);
            accel = pvars->move.turn_accel + pvars->move.turn_accel;
            max_speed = pvars->move.max_turn_speed;
            brake = pvars->move.turn_braking * 4.0f;
            return_angle = 0;
            math_approach_target_with_direction_mode(&return_angle, target_angle, accel, brake, max_speed, &pvars->brake, 0);
            qzero_nc(scratch);
            ((float *)scratch)[2] = *(float *)&pvars->brake;
            euler_rotation_basis(rotation, scratch);
            multiply_matrix3x3(((char *)(void *)pvars->child) + 0xC0, ((char *)(void *)pvars->child) + 0xC0, rotation);
            func_002A05A8((void *)pvars->child);
            *(unsigned short *)(((char *)(void *)pvars->child) + 0x34) |= 0x106;
            func_002A0F48((void *)pvars->child);
            FastVecScale(align_dir, pvars->unk_200, -1.0f);
            mat_align_to_dir(((char *)(void *)pvars->child) + 0xC0, align_dir, 0);
            FastDecTimer((short *)&pvars->space_ship_tilt);
        }
    }
}
