#include "common.h"
#include "pal_units.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/math.h"
#include "game/particles.h"

#include "structs/vector.h"
#include "structs/particle.h"

#define FALL_AREA_MAX 512.0f
typedef struct { unsigned char header[16]; Vec4 position, velocity_floor; } FallingParticle_C4B50;
extern float g_particle_ground_vector[]; /* added to the position each frame */
extern float g_particle_floor_offset;
extern float g_particle_min_floor_height;

/* Particle that falls with gravity and is freed when it leaves the map or sinks below the
   ground height. */
void part_update_falling_ground_pal(Particle *particle)
{
    Vec4 step, place, place_again;
    float *velocity = (float *)particle->data; /* velocity[3] is the height of the ground */
    float floor = velocity[3];
    int old_x, old_y;

    if ((particle->position[0] < 0.0f) || (particle->position[1] < 0.0f) ||
        (particle->position[0] > FALL_AREA_MAX) || (particle->position[1] > FALL_AREA_MAX) ||
        (particle->position[2] < floor)) {
        part_kill(particle);
        return;
    }
    step.q = *(VecQuad *)velocity;
    step.f[3] = 0.0f;
    old_x = (int)particle->position[0];
    old_y = (int)particle->position[1];
    FastVecAdd(particle->position, particle->position, step.f);
    FastVecAdd(particle->position, particle->position, g_particle_ground_vector);
    /* The height of the ground is looked up again only over another square of the grid. */
    if ((old_x != (int)particle->position[0]) || (old_y != (int)particle->position[1])) {
        place.q = *(VecQuad *)particle->position;
        if (coll_get_heightmap_height(place.f) >= g_particle_min_floor_height) {
            place_again.q = *(VecQuad *)particle->position;
            floor = coll_get_heightmap_height(place_again.f);
        } else {
            floor = g_particle_min_floor_height;
        }
        if (particle->position[2] < floor) {
            part_kill(particle);
            return;
        }
    }
    goto update;
    part_kill(particle);
    return;
update:
    step.f[0] = 0.0f;
    step.f[1] = 0.0f;
    step.f[2] = -PAL_ACCEL(PER_SEC_SQ(0.5f)); /* gravity */
    step.f[3] = 0.0f;
    FastVecAdd(velocity, step.f, velocity);
    velocity[3] = floor + g_particle_floor_offset;
}

extern int g_current_game_mode;
typedef struct {
    float vx, vy, vz;    
    char *owner;         
    float ox, oy, oz;    
    int *rec;            
} SparkMotion_C4D18;

/* The velocity decays by 0.98 per frame. While g_current_game_mode is clear the spark
   follows its owner (its offset moved by the velocity, then rotated by the
   owner's matrix at 0xC0) and dies with it; otherwise it drifts. */
void part_update_owner_following_spark_pal(char *self)
{
    float velocity[4], offset[4], rotated[4];
    SparkMotion_C4D18 *spark = (SparkMotion_C4D18 *)(self + 0x20);
    int *rec = spark->rec;
    Moby *owner;

    *(float *)(self + 0xC) =
        IntToFloat(*(short *)((char *)rec + 8) * (rec[3] - *(short *)(self + 0xA)) / rec[3]
                      + *(short *)((char *)rec + 0xA)) * 1000.0f;
    velocity[0] = spark->vx;
    velocity[1] = spark->vy;
    velocity[2] = spark->vz;
    FastVecScale(velocity, velocity, 0.976f);
    spark->vx = velocity[0];
    spark->vy = velocity[1];
    spark->vz = velocity[2];
    if (g_current_game_mode == GAME_MODE_PLAY) {
        owner = spark->owner;
        if (owner != 0 && owner->state != MOBY_FREE && owner->state != MOBY_DELETED) {
            offset[0] = spark->ox;
            offset[1] = spark->oy;
            offset[2] = spark->oz;
            FastVecAdd(offset, offset, velocity);
            spark->ox = offset[0];
            spark->oy = offset[1];
            spark->oz = offset[2];
            matrix_mul_vec3(rotated, offset, spark->owner + 0xC0);
            FastVecAdd(self + 0x10, spark->owner + 0x10, rotated);
        } else {
            part_kill(self);
            return;
        }
    } else {
        FastVecAdd(self + 0x10, self + 0x10, velocity);
    }
    *(unsigned char *)(self + 8) = *(unsigned char *)(self + 8) + 1;
    *(int *)(self + 4) = color_tween(rec[1], rec[0], (float)*(short *)(self + 0xA) / IntToFloat(rec[3]));
    if (FastDecTimer((short *)(self + 0xA)) != 0)
        part_kill(self);
}
