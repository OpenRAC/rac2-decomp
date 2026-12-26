/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


/* Particle.data of PARTICLE_COLLIDING. */
typedef struct {
    f32 velocity[4]; /* w: its acceleration, 0 for the usual one */
    f32 color[3]; /* red, green, blue, 0 to 1. Negative: red fades first instead of green */
    f32 alpha;
} CollidingParticle;

extern u8 *g_part_tex_white_flash;

/* Spawns a white flash that flies off, turns to another colour and stops where it hits something. With red_first the
   red fades first. A negative size takes a random one. */
void part_spawn_white_flash(VecQuad *position, VecQuad *velocity, int red_first, float size)
{
    Particle *particle = part_alloc(PARTICLE_COLLIDING);
    CollidingParticle *flash = (CollidingParticle *)particle->data;

    if (particle != 0) {
        *(VecQuad *)particle->position = *position;
        if (red_first == 0) {
            particle->color = gfx_pack_color_floats(1.0f, 1.0f, 1.0f, 0.6f);
            flash->color[0] = 1.0f;
            flash->color[1] = 1.0f;
            flash->color[2] = 1.0f;
        } else {
            particle->color = gfx_pack_color_floats(1.0f, 1.0f, 1.0f, 0.6f);
            flash->color[0] = -1.0f;
            flash->color[1] = -1.0f;
            flash->color[2] = -1.0f;
        }
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 0;
        if (size < 0.0f) {
            particle->size = math_random_float_range(5000.0f, 30000.0f);
        } else {
            particle->size = size;
        }
        particle->spin = 0;
        particle->texture = g_part_tex_white_flash[0];
        flash->alpha = 0.6f;
        particle->timer = 80;
        *(VecQuad *)flash->velocity = *velocity;
    }
}
