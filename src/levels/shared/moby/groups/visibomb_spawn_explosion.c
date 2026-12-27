#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/particles.h"
#include "vector_math.h"
#include "globals/tether_impact_palette_a.h"
extern TetherImpactPaletteA g_tether_impact_palette_a, g_tether_impact_palette_b;
extern CameraSystem g_camera_l00;
extern float g_frame_time_scale_l00 MACRO_ADDR;
extern void *part_spawn_flash(void *, int, int, float, float, float, float, float);
extern void *part_spawn_firework_spark(void *, void *, int, int, float, int, int, float, int, int);
/* Emits the tether's impact smoke, distance-weighted sparks and colored fragments. */
void visibomb_spawn_explosion(Moby *actor, int fragments) {
    float point[4] __attribute__((aligned(16)));
    float delta[4], velocity[4];
    TetherImpactPaletteA first, second;
    int i, k, count, startLife, endLife;
    int *firstColor, *lastColor;
    float distance, nearPenalty, speed;
    qcopy(point, actor->position);
    point[2] += 0.3f;
    part_spawn_flash(point, 1, 0x40808080, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f);
    for (k = 0; k < 5; k++)
        part_spawn_flash(point, 1, 0x40808080, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f);
    if (!fragments) return;
    FastVecSub(delta, g_camera_l00.pos, actor->position);
    vec_clear_128((VecQuad *)velocity);
    distance = FastVecLength(delta);
    if (distance < 8.0f) count = FloatToInt(distance) + 2;
    else count = 10;
    nearPenalty = 0;
    if (distance < 7.0f) nearPenalty = 7.0f - distance;
    for (i = 0; i < count; i++) {
        speed = math_random_float_range(8.0f, 10.0f) * PER_SEC(1);
        speed -= nearPenalty * PER_SEC(1);
        first = g_tether_impact_palette_a;
        second = g_tether_impact_palette_b;
        firstColor = first.color + math_random_int_below(6);
        lastColor = second.color + math_random_int_below(6);
        startLife = math_random_int_range(15, 20);
        endLife = math_random_int_range(25, 30);
        part_spawn_firework_spark(actor->position, velocity, *firstColor, *lastColor, 400000.0f, startLife, endLife, speed, 0, 0);
    }
    if (g_frame_time_scale_l00 < 0.95f) {
        part_spawn_shockwave_ring(actor, actor->position, velocity, 15, 0x7F, 0x7F, 0x7F, 0x20, 3.0f);
        part_spawn_shockwave_ring(actor, actor->position, velocity, 24, 0x7F, 0x20, 0, 0x20, 2.0f);
    }
    part_spawn_shockwave_ring(actor, actor->position, velocity, 20, 0x7F, 0x40, 0, 0x30, 3.0f);
    part_spawn_shockwave_ring(actor, actor->position, velocity, 27, 0x60, 0x10, 0, 0x40, 2.0f);
    part_spawn_shockwave_ring(actor, actor->position, velocity, 29, 0x20, 0, 0, 0x20, 1.0f);
}
