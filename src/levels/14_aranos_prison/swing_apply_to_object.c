#include "common.h"
#include "structs/moby.h"
#include "pvars/aranos_prison_swing.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"


extern float g_swing_offset __attribute__((sda));

/* Applies the swing angle to the object: turns its rotation, moves it around its pivot point and carries along anything riding on it. */
void swing_apply_to_object(char *object) {
    Vec4 rotation, delta, world, initial;
    char *matrix;
    AranosPrisonSwingVars *vars = ((Moby *)object)->pvars;
    char *angles = object + 0xF0;
    qcopy(&rotation, angles);
    ((Moby *)object)->rot[1] = vars->angle;
    matrix = object + 0xC0;
    euler_rotation_basis(matrix, angles);
    object += 0x10;
    initial.q = 0;
    initial.f[2] = g_swing_offset;
    world.q = (VecQuad)initial.q;
    matrix_mul_vec3(&world, &world, matrix);
    FastVecAdd(&world, &world, object);
    FastVecSub(&delta, vars->position, &world);
    FastVecAdd(object, object, &delta);
    moby_ride_from_poses(&vars->ride, &delta, &rotation, angles);
}
