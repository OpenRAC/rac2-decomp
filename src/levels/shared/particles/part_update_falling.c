#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[3];
    f32 ground; /* the height of the ground */
} FallingMotion;

#define FALL_AREA_MAX 512.0f

extern float coll_get_heightmap_height(void *position);
extern float g_weather_l01_camera_step[]; /* added to the position each frame: how the camera moved */
extern float g_falling_part_floor_height MACRO_ADDR; /* the ground is never lower than this */
extern float g_falling_part_height_offset MACRO_ADDR;

/* Moves a falling particle over the ground grid and removes it when it leaves the area or sinks below the ground. */
void part_l01_update_falling(Particle *particle)
{
    float step[4] __attribute__((aligned(16)));
    float place[4] __attribute__((aligned(16)));
    float place_again[4] __attribute__((aligned(16)));
    FallingMotion *motion = (FallingMotion *)particle->data;
    float *position;
    float ground = motion->ground;
    float new_ground;
    int old_x;
    int old_y;

    if ((particle->position[0] < 0.0f) || (particle->position[1] < 0.0f) ||
        (particle->position[0] > FALL_AREA_MAX) || (particle->position[1] > FALL_AREA_MAX) ||
        (particle->position[2] < ground)) {
        part_kill(particle);
        return;
    }
    position = particle->position;
    *(VecQuad *)step = *(VecQuad *)motion;
    old_x = (int)particle->position[0];
    old_y = (int)particle->position[1];
    step[3] = 0.0f;
    FastVecAdd(position, position, step);
    FastVecAdd(position, position, g_weather_l01_camera_step);
    /* The height of the ground is looked up again only over another square of the grid. */
    if ((old_x != (int)particle->position[0]) || (old_y != (int)particle->position[1])) {
        *(VecQuad *)place = *(VecQuad *)position;
        new_ground = coll_get_heightmap_height(place);
        if (g_falling_part_floor_height <= new_ground) {
            *(VecQuad *)place_again = *(VecQuad *)position;
            ground = coll_get_heightmap_height(place_again);
        } else {
            ground = g_falling_part_floor_height;
        }
        if (particle->position[2] < ground) {
            part_kill(particle);
            return;
        }
    }
    step[0] = 0.0f;
    step[1] = 0.0f;
    step[2] = -0.00013888889f; /* gravity */
    step[3] = 0.0f;
    FastVecAdd(motion, step, motion);
    motion->ground = ground + g_falling_part_height_offset;
}
