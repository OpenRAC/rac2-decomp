#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"

/* snd_compute_voice_pan_us2, the USA v2.00 copy of snd_compute_voice_pan: the same C, where adding the yaw at
   g_camera_l00_position[6] to the angle becomes rotating buf by invert_rotation_matrix of the matrix at +0x230. */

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
        w += 2 * PI;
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
    FloatToInt(w * 57.295776f);
}
