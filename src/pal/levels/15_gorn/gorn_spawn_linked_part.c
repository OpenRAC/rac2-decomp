#include "common.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/vector.h"
static __inline__ void GornCopyQuad(void *dst, void *src) {
    vec_copy(dst, src);
}

/* Spawns a class 0x1211 part at the record that the object's table links to from slot idx, unless
   the link byte is the empty value 0xFF. The byte is read twice: `value` going on to hold the class
   keeps cse from sharing the first read, and the second becomes a register copy after reload. */
void gorn_spawn_linked_part_pal(Moby *self, int idx) {
    char *class_data = self->pclass;
    int count = *(short *)(class_data + 0x2E);

    if (count != 0) {
        int none = 0xFF;
        char *entry = class_data + (count << 4);
        int link_or_class = ((u8 *)entry)[idx + 1];

        if (link_or_class != none) {
            char *row;
            char *basis = self->rot_rows;
            char *pos = self->position;
            Moby *part;
            char *part_pvars;
            char *spawn_position;
            char *velocity;
            char matrix[0x40] __attribute__((aligned(16)));

            link_or_class = 0x1211;
            row = entry + (((u8 *)entry)[idx + 1] << 4);
            part = CreateMoby(link_or_class);
            part_pvars = part->pvars;
            spawn_position = part_pvars + 0x420;
            velocity = part_pvars + 0x410;
            scale_vector(spawn_position, row, self->scale * 0.00097656f);
            matrix_mul_vec3(spawn_position, spawn_position, basis);
            FastVecAdd(spawn_position, spawn_position, pos);
            part->update_dist = none;
            part->draw_dist = 0x1FF;
            part->scale = self->scale;
            part->flags |= MOBY_OWN_MATRIX;
            FastVecSub(velocity, spawn_position, pos);
            vec_scale_to_length(velocity, velocity, 0.32000002f);
            GornCopyQuad(part->rot_rows, basis);
            GornCopyQuad(part->rot_rows[1], self->rot_rows[1]);
            GornCopyQuad(part->rot_rows[2], self->rot_rows[2]);
            GornCopyQuad(matrix, basis);
            GornCopyQuad(matrix + 0x10, self->rot_rows[1]);
            GornCopyQuad(matrix + 0x20, self->rot_rows[2]);
            mat_get_euler_angles(matrix, part_pvars + 0x400);
            part->state = 7;
            part->parts_left = (1 << idx) | 0x8000;
            GornCopyQuad(part->position, pos);
            part->collision = 0;
        }
    }
}
