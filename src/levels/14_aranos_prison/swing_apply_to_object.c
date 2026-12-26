#include "common.h"
#include "pvars/aranos_prison_swing.h"
#include "structs/vector.h"


extern float g_swing_offset __attribute__((sda));
extern void euler_rotation_basis(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* Applies the swing angle to the object: turns its rotation, moves it around its pivot point and carries along anything riding on it. */
void swing_apply_to_object(char *object) {
    Vec4 rotation, delta, world, initial;
    char *matrix;
    AranosPrisonSwingVars *vars = *(char **)(object + 0x68);
    char *angles = object + 0xF0;
    qcopy(&rotation, angles);
    *(float *)(object + 0xF4) = vars->angle;
    matrix = object + 0xC0;
    euler_rotation_basis(matrix, angles);
    object += 0x10;
    initial.q = 0;
    initial.f[2] = g_swing_offset;
    world.q = (VecQuad)initial.q;
    matrix_mul_vec3(&world, &world, matrix);
    FastVecAdd(&world, &world, object);
    FastVecSub(&delta, vars->unk_70, &world);
    FastVecAdd(object, object, &delta);
    mat_combine_and_store((char *)vars + 0x20, &delta, &rotation, angles);
}
