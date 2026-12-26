#include "common.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/robot.h"

extern void *cam_moby_create_pal(void *, s32, s16, s32, void *, void *, void *, s32, f32, f32);
extern void part_update_fading_debris_pal(void);
extern s32 g_ground_check_inhibit;

/* Throws out eight pieces of debris in random directions when the robot enemy is destroyed. */
void robot_spawn_death_debris_pal(Moby *moby) {
    Vec4f back_dir;
    Vec3f velocity;
    HoveringRobotVars *data;
    void *piece;
    f32 angle;
    f32 speed;
    f32 value;
    f32 spin;
    s32 i;

    data = moby->pvars;
    vec_scale_to_length(&back_dir, data->reaction.velocity, 0.060000002f);
    for (i = 0; i < 0xF; i++) {
        if (!(((0x7F8 >> i) ^ 1) & 1)) {
            angle = math_random_angle();
            speed = math_random_float_range(3.0f, 5.0f) * PAL_SPEED(PER_SEC(1));
            velocity.x = FastCos(angle) * speed;
            value = FastSin(angle) * speed;
            velocity.z = 0.0f;
            velocity.y = value;
            velocity.z = math_random_float_range(3.0f, 5.0f) * PAL_SPEED(PER_SEC(1));
            if (g_ground_check_inhibit != 0) {
                matrix_mul_vec3(&velocity, &velocity, moby->rot_rows);
            }
            FastVecAdd(&velocity, &velocity, &back_dir);
            spin = math_random_float_range(90.0f, 270.0f);
            value = math_random_float_range(10.0f, 20.0f);
            piece = cam_moby_create_pal(moby, 2, moby->oclass, i, moby->position, moby->rot, &velocity, 0xFF, spin, value);
            if ((*(s32 *)((s8 *)data + 0x2B4)) != 0 && piece != 0) {
                (*(s32 *)((s8 *)piece + 0x64)) = (s32)part_update_fading_debris_pal;
            }
        }
    }
}
