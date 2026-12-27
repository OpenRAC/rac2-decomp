/* Partial layouts measured from the selected-record table and output fields. */
#include "common.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/math.h"
typedef struct { char pad[0x38]; int index; char gap[0x2c]; char *records; } CamSelectedRecordTable;
extern CamSelectedRecordTable g_camera_record_table;
extern float g_fov_tangent;
typedef struct { char pad[0x140]; Vec4f position; char gap[0x220]; Vec4f basis[3]; } Output;
extern Output g_record_camera_pose;
typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 pad_0D[0x3];
    /* 0x10 */ f32 unk_10;
} CamSetFromSelectedRecordRec;

/* Apply the selected record and build the output basis from its Euler angles. */
int cam_set_from_selected_record(void)
{
    float rotation[16];
    CamSetFromSelectedRecordRec *rec = g_camera_record_table.records + (g_camera_record_table.index << 5);
    float *angles = &rec->unk_10;
    int result = rec->unk_0C;
    Vec4f *out;
    g_fov_tangent = angles[3];
    UpdateViewContext();
    out = &g_record_camera_pose.position;
    qcopy((float *)out, rec);
    sceVu0UnitMatrix(rotation);
    pad_vib_routine_f(rotation, rotation, rec->unk_10);
    pad_vib_routine_g(rotation, rotation, angles[1]);
    pad_vib_routine_e(rotation, rotation, angles[2]);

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
