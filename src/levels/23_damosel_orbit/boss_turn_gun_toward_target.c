#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselOrbitBossVars {
    /* 0x00 */ u8 pad_00[0x3E0];
    /* 0x3E0 */ f32 unk_3E0[4];
    /* 0x3F0 */ f32 unk_3F0[4];
    /* 0x400 */ u8 pad_400[0x10];
    /* 0x410 */ f32 unk_410[4];
    /* 0x420 */ u8 pad_420[0x11];
    /* 0x431 */ u8 unk_431;
    /* 0x432 */ u8 pad_432[0x13E];
    /* 0x570 */ f32 unk_570;
    /* 0x574 */ u8 pad_574[0x90];
    /* 0x604 */ s32 unk_604;
    /* 0x608 */ u8 pad_608[0x4];
    /* 0x60C */ s32 unk_60C;
} DamoselOrbitBossVars;

/* func_L23_0041B6D8 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */

typedef int TI128 __attribute__((mode(TI)));

extern float g_gun_turn_speed_degrees __attribute__((sda));

extern void moby_transform_joint_point(char *, int, char *);

extern void AttachManipulator(char *, int, char *);

extern void build_axis_rotation_quaternion(void *, int, float);

extern float fast_subtract_rotations(float, float);

extern void FastVecSub(char *, char *, char *);

extern void FastVecAdd(char *, char *, char *);

extern void vec_scale_to_length(char *, char *, float);

extern float FastVecDot(char *, char *);

extern void FastVecCross(char *, char *, char *);

extern void mothership_project_point_onto_surface(char *, float);

/* Turns the gun joint toward its target, or keeps it turning while a shot is active. */
void boss_turn_gun_toward_target(Moby *moby) {
    DamoselOrbitBossVars *state = moby->pvars;
    float gunMatrix[16];
    float aimPoint[4];
    float aimDir[4];
    float jointDir[4];
    float jointMatrix[16];
    float turnAxis[4];
    float upDir[4];
    float turnSpeed;

    moby_transform_joint_point(moby, 0x22, (char *)gunMatrix);
    if (state->unk_604 != 0) {
        if (state->unk_431 == 0)
            AttachManipulator(moby, 0x22, (char *)state + 0x430);
        build_axis_rotation_quaternion((char *)state + 0x440, 2, state->unk_570);
        state->unk_570 = fast_subtract_rotations(state->unk_570, g_gun_turn_speed_degrees * 0.00029088825f);
    } else if (state->unk_60C != -1) {
        FastVecSub((char *)aimDir, state->unk_3F0, state->unk_3E0);
        vec_scale_to_length((char *)aimDir, (char *)aimDir, 10.0f);
        FastVecAdd((char *)aimPoint, (char *)aimDir, moby->position);
        mothership_project_point_onto_surface((char *)aimPoint, 0.0f);
        FastVecSub((char *)aimDir, (char *)aimPoint, state->unk_3E0);
        vec_scale_to_length((char *)aimDir, (char *)aimDir, 1.0f);
        moby_transform_joint_point(moby, state->unk_60C + 1, (char *)jointMatrix);
        *(TI128 *)jointDir = *(TI128 *)(jointMatrix + 4);
        if (FastVecDot((char *)jointDir, (char *)aimDir) < 0.95f) {
            FastVecCross((char *)turnAxis, (char *)jointDir, (char *)aimDir);
            vec_scale_to_length((char *)upDir, state->unk_410, 1.0f);
            if (0.0f < FastVecDot((char *)turnAxis, (char *)upDir))
                turnSpeed = g_gun_turn_speed_degrees;
            else
                turnSpeed = -g_gun_turn_speed_degrees;
            if (state->unk_431 == 0)
                AttachManipulator(moby, 0x22, (char *)state + 0x430);
            build_axis_rotation_quaternion((char *)state + 0x440, 2, state->unk_570);
            state->unk_570 = fast_subtract_rotations(state->unk_570, -(turnSpeed * 0.00029088825f));
        }
    }
}
