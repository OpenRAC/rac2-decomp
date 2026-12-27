#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"


extern int g_heightmap_data[] __attribute__((sda));
extern float g_heightmap_height_scale[] __attribute__((sda));
extern CollisionHit g_collision_hit NOT_SDA;
extern CameraSystem g_camera NOT_SDA;
extern float g_ground_impact_height_offset __attribute__((sda));
extern void *g_particle_drift_target __attribute__((sda));

extern void *part_spawn_ripple(void *position, void *, int, float, float);
extern void part_spawn_ground_splash(void *position, int alpha, int unused);

#define MAP_SIZE 1024.0f

/* Looks for the ground around the height map or the camera at a position. It spawns a drifting particle on materials
   0, 3 and 4, which are liquids (assumed), and on others a glow, brighter further from the camera. */
void part_spawn_ground_impact_effect(float *position)
{
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    float from_camera[4] __attribute__((aligned(16)));
    float *place = start;
    /* KEPT: a float, not an int: retail keeps it in a float register. */
    float has_line = 0.0f;
    int material;

    vec_copy(start, position);
    if (g_heightmap_data[0]) {
        start[2] = coll_get_heightmap_height(&start) + g_heightmap_height_scale[0];
        if (start[2] < g_camera.pos[2] + 5.0f) {
            vec_copy(end, start);
            has_line = 1.0f;
            end[2] = end[2] - (g_heightmap_height_scale[0] + g_heightmap_height_scale[0]) - 2.0f;
        }
    } else if ((start[0] > 0.0f) && (start[1] > 0.0f) && (start[0] < MAP_SIZE) && (start[1] < MAP_SIZE)) {
        vec_copy(end, position);
        end[2] = g_camera.pos[2] - 20.0f;
        has_line = 1.0f;
    }

    if (has_line != 0.0f) {
        if (CollLine(place, &end, 18, 0, 0)) {
            material = GetCollHitMaterial();
            if ((material == 0) || (material == 4) || (material == 3)) {
                float size;

                vec_copy(place, ((u8 *)&g_collision_hit + 0x20));
                place[2] += g_ground_impact_height_offset;
                size = math_random_float_range(0.4f, 0.6f);
                part_spawn_ripple(place, g_particle_drift_target, -1, size, 5250.0f);
            } else {
                FastVecSub(&from_camera, &g_collision_hit.point.q, (float (*)[4])g_camera.pos);
                part_spawn_ground_splash(&g_collision_hit.point.q,
                                (u8)(int)(vec_length_xy(&from_camera) * PER_SEC(191) + 64.0f), 0);
            }
        }
    }
}
