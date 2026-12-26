#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"

/* func_US2_002E5520, the USA v2.00 copy of func_002E4708: the same C, where adding the yaw at
   D_L00_001B8DC0[6] to the angle becomes rotating buf by func_002836E8 of the matrix at +0x230. */

extern float g_camera_l00_position[];


void snd_compute_voice_pan_us2(void *self, void *other)
{
    struct AngleState { char reserved[0x40]; float angle; };
    struct AngleState *state = (struct AngleState *)self;
    float buf[4];
    float m[12];
    float w;
    float r;

    FastVecSub(buf, other, g_camera_l00_position);
    invert_rotation_matrix(m, (char *)g_camera_l00_position + 0x230);
    matrix_mul_vec3(buf, buf, m);
    w = -fast_arc_tan(buf[0], buf[1]);
    if (w < 0.0f)
        w += 6.283185307179586f;
    if (vec_length_xy(buf) < 2.0f) {
        if (state->angle >= 0.0f) {
            r = fast_subtract_rotations(w, state->angle);
            if (r > 0.2f) {
                w = FastAddRotations(state->angle, 0.2f);
            } else if (r < -0.2f) {
                w = fast_subtract_rotations(state->angle, 0.2f);
            }
            state->angle = w;
        } else {
            state->angle = w;
        }
    } else {
        state->angle = -1.0f;
    }
    FloatToInt(w * 57.2957763671875f);
}
