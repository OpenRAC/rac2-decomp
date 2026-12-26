#include "common.h"
#include "units.h"
#include "structs/camera.h"
#include "game/math.h"
#include "vector_math.h"

typedef struct {float amplitude, offset; int frames, longest;} CameraShake;
extern CameraSystem g_active_camera;
extern float g_camera_shake_frequency __attribute__((sda));

void cam_update_shake_pal(CameraShake *s, int mode)
{
    float buf[4], matrix[12];
    float ratio, cube, frequency, elapsed, ramp;
    if (g_active_camera.current != 0 && g_active_camera.current->id == 6) {
        s->frames = 0;
        s->longest = 0;
    } else if (s->frames != 0) {
        if (s->longest < s->frames) s->longest = s->frames;
        fast_dec_word_timer(&s->frames);
        ratio = IntToFloat(s->frames) / IntToFloat(s->longest);
        switch (mode) {
        case 0: {
            float value = s->amplitude * FastCos(FastNormalizeAngle(IntToFloat(s->frames) * 2.0f)) * ratio * ratio;
            s->offset = value;
            vec_scale_to_length(buf, (((float *)g_active_camera.matrix[0]) + 8), value);
            FastVecAdd(g_active_camera.pos, g_active_camera.pos, buf);
            break;
        }
        case 1: {
            float value = s->amplitude * FastCos(FastNormalizeAngle(IntToFloat(s->frames) * 2.0f)) * ratio * ratio;
            s->offset = value;
            vec_scale_to_length(buf, ((float *)g_active_camera.matrix[0]), value);
            FastVecAdd(g_active_camera.pos, g_active_camera.pos, buf);
            break;
        }
        case 2: {
            float value;
            cube = ratio * ratio * ratio;
            frequency = g_camera_shake_frequency * DEG(1);
            elapsed = IntToFloat(s->longest - s->frames) * (0.019867549f);
            ramp = elapsed * 6.0f;
            if (ramp > 1.0f) ramp = 1.0f;
            value = s->amplitude * FastSin(FastNormalizeAngle(elapsed * frequency - frequency * 8.0f)) * cube * ramp;
            s->offset = value;
            vec_set_direction_with_complement(buf, ((float *)g_active_camera.matrix[0]), value);
            quaternion_to_rotation_basis(buf, matrix);
            multiply_matrix3x3(((float *)g_active_camera.matrix[0]), matrix, ((float *)g_active_camera.matrix[0]));
            break;
        }
        }
    } else s->longest = 0;
}
