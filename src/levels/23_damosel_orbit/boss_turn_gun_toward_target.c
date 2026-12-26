#include "common.h"
#include "pvars/mothership.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_L23_0041B6D8 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */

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
    MothershipVars *state = moby->pvars;
    float gunMatrix[16];
    float aimPoint[4];
    float aimDir[4];
    float jointDir[4];
    float jointMatrix[16];
    float turnAxis[4];
    float upDir[4];
    float turnSpeed;

    moby_transform_joint_point(moby, 0x22, (char *)gunMatrix);
    if (state->was_active != 0) {
        if (state->joint22_part.attached == 0)
            AttachManipulator(moby, 0x22, &state->joint22_part);
        build_axis_rotation_quaternion(state->joint22_part.quat, 2, state->gun_turn);
        state->gun_turn = fast_subtract_rotations(state->gun_turn, g_gun_turn_speed_degrees * 0.00029088825f);
    } else if (state->hatch_index != -1) {
        FastVecSub((char *)aimDir, state->aim_end, state->aim_start);
        vec_scale_to_length((char *)aimDir, (char *)aimDir, 10.0f);
        FastVecAdd((char *)aimPoint, (char *)aimDir, moby->position);
        mothership_project_point_onto_surface((char *)aimPoint, 0.0f);
        FastVecSub((char *)aimDir, (char *)aimPoint, state->aim_start);
        vec_scale_to_length((char *)aimDir, (char *)aimDir, 1.0f);
        moby_transform_joint_point(moby, state->hatch_index + 1, (char *)jointMatrix);
        *(VecQuad *)jointDir = *(VecQuad *)(jointMatrix + 4);
        if (FastVecDot((char *)jointDir, (char *)aimDir) < 0.95f) {
            FastVecCross((char *)turnAxis, (char *)jointDir, (char *)aimDir);
            vec_scale_to_length((char *)upDir, state->up, 1.0f);
            if (0.0f < FastVecDot((char *)turnAxis, (char *)upDir))
                turnSpeed = g_gun_turn_speed_degrees;
            else
                turnSpeed = -g_gun_turn_speed_degrees;
            if (state->joint22_part.attached == 0)
                AttachManipulator(moby, 0x22, &state->joint22_part);
            build_axis_rotation_quaternion(state->joint22_part.quat, 2, state->gun_turn);
            state->gun_turn = fast_subtract_rotations(state->gun_turn, -(turnSpeed * 0.00029088825f));
        }
    }
}
