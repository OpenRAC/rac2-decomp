#include "common.h"

typedef int GornQuad __attribute__((mode(TI)));

/* Copies one 16-byte quadword from src to dst. */
static __inline__ void GornCopyQuad(void *dst, void *src) {
    *(GornQuad *)dst = *(GornQuad *)src;
}

extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern char *CreateMoby(int);
extern void scale_vector(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void mat_get_euler_angles(void *, void *);

/* Spawns a class 0x1211 part at the record that the object's table links to from slot idx, unless
   the link byte is the empty value 0xFF. The byte is read twice: `link_or_class` going on to hold the class
   keeps cse from sharing the first read, and the second becomes a register copy after reload. */
void SpawnLinkedPart(char *moby, int slot) {
    char *class_data = *(char **)(moby + 0x24);
    int table_offset = *(short *)(class_data + 0x2E);

    if (table_offset != 0) {
        int no_link = 0xFF;
        char *link_table = class_data + (table_offset << 4);
        int link_or_class = ((u8 *)link_table)[slot + 1];

        if (link_or_class != no_link) {
            char *point;
            char *rotation = moby + 0xC0;
            char *position = moby + 0x10;
            char *part;
            char *part_pvars;
            char *spawn_position;
            char *velocity;
            char matrix[0x40] __attribute__((aligned(16)));

            link_or_class = 0x1211;
            point = link_table + (((u8 *)link_table)[slot + 1] << 4);
            part = CreateMoby(link_or_class);
            part_pvars = *(char **)(part + 0x68);
            spawn_position = part_pvars + 0x420;
            velocity = part_pvars + 0x410;
            scale_vector(spawn_position, point, *(float *)(moby + 0x2C) * 0.0009765599970705807f);
            matrix_mul_vec3(spawn_position, spawn_position, rotation);
            FastVecAdd(spawn_position, spawn_position, position);
            part[0x30] = no_link;
            *(u16 *)(part + 0x32) = 0x1FF;
            *(float *)(part + 0x2C) = *(float *)(moby + 0x2C);
            *(u16 *)(part + 0x34) |= 0x100;
            FastVecSub(velocity, spawn_position, position);
            vec_scale_to_length(velocity, velocity, 0.26666668f);
            GornCopyQuad(part + 0xC0, rotation);
            GornCopyQuad(part + 0xD0, moby + 0xD0);
            GornCopyQuad(part + 0xE0, moby + 0xE0);
            GornCopyQuad(matrix, rotation);
            GornCopyQuad(matrix + 0x10, moby + 0xD0);
            GornCopyQuad(matrix + 0x20, moby + 0xE0);
            mat_get_euler_angles(matrix, part_pvars + 0x400);
            part[0x20] = 7;
            *(u16 *)(part + 0x7C) = (1 << slot) | 0x8000;
            GornCopyQuad(part + 0x10, position);
            *(int *)(part + 0x98) = 0;
        }
    }
}
