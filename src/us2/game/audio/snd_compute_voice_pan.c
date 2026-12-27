#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"

/* snd_compute_voice_pan_us2, the USA v2.00 copy of snd_compute_voice_pan: the same C, where adding the yaw at
   g_camera_eye_l00[6] to the angle becomes rotating buf by invert_rotation_matrix of the matrix at +0x230. */

extern CameraSystem g_camera_l00;


void snd_compute_voice_pan_us2(void *self, void *position)
{
    struct AngleState { char reserved[0x40]; float angle; };
    struct AngleState *state = (struct AngleState *)self;
    float buf[4];
    float m[12];
    float angleToSource;
    float angleChange;

    FastVecSub(buf, position, g_camera_l00.pos);
    invert_rotation_matrix(m, g_camera_l00.matrix[0]);
    matrix_mul_vec3(buf, buf, m);
    angleToSource = -fast_arc_tan(buf[0], buf[1]);
    if (angleToSource < 0.0f)
        angleToSource += 2 * PI;
    if (vec_length_xy(buf) < 2.0f) {
        if (state->angle >= 0.0f) {
            angleChange = fast_subtract_rotations(angleToSource, state->angle);
            if (angleChange > 0.2f) {
                angleToSource = FastAddRotations(state->angle, 0.2f);
            } else if (angleChange < -0.2f) {
                angleToSource = fast_subtract_rotations(state->angle, 0.2f);
            }
            state->angle = angleToSource;
        } else {
            state->angle = angleToSource;
        }
    } else {
        state->angle = -1.0f;
    }
    FloatToInt(angleToSource * 57.295776f);
}
