#include "names.h"
/* func_L22_003A4CA8 (576 bytes, levels 22 and 23): the dobbo-orbit twin of
 * func_L23_003C16D8, without the leading child-transform call and keyed on the
 * controller's mode byte (1..3). Same unit flags and the same qzero_nc spelling as
 * the twin: retail rebuilds the stack addresses after each quadword clear.
 */
#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

extern int g_space_ship_tilt_value __attribute__((sda));
extern char g_hero_position[];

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
    TI128 direction[1], matrix[3], angles[1], scratch[1], rotation[3], align_dir[1];
    float angle, return_angle;
    char *pvars = moby->pvars;
    float target_angle;
    float accel;
    float brake;
    float max_speed;

    if ((unsigned)(*(unsigned char *)(*(char **)(pvars + 0x440) + 0x43) - 1) < 3) {
        if (*(short *)(pvars + 0x460) == 0)
            *(int *)(pvars + 0x458) = 0;
        FastVecSub(direction, g_hero_position, *(char **)(pvars + 0x440) + 0x10);
        target_angle = vec_get_heading_angle(*(char **)(pvars + 0x440), direction, 0);
        brake = *(float *)(pvars + 0x128) + *(float *)(pvars + 0x128);
        accel = *(float *)(pvars + 0x124);
        max_speed = *(float *)(pvars + 0x12C);
        angle = 0;
        /* The turn speed kept at pvars+0x458 is what gets applied as the rotation about z. */
        math_approach_target_with_direction_mode(&angle, target_angle, accel, brake, max_speed, pvars + 0x458, 0);
        qzero_nc(angles);
        ((float *)angles)[2] = *(float *)(pvars + 0x458);
        euler_rotation_basis(matrix, angles);
        multiply_matrix3x3(*(char **)(pvars + 0x440) + 0xC0, *(char **)(pvars + 0x440) + 0xC0, matrix);
        func_002A05A8(*(char **)(pvars + 0x440));
        *(unsigned short *)(*(char **)(pvars + 0x440) + 0x34) |= 0x106;
        func_002A0F48(*(char **)(pvars + 0x440));
        FastVecScale(scratch, pvars + 0x200, -1.0f);
        mat_align_to_dir(*(char **)(pvars + 0x440) + 0xC0, scratch, 0);
        *(short *)(pvars + 0x460) = g_space_ship_tilt_value;
        return;
    }
    {
        short return_timer = *(short *)(pvars + 0x460);

        if (return_timer != 0) {
            if (return_timer == g_space_ship_tilt_value)
                *(int *)(pvars + 0x458) = 0;
            *direction = 0;
            ((float *)direction)[0] = 1.0f;
            ((float *)direction)[3] = 1.0f;
            moby_transform_joint_point(moby, 1, matrix);
            qzero_nc(angles);
            matrix_mul_vec3(direction, direction, matrix);
            target_angle = vec_get_heading_angle(*(char **)(pvars + 0x440), direction, 0);
            accel = *(float *)(pvars + 0x124) + *(float *)(pvars + 0x124);
            max_speed = *(float *)(pvars + 0x12C);
            brake = *(float *)(pvars + 0x128) * 4.0f;
            return_angle = 0;
            math_approach_target_with_direction_mode(&return_angle, target_angle, accel, brake, max_speed, pvars + 0x458, 0);
            qzero_nc(scratch);
            ((float *)scratch)[2] = *(float *)(pvars + 0x458);
            euler_rotation_basis(rotation, scratch);
            multiply_matrix3x3(*(char **)(pvars + 0x440) + 0xC0, *(char **)(pvars + 0x440) + 0xC0, rotation);
            func_002A05A8(*(char **)(pvars + 0x440));
            *(unsigned short *)(*(char **)(pvars + 0x440) + 0x34) |= 0x106;
            func_002A0F48(*(char **)(pvars + 0x440));
            FastVecScale(align_dir, pvars + 0x200, -1.0f);
            mat_align_to_dir(*(char **)(pvars + 0x440) + 0xC0, align_dir, 0);
            FastDecTimer((short *)(pvars + 0x460));
        }
    }
}
