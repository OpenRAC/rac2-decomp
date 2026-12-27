#ifndef STRUCTS_CAMERA_FOLLOW_CAMERA_SETUP_H
#define STRUCTS_CAMERA_FOLLOW_CAMERA_SETUP_H

#include "common.h"

typedef struct {
    short h0, h2;
    float f4, f8;
    int iC, i10, i14, i18;
    float f1C, f20, f24;
    int i28, i2C, i30;
    float f34, f38;
    char pad3C[4];
} OrientationState;

typedef struct {
    float pos[4]; char pad10[0x40]; float direction[4]; char pad60[0x50];
    float fB0; int iB4; float fB8; int iBC, iC0;
    unsigned char bC4, bC5; short hC6;
    char padC8[0xE]; unsigned char bD6, bD7; short hD8, hDA;
    float fDC, fE0, fE4, fE8; short hEC, hEE;
    int iF0, iF4, iF8, iFC;
} CameraSettings;

typedef struct {
    float pos[4], previous[4]; int i20, i24, i28; float f2C, f30;
    int i34, i38; short h3C, h3E; char pad40[4]; int i44;
    float f48; char pad4C[4]; int i50; float f54, f58; char pad5C[4];
} MovementState;

typedef struct {
    int i0, i4, i8, iC, i10; float f14, f18; int i1C, i20, i24;
} RotationState;

typedef struct {
    char pad0[0x10]; float direction[4], previous[4]; float f30;
    short h34, h36, h38, h3A; float f3C, f40, f44; int i48; short h4C, h4E;
} TrackerState;

typedef struct {
    int i0;
    short h4, h6;
    float f8, fC;
    int i10;
} PlaneState;

typedef struct {
    float pos[4]; short h10, h12, h14, h16; char pad18[8];
    OrientationState orientation; CameraSettings camera; MovementState movement;
    RotationState rotation; char pad1E8[8]; TrackerState tracker; PlaneState plane;
} FollowState;

typedef struct {
    float basis[12], pos[4], previous[4]; char pad50[0x20]; FollowState *state;
    char pad74[9]; unsigned char handoff; short transition;
} CameraOwner;

#endif
