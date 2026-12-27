#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/particles.h"
#include "vector_math.h"
#include "globals/object_preview_state.h"

#include "structs/camera.h"
#define MACRO_ADDR __attribute__((section(".sdata")))
typedef struct {
    int w[4];
} Qword;
extern Qword *g_dma_packet_cursor_q __asm__("g_dma_packet_cursor") MACRO_ADDR;
extern CameraSystem g_camera;
extern ObjectPreviewState g_object_preview_state __attribute__((sda));
extern float g_preview_size_scale SDATA(D_001AD81C) __attribute__((sda));
extern Vec4 g_zero_vector MACRO_ADDR;
extern unsigned char *g_part_tex_ground_effect;

/* Emits three particles between 0.1 and 9 units in front of the camera,
   at the point the preview timer has reached; their phase advances once
   per call. */
void EmitParticlesBeforeCamera_pal(void)
{
    float offset[3] __attribute__((aligned(16)));
    float farPoint[3] __attribute__((aligned(16)));
    float nearPoint[3] __attribute__((aligned(16)));
    float position[3] __attribute__((aligned(16)));
    int phase = g_object_preview_state.phase;
    int secondPhase;
    float size, interpolation;
    Particle *particle;
    FastVecScale(offset, g_camera.matrix[0], 9.0f);
    FastVecAdd(farPoint, g_camera.pos, offset);
    FastVecScale(offset, g_camera.matrix[0], 0.1f);
    FastVecAdd(nearPoint, g_camera.pos, offset);
    interpolation = IntToFloat(g_object_preview_state.frames) * g_object_preview_state.rate;
    lerp_vector(position, nearPoint, farPoint, interpolation);
    size = g_preview_size_scale * 210000.0f;
    particle = part_spawn_gravity_fade(position, &g_zero_vector, 3, 0xFF2020, phase, 127, 127,
                            size, size, 0.0f, 0);
    if (particle) {
        particle->texture = *g_part_tex_ground_effect;
        particle->draw_range = FloatToInt(0.4f) + 64;
    }
    secondPhase = (phase + 128) % 255;
    particle = part_spawn_gravity_fade(position, &g_zero_vector, 3, 0xFF2020, secondPhase, 127, 127,
                            size, size, 0.0f, 0);
    if (particle) {
        particle->texture = *g_part_tex_ground_effect;
        particle->draw_range = FloatToInt(0.4f) + 64;
    }
    size *= 0.5f;
    particle = part_spawn_gravity_fade(position, &g_zero_vector, 3, 0xFFFFFF, secondPhase, 127, 127,
                            size, size, 0.0f, 0);
    if (particle) {
        particle->texture = *g_part_tex_ground_effect;
        particle->draw_range = FloatToInt(0.4f) + 64;
    }
    g_object_preview_state.phase++;
}
