#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

typedef struct ParticleSettings {
    void *colorRange;
    void *sizeRange;
    short *frameRange;
    s32 reserved;
    s32 frameCount;
    f32 speed;
} ParticleSettings;
extern ParticleSettings g_burst_particle_settings __attribute__((sda));

/* Throws out a small burst of random particles from the object's position. */
void part_spawn_particle_burst(Moby *self) {
    f32 point[4];
    f32 direction[4];
    s32 count, i;
    *(VecQuad *)direction = 0;
    count = math_random_int_below(5);
    for (i = 0; i < count + 1; i++) {
        *(VecQuad *)point = *(VecQuad *)self->position;
        vec_add_random_offset(point, 0.1f);
        vec_add_random_offset(direction, 0.0016666668f);
        enemy_spawn_record(point, direction, &g_burst_particle_settings, (void *)1, math_random_int_range(-5, 5));
    }
}
