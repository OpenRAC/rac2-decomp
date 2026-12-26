#include "common.h"
#include "structs/moby.h"
#include "pvars/linked.h"
#include "pvars/smolg_linked_moby.h"

extern void euler_rotation_basis(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern void transform_vector(void *, void *, void *);
extern int coll_process_hit(void *, int, void *, int, float);
extern void *func_001153D4(void *, const void *, unsigned int);
extern void moby_queue_hit_default_push(void *, void *, int, void *, float);
extern char *g_moby_candidate_list[];

/* Finds objects touching its box and hits each one (collision test for the box). */
void coll_hit_mobys_inside_box(Moby *object, LinkedVars *params) {
    float matrix[12] __attribute__((aligned(16)));
    float center[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));
    float inverse[16] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float radius;
    char *position;
    int count, i, n;

    char *candidate;
    if (params->flags & 0x100)
        return;
    euler_rotation_basis(matrix, object->rot);
    radius = params->width > params->height ? params->width : params->height;
    radius *= 0.5f;
    /* Center is initialized here before it escapes to the vector callees. */
    qzero_nc(center);
    center[2] = radius;
    position = object->position;
    matrix_mul_vec3(center, center, matrix);
    FastVecAdd(center, center, position);
    count = coll_process_hit(center, 0x10, object, 0, radius);
    if (!count)
        return;
    {
        char *candidates[count];

        func_001153D4(candidates, g_moby_candidate_list, count * 4);
        for (i = 0; i < count; i++) {
            candidate = candidates[i];
            if (!candidate || (u8)candidate[0x20] == 0xFE || (u8)candidate[0x20] == 0xFD)
                continue;
            FastVecSub(delta, candidate + 0x10, object->position);
            matrix_from_basis_rows(inverse, matrix);
            transform_vector(local, delta, inverse);
            qcopy(point, local);
            if (point[0] < -(params->width * 0.5f + params->margin_x))
                point[0] = -params->width * 0.5f;
            else if (point[0] > params->width * 0.5f + params->margin_x)
                point[0] = params->width * 0.5f;
            if (point[2] < -(params->height * 0.5f + params->margin_z))
                point[2] = -params->height * 0.5f;
            else if (point[2] > params->height * 0.5f + params->margin_z)
                point[2] = params->height * 0.5f;
            point[1] = 0;
            matrix_mul_vec3(point, point, matrix);
            FastVecAdd(point, point, object->position);
            n = coll_process_hit(point, 0x10, object, 0, params->margin_x);
            {
                int j;
                for (j = 0; j < n; j++) {
                    if (g_moby_candidate_list[j] == candidate)
                        moby_queue_hit_default_push(candidate, object, 0x10001, point, params->damage);
                }
            }
        }
    }
}

/* Finds objects touching its box and hits each one (collision test for the box). */
void coll_hit_mobys_inside_box_copy(Moby *object, SmolgLinkedMobyVars *params) {
    float matrix[12] __attribute__((aligned(16)));
    float center[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));
    float inverse[16] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float radius;
    char *position;
    int count, i, n;

    char *candidate;
    if (params->link_flags & 0x100)
        return;
    euler_rotation_basis(matrix, object->rot);
    radius = params->width > params->height ? params->width : params->height;
    radius *= 0.5f;
    /* Center is initialized here before it escapes to the vector callees. */
    qzero_nc(center);
    center[2] = radius;
    position = object->position;
    matrix_mul_vec3(center, center, matrix);
    FastVecAdd(center, center, position);
    count = coll_process_hit(center, 0x10, object, 0, radius);
    if (!count)
        return;
    {
        char *candidates[count];

        func_001153D4(candidates, g_moby_candidate_list, count * 4);
        for (i = 0; i < count; i++) {
            candidate = candidates[i];
            if (!candidate || (u8)candidate[0x20] == 0xFE || (u8)candidate[0x20] == 0xFD)
                continue;
            FastVecSub(delta, candidate + 0x10, object->position);
            matrix_from_basis_rows(inverse, matrix);
            transform_vector(local, delta, inverse);
            qcopy(point, local);
            if (point[0] < -(params->width * 0.5f + params->margin_x))
                point[0] = -params->width * 0.5f;
            else if (point[0] > params->width * 0.5f + params->margin_x)
                point[0] = params->width * 0.5f;
            if (point[2] < -(params->height * 0.5f + params->margin_z))
                point[2] = -params->height * 0.5f;
            else if (point[2] > params->height * 0.5f + params->margin_z)
                point[2] = params->height * 0.5f;
            point[1] = 0;
            matrix_mul_vec3(point, point, matrix);
            FastVecAdd(point, point, object->position);
            n = coll_process_hit(point, 0x10, object, 0, params->margin_x);
            {
                int j;
                for (j = 0; j < n; j++) {
                    if (g_moby_candidate_list[j] == candidate)
                        moby_queue_hit_default_push(candidate, object, 0x10001, point, params->damage);
                }
            }
        }
    }
}
