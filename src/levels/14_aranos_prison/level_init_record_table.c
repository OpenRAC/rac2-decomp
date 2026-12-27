#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/render.h"
/* level_init_record_table and gfx_build_transformed_rows need -frac2-zero-ti-por: each clears a stack
 * vector with a por and an sq.
 * In level_init_record_table the three sda globals are reached with -G0 macro instructions as in
 * retail: the count pointer is reloaded each iteration instead of keeping its address in a
 * saved register. */
#include "structs/vector.h"

typedef struct { int x, y; float z; } LevelRecordTableRecord;
extern LevelRecordTableRecord *g_sky_shell_heights_l14 __attribute__((sda));
extern char *g_sky_data_l14 __attribute__((sda));
extern char g_view_matrix_l14[] __attribute__((sda));
extern CameraSystem g_camera_l14;
extern LevelRecordTableRecord g_level_record_source[];
extern LevelRecordTableRecord g_level_record_dest[];

/* The rotation rows are a 64-byte .lit table, read-only data. */
typedef struct { VecQuad row[4]; } Matrix64 __attribute__((aligned(16)));
extern const Matrix64 g_base_transform_matrix;

/* Sets up the level's table of ten records from a template and refreshes each active entry. */
void level_init_record_table(void) {
    Vec4 axis;
    LevelRecordTableRecord *dst = g_level_record_dest;
    float scale;
    int i;
    axis.q = 0;
    axis.f[0] = 1.0f;
    g_sky_shell_heights_l14 = dst;
    scale = FastVecDot(g_camera_l14.matrix[0], &axis);
    {
        LevelRecordTableRecord *src = g_level_record_source;
        int copyIndex;
        for (copyIndex = 0; copyIndex < 10; copyIndex++)
            dst[copyIndex].z = src[copyIndex].z * -scale;
    }
    for (i = 0; i < *(short *)(g_sky_data_l14 + 6); i++) {
        if (i >= 10)
            set_identity_matrix(g_view_matrix_l14);
        else
            cam_update_view_rotation(i);
        gfx_process_view_entry(i);
    }
}

/* Builds four scaled and rotated rows and moves them by the given transform. */
void gfx_build_transformed_rows(Vec4 *output, char *transform, float yScale, float zScale, float angle) {
    Vec4 axis;
    Matrix64 rows;
    int i;
    axis.q = 0;
    axis.f[0] = 1.0f;
    axis.f[3] = 1.0f;
    rows.row[0] = g_base_transform_matrix.row[0];
    rows.row[1] = g_base_transform_matrix.row[1];
    rows.row[2] = g_base_transform_matrix.row[2];
    rows.row[3] = g_base_transform_matrix.row[3];
    for (i = 0; i < 4; i++) {
        qcopy(&output[i], &rows.row[i]);
        output[i].f[1] *= yScale;
        output[i].f[2] *= zScale;
        if (angle != 0.0f) {
            math_apply_axis_rotation_to_quat(&output[i], &output[i], &axis, angle);
            output[i].f[3] = 1.0f;
        }
        transform_vector(&output[i], &output[i], transform);
    }
}
