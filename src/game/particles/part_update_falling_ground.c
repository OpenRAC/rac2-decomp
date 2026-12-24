/* A drop that falls to the ground and a spark that follows a moby. */
/* KEPT: built with -mno-split-addresses, because retail reads the game mode with one lui/lw macro. */
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

typedef unsigned int TI128 __attribute__((mode(TI)));
typedef union {
    f32 f[4];
    TI128 q;
} VecQuad;

#define FALL_AREA_MAX 512.0f

extern float coll_get_heightmap_height(void *position);
extern float g_particle_ground_vector[]; /* added to the position each frame */
extern float g_particle_floor_offset;
extern float g_particle_min_floor_height;

/* Moves a falling particle over the ground grid and removes it when it leaves the area or sinks below the ground. */
void part_update_falling_ground(Particle *particle)
{
    VecQuad step, place, place_again;
    float *velocity = (float *)particle->data; /* velocity[3] is the height of the ground */
    float floor = velocity[3];
    int old_x, old_y;

    if ((particle->position[0] < 0.0f) || (particle->position[1] < 0.0f) ||
        (particle->position[0] > FALL_AREA_MAX) || (particle->position[1] > FALL_AREA_MAX) ||
        (particle->position[2] < floor)) {
        goto expired;
    }
    step.q = *(TI128 *)velocity;
    step.f[3] = 0.0f;
    old_x = (int)particle->position[0];
    old_y = (int)particle->position[1];
    FastVecAdd(particle->position, particle->position, step.f);
    FastVecAdd(particle->position, particle->position, g_particle_ground_vector);
    /* The height of the ground is looked up again only over another square of the grid. */
    if ((old_x != (int)particle->position[0]) || (old_y != (int)particle->position[1])) {
        place.q = *(TI128 *)particle->position;
        if (coll_get_heightmap_height(place.f) >= g_particle_min_floor_height) {
            place_again.q = *(TI128 *)particle->position;
            floor = coll_get_heightmap_height(place_again.f);
        } else {
            floor = g_particle_min_floor_height;
        }
        if (particle->position[2] < floor) {
            goto expired;
        }
    }
    goto update;
expired:
    part_kill(particle);
    return;
update:
    step.f[0] = 0.0f;
    step.f[1] = 0.0f;
    step.f[2] = -0.00013888889f; /* gravity */
    step.f[3] = 0.0f;
    FastVecAdd(velocity, step.f, velocity);
    velocity[3] = floor + g_particle_floor_offset;
}

/* What many sparks share. */
typedef struct {
    s32 color_start;
    s32 color_end;
    s16 size_gain; /* in its whole life, in thousands */
    s16 size_start; /* in thousands */
    s32 life;
} SparkDef;

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[3];
    Moby *owner;
    f32 offset[3]; /* from the owner, turned with it */
    SparkDef *def;
} OwnerSpark;

extern int g_current_game_mode;
extern void matrix_mul_vec3(void *out, void *vector, void *matrix);
/* FastTweenColor */
extern int moby_forward_two_values_and_amount(int from, int to, float amount);

/* Updates a spark that slows down, grows and changes colour. In normal play it moves with its owner and goes when
   the owner does; in the other game modes (assumed) it drifts freely. */
void UpdateOwnerFollowingSpark(Particle *particle)
{
    float velocity[4], offset[4], rotated[4];
    OwnerSpark *spark = (OwnerSpark *)particle->data;
    SparkDef *def = spark->def;
    Moby *owner;

    particle->size = IntToFloat(def->size_gain * (def->life - particle->timer) / def->life + def->size_start) * 1000.0f;
    velocity[0] = spark->velocity[0];
    velocity[1] = spark->velocity[1];
    velocity[2] = spark->velocity[2];
    FastVecScale(velocity, velocity, 0.98f);
    spark->velocity[0] = velocity[0];
    spark->velocity[1] = velocity[1];
    spark->velocity[2] = velocity[2];
    if (g_current_game_mode == 0) {
        owner = spark->owner;
        if ((owner != 0) && (owner->state != MOBY_FREE) && (owner->state != MOBY_DELETED)) {
            offset[0] = spark->offset[0];
            offset[1] = spark->offset[1];
            offset[2] = spark->offset[2];
            FastVecAdd(offset, offset, velocity);
            spark->offset[0] = offset[0];
            spark->offset[1] = offset[1];
            spark->offset[2] = offset[2];
            matrix_mul_vec3(rotated, offset, spark->owner->rot_rows);
            FastVecAdd(particle->position, spark->owner->position, rotated);
        } else {
            part_kill(particle);
            return;
        }
    } else {
        FastVecAdd(particle->position, particle->position, velocity);
    }
    particle->spin++;
    particle->color = moby_forward_two_values_and_amount(def->color_end, def->color_start,
                                                         (float)particle->timer / IntToFloat(def->life));
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}
