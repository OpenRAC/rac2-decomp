#include "common.h"
#include "structs/moby.h"

typedef int GornQuad __attribute__((mode(TI)));

/* Copies one 16-byte quadword from src to dst. */
static __inline__ void GornCopyQuad(void *dst, void *src) {
    *(GornQuad *)dst = *(GornQuad *)src;
}

extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void scale_vector(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void mat_get_euler_angles(void *, void *);

/* Spawns a class 0x1211 part at the record that the object's table links to from slot idx, unless
   the link byte is the empty value 0xFF. The byte is read twice: `link_or_class` going on to hold the class
   keeps cse from sharing the first read, and the second becomes a register copy after reload. */
void SpawnLinkedPart(Moby *moby, int slot) {
    char *class_data = moby->pclass;
    int table_offset = *(short *)(class_data + 0x2E);

    if (table_offset != 0) {
        int no_link = 0xFF;
        char *link_table = class_data + (table_offset << 4);
        int link_or_class = ((u8 *)link_table)[slot + 1];

        if (link_or_class != no_link) {
            char *point;
            char *rotation = moby->rot_rows;
            char *position = moby->position;
            Moby *part;
            char *part_pvars;
            char *spawn_position;
            char *velocity;
            char matrix[0x40] __attribute__((aligned(16)));

            link_or_class = 0x1211;
            point = link_table + (((u8 *)link_table)[slot + 1] << 4);
            part = CreateMoby(link_or_class);
            part_pvars = part->pvars;
            spawn_position = part_pvars + 0x420;
            velocity = part_pvars + 0x410;
            scale_vector(spawn_position, point, moby->scale * 0.0009765599970705807f);
            matrix_mul_vec3(spawn_position, spawn_position, rotation);
            FastVecAdd(spawn_position, spawn_position, position);
            part->update_dist = no_link;
            part->draw_dist = 0x1FF;
            part->scale = moby->scale;
            part->flags |= MOBY_OWN_MATRIX;
            FastVecSub(velocity, spawn_position, position);
            vec_scale_to_length(velocity, velocity, 0.26666668f);
            GornCopyQuad(part->rot_rows, rotation);
            GornCopyQuad(part->rot_rows[1], moby->rot_rows[1]);
            GornCopyQuad(part->rot_rows[2], moby->rot_rows[2]);
            GornCopyQuad(matrix, rotation);
            GornCopyQuad(matrix + 0x10, moby->rot_rows[1]);
            GornCopyQuad(matrix + 0x20, moby->rot_rows[2]);
            mat_get_euler_angles(matrix, part_pvars + 0x400);
            part->state = 7;
            part->parts_left = (1 << slot) | 0x8000;
            GornCopyQuad(part->position, position);
            part->collision = 0;
        }
    }
}
