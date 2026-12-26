#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"


extern int g_heightmap_data[] __attribute__((sda));
extern float g_heightmap_height_scale[] __attribute__((sda));
extern VecQuad g_coll_hit_position NOT_SDA;
extern float g_camera_eye_state[4] NOT_SDA;
extern float g_ground_impact_height_offset __attribute__((sda));
extern void *g_particle_drift_target __attribute__((sda));

extern float coll_get_heightmap_height(void *position);
extern int CollLine(void *from, void *to, int flags, int ignored_moby, int hit);
extern int GetCollHitMaterial(void);
extern void *part_spawn_ripple(void *position, float, void *, float, int);
extern void part_spawn_glow(void *position, int alpha, int unused);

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

    *(VecQuad *)start = *(VecQuad *)position;
    if (g_heightmap_data[0]) {
        start[2] = coll_get_heightmap_height(&start) + g_heightmap_height_scale[0];
        if (start[2] < g_camera_eye_state[2] + 5.0f) {
            *(VecQuad *)end = *(VecQuad *)start;
            has_line = 1.0f;
            end[2] = end[2] - (g_heightmap_height_scale[0] + g_heightmap_height_scale[0]) - 2.0f;
        }
    } else if ((start[0] > 0.0f) && (start[1] > 0.0f) && (start[0] < MAP_SIZE) && (start[1] < MAP_SIZE)) {
        *(VecQuad *)end = *(VecQuad *)position;
        end[2] = g_camera_eye_state[2] - 20.0f;
        has_line = 1.0f;
    }

    if (has_line != 0.0f) {
        if (CollLine(place, &end, 18, 0, 0)) {
            material = GetCollHitMaterial();
            if ((material == 0) || (material == 4) || (material == 3)) {
                float size;

                *(VecQuad *)place = g_coll_hit_position;
                place[2] += g_ground_impact_height_offset;
                size = math_random_float_range(0.4f, 0.6f);
                part_spawn_ripple(place, size, g_particle_drift_target, 5250.0f, -1);
            } else {
                FastVecSub(&from_camera, &g_coll_hit_position, &g_camera_eye_state);
                part_spawn_glow(&g_coll_hit_position,
                                (u8)(int)(vec_length_xy(&from_camera) * 3.1833334f + 64.0f), 0);
            }
        }
    }
}
