#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int GornQuad __attribute__((mode(TI)));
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
   the link byte is the empty value 0xFF. The byte is read twice: `value` going on to hold the class
   keeps cse from sharing the first read, and the second becomes a register copy after reload. */
void gorn_spawn_linked_part_pal(Moby *self, int idx) {
    char *p = self->pclass;
    int count = *(short *)(p + 0x2E);

    if (count != 0) {
        int none = 0xFF;
        char *entry = p + (count << 4);
        int value = ((u8 *)entry)[idx + 1];

        if (value != none) {
            char *row;
            char *basis = self->rot_rows;
            char *pos = self->position;
            Moby *obj;
            char *st;
            char *a;
            char *b;
            char m[0x40] __attribute__((aligned(16)));

            value = 0x1211;
            row = entry + (((u8 *)entry)[idx + 1] << 4);
            obj = CreateMoby(value);
            st = obj->pvars;
            a = st + 0x420;
            b = st + 0x410;
            scale_vector(a, row, self->scale * 0.0009765599970705807f);
            matrix_mul_vec3(a, a, basis);
            FastVecAdd(a, a, pos);
            obj->update_dist = none;
            obj->draw_dist = 0x1FF;
            obj->scale = self->scale;
            obj->flags |= MOBY_OWN_MATRIX;
            FastVecSub(b, a, pos);
            vec_scale_to_length(b, b, 0.32000002f);
            GornCopyQuad(obj->rot_rows, basis);
            GornCopyQuad(obj->rot_rows[1], self->rot_rows[1]);
            GornCopyQuad(obj->rot_rows[2], self->rot_rows[2]);
            GornCopyQuad(m, basis);
            GornCopyQuad(m + 0x10, self->rot_rows[1]);
            GornCopyQuad(m + 0x20, self->rot_rows[2]);
            mat_get_euler_angles(m, st + 0x400);
            obj->state = 7;
            obj->parts_left = (1 << idx) | 0x8000;
            GornCopyQuad(obj->position, pos);
            obj->collision = 0;
        }
    }
}
