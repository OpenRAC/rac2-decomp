#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"


/* Transforms the two vectors by the object matrix (the second one also lifted by 2) and reports success when the object is in step 5 with its marker value. The two small-data vectors are 8-byte sda arrays so that their addresses come out as `addiu $gp`. */
extern float g_driver_sight_start_local[2] __attribute__((sda));
extern float g_driver_sight_end_local[2] __attribute__((sda));
extern float coll_probe_ground_height_below(float *, int, float);

/* Works out two sight points in front of the object for the line-of-sight test. Only works while the object is in its ready state. */
int gate_compute_sight_points(Moby *obj, float *sight_end, float *sight_start) {
    char *matrix;
    char *position;
    if (obj->oclass != MOBY_CLASS_TODANO_PATH_DRIVER || obj->state != 5) {
        return 0;
    } else {
        matrix = obj->rot_rows;
        matrix_mul_vec3(sight_start, g_driver_sight_start_local, matrix);
        position = obj->position;
        FastVecAdd(sight_start, sight_start, position);
        matrix_mul_vec3(sight_end, g_driver_sight_end_local, matrix);
        FastVecAdd(sight_end, sight_end, position);
        sight_end[2] = sight_end[2] + 2.0f;
        sight_end[2] = coll_probe_ground_height_below(sight_end, 0, 0.5f);
    }
    return 1;
}
