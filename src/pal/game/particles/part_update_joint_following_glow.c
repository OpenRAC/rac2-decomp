#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "structs/particle.h"

extern CameraSystem g_camera;
extern unsigned char *g_part_tex_following_glow_table;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 alpha;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} PartUpdateJointFollowingGlowQ;

/* Follows an animated source joint, easing size and alpha toward their limits.
 * Corresponds to RAC1's update_animated_source_attached_fade_in_out_effect_particle. */
void part_update_joint_following_glow_pal(Particle *particle)
{
    PartUpdateJointFollowingGlowQ *q;
    float a[4], b[4];
    float f;

    if (!particle)
        return;
    q = particle->data;
    if (FastDecTimer(&particle->timer) || !*(char **)q ||
        *(signed char *)(*(char **)q + 32) < 0) {
        part_kill(particle);
        return;
    }
    q->unk_0C = (q->unk_0C + 1) & 15;
    if (particle->size < 159600.0f) {
        particle->size += 4788.0f;
        if (particle->size > 159600.0f)
            particle->size = 159600.0f;
    } else if (particle->size > 159600.0f) {
        particle->size -= 19152.0f;
        if (particle->size < 159600.0f)
            particle->size = 159600.0f;
    }
    q->unk_08 += 0.0012f;
    particle->spin = FloatToInt(q->unk_08 * 255.0f);
    particle->texture = g_part_tex_following_glow_table[q->unk_0C];
    if (particle->size <= 159600.0f || q->unk_10 > 0.0f)
        q->alpha += q->unk_10;
    {
        float alpha;
        if (particle->size <= 159600.0f) {
            alpha = q->alpha;
            f = 0.3f;
        } else {
            alpha = q->alpha;
            f = 0.15f;
        }
        if (!(f < alpha)) {
            if (alpha < 0.0f) {
                part_kill(particle);
                return;
            }
        } else {
            q->unk_10 = -q->unk_10;
            q->alpha = alpha + q->unk_10;
        }
    }
    particle->color = (particle->color & 0xffffff) +
        (FloatToInt(q->alpha * 256.0f) << 24);
    q->unk_14 += (1.0f - q->unk_14) * 0.21000001f;
    moby_transform_joint_to_world(*(void **)q, q->unk_0E, a);
    FastVecSub(b, g_camera.pos, a);
    vec_scale_to_length(b, b, q->unk_14);
    FastVecAdd(particle->position, a, b);
}
