#include "include_asm.h"

#include "common.h"
#include "structs/vector.h"
typedef struct { unsigned char header[16]; Vec4 position, velocity_floor; } FallingParticle_C4B50;
extern void FastVecAdd(void *, void *, void *);
extern void part_kill(void *);
extern float coll_get_heightmap_height(float *);
extern float g_particle_ground_vector[];
extern float g_particle_floor_offset;
extern float g_particle_min_floor_height;

/* Moves a falling particle with its velocity, kills it when it leaves the map or drops below the ground, and pulls its velocity down each frame (PAL). */
void part_l01_update_falling_pal(FallingParticle_C4B50 *self) {
    Vec4 motion, sample, sample_again;
    float *velocity = self->velocity_floor.f;
    float floor = velocity[3];
    int old_x, old_y;
    if (self->position.f[0] < 0.0f || self->position.f[1] < 0.0f ||
        self->position.f[0] > 512.0f || self->position.f[1] > 512.0f || self->position.f[2] < floor)
        goto expired;
    motion.q = self->velocity_floor.q;
    motion.f[3] = 0.0f;
    old_x = (int)self->position.f[0];
    old_y = (int)self->position.f[1];
    FastVecAdd(self->position.f, self->position.f, motion.f);
    FastVecAdd(self->position.f, self->position.f, g_particle_ground_vector);
    if (old_x != (int)self->position.f[0] || old_y != (int)self->position.f[1]) {
        sample.q = self->position.q;
        if (coll_get_heightmap_height(sample.f) >= g_particle_min_floor_height) {
            sample_again.q = self->position.q;
            floor = coll_get_heightmap_height(sample_again.f);
        } else floor = g_particle_min_floor_height;
        if (self->position.f[2] < floor) goto expired;
    }
    goto update;
expired:
    part_kill(self);
    return;
update:
    motion.f[0] = 0.0f;
    motion.f[1] = 0.0f;
    motion.f[2] = -0.00020000001f;
    motion.f[3] = 0.0f;
    FastVecAdd(velocity, motion.f, velocity);
    velocity[3] = floor + g_particle_floor_offset;
    return;
}
