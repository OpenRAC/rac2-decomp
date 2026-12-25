/* KEPT: built with -G8 -frac2-qcopy, because retail keeps the addresses of the 16-byte copies in registers. */
#include "common.h"

typedef int TI128 __attribute__((mode(TI)));

/* The parts of a camera and of its definition that this file uses. */
typedef struct {
    u8 unk_00[0x84];
    /* 0x84 */ s16 definition;
} CameraRecord;

typedef struct {
    u8 unk_00[0x1D];
    /* 0x1D */ u8 unk_1D;
    u8 unk_1E[2];
    /* 0x20 */ void *user_data;
} CameraData;

typedef struct {
    u8 unk_00[0x1C];
    /* 0x1C */ CameraData *data;
} CameraDefinition;

extern CameraRecord *moby_find_record_by_handle_id(int id);
extern void cam_switch_active(void *camera, void *target, int unk_mode);
extern int g_camera_definition_table;
extern char g_camera_eye_state[];

/* Switches to camera 27 and gives it the caller's data. */
void part_setup_object_effect_entry(TI128 *first, TI128 *second, void *user_data)
{
    TI128 vectors[4]; /* the caller's two, then the camera's eye and the vector after it */
    CameraRecord *camera = moby_find_record_by_handle_id(27);
    CameraDefinition *definitions = (CameraDefinition *)g_camera_definition_table;
    short index = camera->definition;
    CameraData *data = definitions[index].data;
    char *eye;
    int one = 1;

    data->unk_1D = one;
    data->user_data = user_data;
    vectors[0] = *first;
    vectors[1] = *second;
    eye = g_camera_eye_state;
    vectors[2] = *(TI128 *)eye;
    vectors[3] = *(TI128 *)(eye + 0x10);
    cam_switch_active(camera, &vectors[3], one);
}
