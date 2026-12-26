#include "common.h"
#include "structs/moby.h"
#include "pvars/joba_flamethrower_robot.h"

typedef int TI128 __attribute__((mode(TI)));

extern float fast_arc_tan(float f12, float f13);
extern float math_random_float_range(float f12, float f13);
extern float FastCos(float f12);
extern float FastSin(float f12);

/* Picks a spot near a point for the flamethrower robot to walk to, a little off to one side of the line between them. */
void flamethrower_robot_pick_wander_point(Moby *object, TI128 *point)
{
    JobaFlamethrowerRobotVars *state = object->pvars;
    float dx, dy;
    if (state->active != 0) {
        float angle, scale;
        dx = object->position[0] - *(float *)point;
        dy = object->position[1] - *(float *)((char *)point + 4);
        angle = fast_arc_tan(dx, dy) + math_random_float_range(-0.78539825f, 0.78539825f);
        scale = 15.0f;
        qcopy(state->unk_2A0, point);
        state->unk_2A0[0] += FastCos(angle) * scale;
        state->unk_2A0[1] += FastSin(angle) * scale;
        state->unk_2A0[2] = math_random_float_range(0.0f, 4.0f) + 466.0f;
    } else {
        float angle, k;
        dx = object->position[0] - *(float *)point;
        dy = object->position[1] - *(float *)((char *)point + 4);
        angle = fast_arc_tan(dx, dy);
        angle += math_random_float_range(-0.78539825f, 0.78539825f);
        k = math_random_float_range(-2.0f, 2.0f);
        k += 8.0f;
        qcopy(state->unk_2A0, point);
        state->unk_2A0[0] = state->unk_2A0[0] + k * FastCos(angle);
        k *= FastSin(angle);
        state->unk_2A0[1] += k;
    }
}
