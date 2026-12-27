#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

extern CameraSystem g_camera;
extern unsigned char *g_part_tex_following_glow_table;

/* Follows an animated source joint, easing size and alpha toward their limits.
 * Corresponds to RAC1's update_animated_source_attached_fade_in_out_effect_particle. */
void part_update_joint_following_glow_pal(char *particle)
{
    char *q;
    float a[4], b[4];
    float f;

    if (!particle)
        return;
    q = particle + 32;
    if (FastDecTimer((short *)(particle + 10)) || !*(char **)q ||
        *(signed char *)(*(char **)q + 32) < 0) {
        part_kill(particle);
        return;
    }
    *(short *)(q + 0xC) = (*(unsigned short *)(q + 0xC) + 1) & 15;
    if (*(float *)(particle + 0xC) < 159600.0f) {
        *(float *)(particle + 0xC) += 4788.0f;
        if (*(float *)(particle + 0xC) > 159600.0f)
            *(float *)(particle + 0xC) = 159600.0f;
    } else if (*(float *)(particle + 0xC) > 159600.0f) {
        *(float *)(particle + 0xC) -= 19152.0f;
        if (*(float *)(particle + 0xC) < 159600.0f)
            *(float *)(particle + 0xC) = 159600.0f;
    }
    *(float *)(q + 8) += 0.0012f;
    particle[8] = FloatToInt(*(float *)(q + 8) * 255.0f);
    particle[2] = g_part_tex_following_glow_table[*(short *)(q + 0xC)];
    if (*(float *)(particle + 0xC) <= 159600.0f || *(float *)(q + 0x10) > 0.0f)
        *(float *)(q + 4) += *(float *)(q + 0x10);
    {
        float alpha;
        if (*(float *)(particle + 0xC) <= 159600.0f) {
            alpha = *(float *)(q + 4);
            f = 0.3f;
        } else {
            alpha = *(float *)(q + 4);
            f = 0.15f;
        }
        if (!(f < alpha)) {
            if (alpha < 0.0f) {
                part_kill(particle);
                return;
            }
        } else {
            *(float *)(q + 0x10) = -*(float *)(q + 0x10);
            *(float *)(q + 4) = alpha + *(float *)(q + 0x10);
        }
    }
    *(int *)(particle + 4) = (*(int *)(particle + 4) & 0xffffff) +
        (FloatToInt(*(float *)(q + 4) * 256.0f) << 24);
    *(float *)(q + 0x14) += (1.0f - *(float *)(q + 0x14)) * 0.21000001f;
    moby_transform_joint_to_world(*(void **)q, *(short *)(q + 0xE), a);
    FastVecSub(b, g_camera.pos, a);
    vec_scale_to_length(b, b, *(float *)(q + 0x14));
    FastVecAdd(particle + 16, a, b);
}
