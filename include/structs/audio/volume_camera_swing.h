#ifndef STRUCTS_AUDIO_VOLUME_CAMERA_SWING_H
#define STRUCTS_AUDIO_VOLUME_CAMERA_SWING_H

#include "common.h"

typedef struct {
    f32 swing; u8 pad04[4]; s32 volume_25faf0; s32 clip_volume; s32 volume_25fa38; s32 path; u8 pad18[8];
    f32 pitch; f32 distance; f32 height; s16 type; s16 timer; f32 offset_scale; s16 keep_unk10; s16 check_yaw;
    f32 lateral_stiffness; f32 lateral_damping; f32 start_lateral_stiffness; f32 start_lateral_damping;
    s16 l_buttons_end; s16 done; s32 clip_volume2; f32 unk50; s16 set_flag1; s16 set_flag0;
} SwingCameraParams;

typedef struct {
    u8 pad0[0x18];
    f32 yaw;
    SwingCameraParams *params;
} CamDesc;

typedef struct {
 float focus[4], velocity[4]; u8 pad80[0x20]; float look_target[4], eye[4], offset[4], lateral_ease[4], up_ease[4], unkD0[4]; u8 pad100[0x10]; float look_height; u8 pad114[0x28]; float lateral_stiffness, lateral_damping; u8 pad144[0x1c];
} FollowCamBlock;

typedef struct {
    u8 pad[0x10];
    s32 flags;
} FollowCamFlags;

typedef struct {
    u8 pad[0x20];
    float unk1F0[4];
    float unk200;
    u8 pad224[0x2c];
} FollowCamSnap;

typedef struct {
    float unk130[4], unk140[4];
    u8 pad180[0xc];
    float unk15C, distance;
    u8 pad194[0x2c];
    FollowCamFlags ctl;
    u8 pad1d4[0x1c];
    FollowCamSnap snap;
    s32 mode;
} FollowCamTail;

typedef struct {
    u8 pad[4];
    float look_height, distance, unk2C, unk30, unk34, unk38;
    u8 pad3c[4];
} FollowCamReset;

typedef struct {
    float position[4];
    u8 pad10[0x10];
    FollowCamReset reset;
    u8 pad40[0x20];
    FollowCamBlock follow;
    FollowCamTail tail;
} FollowCamState;

#endif
