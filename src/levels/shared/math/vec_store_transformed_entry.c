#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


typedef struct {
    int f0;
    int count;
} Hdr;

typedef struct {
    char pad0[4];
    float f4;
    char pad8[0x10 - 8];
    float v10[4];
} Ent;


extern void matrix_from_basis_rows(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern void FastVecScale(void *, void *, float);

/* Transforms a point into the object's space and stores it, scaled, in the given table entry. */
void vec_store_transformed_entry(Moby *self, int idx, void *p, float x, float y)
{
    float matrix[16];
    float vec[4];
    char *cursor = (char *)(Hdr *)self->collision;
    float scale;

    if (idx < (((Hdr *)cursor)->count >> 5)) {
        scale = 1024.0f / self->scale;
        cursor += idx * 32 + 0x10;
        matrix_from_basis_rows(matrix, self->rot_rows[0]);
        FastVecSub(vec, p, self->position);
        transform_vector(vec, vec, matrix);
        FastVecScale(vec, vec, scale);
        *(VecQuad *)((Ent *)cursor)->v10 = *(VecQuad *)vec;
        ((Ent *)cursor)->f4 = y * scale;
        ((Ent *)cursor)->v10[3] = x * scale;
    }
}
