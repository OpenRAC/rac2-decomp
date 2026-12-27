#ifndef STRUCTS_CAMERA_CAM_SET_FROM_TRIGGER_MODEL_H
#define STRUCTS_CAMERA_CAM_SET_FROM_TRIGGER_MODEL_H

#include "common.h"

typedef struct {
    char pad0[0x10];
    float m10[4];
    char pad20[0xC0 - 0x20];
    float mC0[4];
    char padD0[0x10];
    float mE0[4];
} Model;

typedef struct {
    char pad0[0x20];
    Model *model;
    int f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    char pad38[0x60 - 0x38];
    float v60[4];
} CamTriggerModelEntry;

#endif
