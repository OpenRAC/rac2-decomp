#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"


typedef struct {
    int f0;
    int count;
} VecStoreTransformedHeader;

typedef struct {
    char pad0[4];
    float f4;
    char pad8[0x10 - 8];
    float v10[4];
} VecStoreTransformedEntry;


/* Transforms a point into the object's space and stores it, scaled, in the given table entry. */
void vec_store_transformed_entry(Moby *self, int idx, void *p, float x, float y)
{
    float matrix[16];
    float vec[4];
    char *cursor = (char *)(VecStoreTransformedHeader *)self->collision;
    float scale;

    if (idx < (((VecStoreTransformedHeader *)cursor)->count >> 5)) {
        scale = 1024.0f / self->scale;
        cursor += idx * 32 + 0x10;
        matrix_from_basis_rows(matrix, self->rot_rows[0]);
        FastVecSub(vec, p, self->position);
        transform_vector(vec, vec, matrix);
        FastVecScale(vec, vec, scale);
        vec_copy(((VecStoreTransformedEntry *)cursor)->v10, vec);
        ((VecStoreTransformedEntry *)cursor)->f4 = y * scale;
        ((VecStoreTransformedEntry *)cursor)->v10[3] = x * scale;
    }
}
