#include "common.h"
#include "enums/level.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/collision.h"

#include "structs/vector.h"
extern int g_current_map_index MACRO_ADDR;
extern float g_particle_ground_vector[] MACRO_ADDR;

/* Moves a falling particle with gravity and drag, and removes it when it leaves the map or sinks below the ground. */
void part_update_falling_pal(Particle *part)
{
    float *f = (float *)part;
    float *vel = f + 0xC;
    float floor_z = vel[3];
    float step[4] __attribute__((aligned(16)));
    VecQuad pos_a, pos_b;
    int cell_x, cell_y;
    float height;

    if (g_current_map_index == LEVEL_GORN) {
        if (f[6] < floor_z) {
            part_kill(part);
            return;
        }
    } else if (f[6] < floor_z || f[4] < 0.0f || f[5] < 0.0f || f[4] > 1024.0f || f[5] > 1024.0f) {
        part_kill(part);
        return;
    }
    cell_x = (int)f[8];
    cell_y = (int)f[9];
    FastVecAdd((char *)step, (char *)vel, (char *)g_particle_ground_vector);
    FastVecAdd((char *)(f + 8), (char *)(f + 8), (char *)step);
    FastVecAdd((char *)(f + 4), (char *)(f + 4), (char *)step);
    if (part->timer != 2 && (cell_x != (int)f[8] || cell_y != (int)f[9])) {
        pos_a = *(VecQuad *)(f + 8);
        height = coll_get_heightmap_height(&pos_a);
        if (height >= g_particle_ground_vector[4]) {
            pos_b = *(VecQuad *)(f + 8);
            floor_z = coll_get_heightmap_height(&pos_b);
        } else {
            floor_z = g_particle_ground_vector[4];
        }
        if (f[10] < floor_z) {
            part_kill(part);
            return;
        }
    }
    vel[2] -= 0.00392f;
    vel[3] = floor_z + g_particle_ground_vector[2];
}


extern int ref_002BA8A0_01(float f);
extern unsigned char *g_part_tex_glow;

/* Allocates a one-byte record, nudges the source's field 8 up by 0.2, copies the source's
 * first 16 bytes into the record and fills the record's header. */
void part_spawn_glow_pal(void *source, int alpha)
{
    Particle *part = part_alloc(1);
    unsigned char texture;
    int jitter;

    if (part == 0)
        return;
    *(float *)((char *)source + 8) = *(float *)((char *)source + 8) + 0.2f;
    qcopy(part->position, source);
    part->color = (alpha << 24) | 0x00907070;
    jitter = ref_002BA8A0_01(2.0f);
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
void part_update_fading_texture_pal(char *self)
{
    int alpha = *(short *)(self + 0xA) * *(int *)(self + 0x20) / 22;
    *(unsigned int *)(self + 4) = (*(unsigned int *)(self + 4) & 0xFFFFFFu) | (alpha << 24);
    if (FastDecTimer(self + 0xA)) {
        part_kill(self);
    } else {
        self[2] = g_fading_texture_indices[(22 - *(short *)(self + 0xA)) * 9 / 22];
    }
}
