/* Partial layouts measured from the selected-record table and output fields. */
#include "common.h"
typedef struct { char pad[0x38]; int index; char gap[0x2c]; char *records; } Table;
extern Table g_camera_record_table;
extern float ref_L00_002E6A60_01;
typedef struct { float x, y, z, w; } Vec;
typedef struct { char pad[0x140]; Vec position; char gap[0x220]; Vec basis[3]; } Output;
extern Output g_record_camera_pose;
extern void UpdateViewContext(void);
extern void func_00129178(void *);
extern void pad_vib_routine_f(void *, void *, float);
extern void pad_vib_routine_g(void *, void *, float);
extern void pad_vib_routine_e(void *, void *, float);
/* Apply the selected record and build the output basis from its Euler angles. */
int cam_set_from_selected_record(void)
{
    float rotation[16];
    char *rec = g_camera_record_table.records + (g_camera_record_table.index << 5);
    char *angles = rec + 0x10;
    int result = *(unsigned char *)(rec + 12);
    float *out;
    ref_L00_002E6A60_01 = *(float *)(angles + 12);
    UpdateViewContext();
    out = (float *)&g_record_camera_pose.position;
    qcopy(out, rec);
    func_00129178(rotation);
    pad_vib_routine_f(rotation, rotation, *(float *)(rec + 16));
    pad_vib_routine_g(rotation, rotation, *(float *)(angles + 4));
    pad_vib_routine_e(rotation, rotation, *(float *)(angles + 8));

    g_record_camera_pose.basis[0].x = -rotation[8];
    g_record_camera_pose.basis[1].x = -rotation[0];
    g_record_camera_pose.basis[2].x = rotation[4];
    g_record_camera_pose.basis[0].y = -rotation[9];
    g_record_camera_pose.basis[1].y = -rotation[1];
    g_record_camera_pose.basis[2].y = rotation[5];
    g_record_camera_pose.basis[0].z = -rotation[10];
    g_record_camera_pose.basis[1].z = -rotation[2];
    g_record_camera_pose.basis[2].z = rotation[6];
    return result;
}
