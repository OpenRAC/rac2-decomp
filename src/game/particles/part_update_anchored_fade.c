#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "units.h"
#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    u8 spin_speed;
    u8 unk_01[3];
    s32 is_fading; /* 0: it stays on its anchor */
    Moby *anchor;
} AnchoredFade;

extern CameraSystem g_camera;

/* Keeps a spinning light on its anchor, a little towards the camera, or fades it out where it is. */
void part_update_anchored_fade(Particle *particle)
{
    AnchoredFade *data = (AnchoredFade *)particle->data;

    particle->spin += data->spin_speed;
    if (data->is_fading == 0) {
        float to_camera[4] __attribute__((aligned(16)));

        qcopy(particle->position, data->anchor->position);
        FastVecSub(to_camera, g_camera.pos, particle->position);
        vec_scale_to_length(to_camera, to_camera, 0.01f);
        FastVecAdd(particle->position, particle->position, to_camera);
    } else if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    } else {
        /* Alpha 127 at 6 frames left, 0 at the end. */
        particle->color = (FloatToInt(particle->timer * PER_SEC(1270)) << 24) | PARTICLE_RGB;
    }
}
