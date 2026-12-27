#include "common.h"
#include "enums/level.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/collision.h"

#include "structs/vector.h"
#include "structs/moby.h"

extern int g_current_map_index MACRO_ADDR;
extern float g_particle_ground_vector[] MACRO_ADDR;

/* Moves a falling particle with gravity and drag, and removes it when it leaves the map or sinks below the ground. */
void part_update_falling_pal(Particle *particle)
{
    Particle *fields = particle;
    float *motion = (float *)&fields->data[16];
    float floor_height = motion[3];
    float step[4] __attribute__((aligned(16)));
    VecQuad pos1, pos2;
    int old_x, old_y;
    float ground_height;

    if (g_current_map_index == LEVEL_GORN) {
        if (fields->position[2] < floor_height) {
            part_kill(particle);
            return;
        }
    } else if (fields->position[2] < floor_height || fields->position[0] < 0.0f || fields->position[1] < 0.0f || fields->position[0] > 1024.0f || fields->position[1] > 1024.0f) {
        part_kill(particle);
        return;
    }
    old_x = (int)*(float *)fields->data;
    old_y = (int)*(float *)&fields->data[4];
    FastVecAdd(step, motion, g_particle_ground_vector);
    FastVecAdd((char *)fields->data, fields->data, step);
    FastVecAdd((char *)fields->position, fields->position, step);
    if (particle->timer != 2 && (old_x != (int)*(float *)fields->data || old_y != (int)*(float *)&fields->data[4])) {
        pos1 = *(VecQuad *)fields->data;
        ground_height = coll_get_heightmap_height(&pos1);
        if (ground_height >= g_particle_ground_vector[4]) {
            pos2 = *(VecQuad *)fields->data;
            floor_height = coll_get_heightmap_height(&pos2);
        } else {
            floor_height = g_particle_ground_vector[4];
        }
        if (*(float *)&fields->data[8] < floor_height) {
            part_kill(particle);
            return;
        }
    }
    motion[2] -= 0.00392f;
    motion[3] = floor_height + g_particle_ground_vector[2];
}

extern unsigned char *g_part_tex_glow;

/* Allocates a one-byte record, nudges the source's field 8 up by 0.2, copies the source's
 * first 16 bytes into the record and fills the record's header. */
void part_spawn_ground_splash_pal(void *source, int alpha)
{
    Particle *part = part_alloc(PARTICLE_FADING_TEXTURE);
    unsigned char texture;
    int jitter;

    if (part == 0)
        return;
    ((Moby *)source)->bsphere[2] = ((Moby *)source)->bsphere[2] + 0.2f;
    qcopy(part->position, source);
    part->color = (alpha << 24) | 0x00907070;
    jitter = FloatToInt(2.0f);
    part->draw_range = (char)(jitter + 0x40);
    part->blend = 0x44;
    part->shape = 0;
    texture = *g_part_tex_glow;
    *(int *)(part->data) = alpha;
    part->size = 63000.004f;
    part->spin = 0xA0;
    part->timer = 0x16;
    part->texture = texture;
}

extern unsigned char *g_fading_texture_indices;

/* part_update_fading_texture_pal, the PAL copy of part_update_fading_texture: the same C, with a lifetime of 22 frames for
 * 27, and the table index scaled to span the same ten entries: (22 - t) * 9 / 22 for (27 - t) / 3. */
void part_update_fading_texture_pal(Particle *particle)
{
    int alpha = particle->timer * *(int *)(particle->data) / 22;
    particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
    if (FastDecTimer((u8 *)particle + 0xA)) {
        part_kill(particle);
    } else {
        particle->texture = g_fading_texture_indices[(22 - particle->timer) * 9 / 22];
    }
}
