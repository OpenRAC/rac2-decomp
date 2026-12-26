#include "common.h"
#include "structs/moby.h"
#include "pvars/security_robot.h"

extern float fast_arc_tan(float f12, float f13);
extern float math_random_float_range(float f12, float f13);
extern float FastCos(float f12);
extern float FastSin(float f12);

/* Picks a spot near a point for the robot to walk to, a little off to one side of the line between them. */
void security_robot_pick_wander_point(Moby *object, char *point)
{
    SecurityRobotVars *state = object->pvars;

    if (state->active != 0) {
        float dx = object->position[0] - *(float *)(point + 0x0);
        float dy = object->position[1] - *(float *)(point + 0x4);
        float base = fast_arc_tan(dx, dy) + math_random_float_range(-0.17453295f, 0.17453295f);
        float scale = 15.0f;
        float height_jitter;

        qcopy(state->unk_330, point);
        state->unk_330[0] += FastCos(base) * scale;
        state->unk_330[1] += FastSin(base) * scale;
        height_jitter = math_random_float_range(-4.0f, 4.0f);
        state->unk_330[2] = object->position[2] + height_jitter;
    } else {
        float dx = object->position[0] - *(float *)(point + 0x0);
        float dy = object->position[1] - *(float *)(point + 0x4);
        float base = fast_arc_tan(dx, dy) + math_random_float_range(-0.78539825f, 0.78539825f);
        float scale = math_random_float_range(-2.0f, 2.0f) + 8.0f;

        qcopy(state->unk_330, point);
        state->unk_330[0] += scale * FastCos(base);
        scale = scale * FastSin(base);
        state->unk_330[1] += scale;
    }
}
