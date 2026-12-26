#include "common.h"
#include "structs/moby.h"
#include "pvars/mothership.h"
#include "structs/vector.h"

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

/* Turns the boss gun joint toward its target. (PAL: 50 Hz timings) */
void boss_turn_gun_toward_target_pal(Moby *boss) {
    MothershipVars *state = boss->pvars;
    float joint_matrix[16];
    float target_point[4];
    float target_dir[4];
    float gun_axis[4];
    float target_matrix[16];
    float turn_axis[4];
    float state_axis[4];
    float turn_speed;

    moby_transform_joint_point(boss, 0x22, (char *)joint_matrix);
    if (state->was_active != 0) {
        if (state->joint22_part.attached == 0)
            AttachManipulator(boss, 0x22, &state->joint22_part);
        build_axis_rotation_quaternion(state->joint22_part.quat, 2, state->gun_turn);
        state->gun_turn = fast_subtract_rotations(state->gun_turn, g_gun_turn_speed_degrees * 0.0003490659f);
    } else if (state->hatch_index != -1) {
        FastVecSub((char *)target_dir, state->aim_end, state->aim_start);
        vec_scale_to_length((char *)target_dir, (char *)target_dir, 10.0f);
        FastVecAdd((char *)target_point, (char *)target_dir, boss->position);
        mothership_project_point_onto_surface((char *)target_point, 0.0f);
        FastVecSub((char *)target_dir, (char *)target_point, state->aim_start);
        vec_scale_to_length((char *)target_dir, (char *)target_dir, 1.0f);
        moby_transform_joint_point(boss, state->hatch_index + 1, (char *)target_matrix);
        *(VecQuad *)gun_axis = *(VecQuad *)(target_matrix + 4);
        if (FastVecDot((char *)gun_axis, (char *)target_dir) < 0.95f) {
            FastVecCross((char *)turn_axis, (char *)gun_axis, (char *)target_dir);
            vec_scale_to_length((char *)state_axis, state->up, 1.0f);
            if (0.0f < FastVecDot((char *)turn_axis, (char *)state_axis))
                turn_speed = g_gun_turn_speed_degrees;
            else
                turn_speed = -g_gun_turn_speed_degrees;
            if (state->joint22_part.attached == 0)
                AttachManipulator(boss, 0x22, &state->joint22_part);
            build_axis_rotation_quaternion(state->joint22_part.quat, 2, state->gun_turn);
            state->gun_turn = fast_subtract_rotations(state->gun_turn, -(turn_speed * 0.0003490659f));
        }
    }
}
