#include "names.h"
/* func_L07_00323038 in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -g). */
#include "common.h"
#include "structs/moby.h"
typedef int Quad __attribute__((mode(TI)));
extern void *moby_get_vars_word_18(unsigned int);
extern float fast_arc_tan(float, float);
extern int moby_start_effect_from_entry(int, float);
extern void coll_find_ground_below_object(void *, void *, float);
extern float moby_get_anim_value(char *);
extern int hero_set_control_motion_and_step(char *, void *);
extern int math_solve_quadratic(float *, float *, float, float, float);
extern int g_frame_l07_counter __attribute__((sda));

/* Tunes the speed of an object's jump so it lands at the right place. Returns 1 once the jump has ended. */
int hero_adjust_jump_speed_to_target(Moby *object, float lower, float target, float upper)
{
    float roots[2];
    char *control = (char *)moby_get_vars_word_18((unsigned int)object);
    float current;
    if (!control)
        return 0;
    *(int *)(control + 0xbc) = g_frame_l07_counter;
    if (!(*(int *)(control + 0x38) & 0x10))
        moby_start_effect_from_entry((int)object, fast_arc_tan(*(float *)(control + 0xa0), *(float *)(control + 0xa4)));
    coll_find_ground_below_object(object, control, 64.0f);
    current = moby_get_anim_value((char *)object);
    if (object->seq == object->next_seq && lower <= current && current <= upper) {
        float remaining;
        *(float *)(control + 0xa8) -= *(float *)(control + 0x2c);
        hero_set_control_motion_and_step((char *)object, control + 0xa0);
        remaining = *(float *)(control + 0xa8);
        if (remaining > 0.0f) {
            float frames = remaining / *(float *)(control + 0x2c);
            float change = target - current;
            change += change;
            change /= frames;
            object->anim_speed = change;
        } else if (object->position[2] > *(float *)(control + 0x90)) {
            float gravity = *(float *)(control + 0x2c) * -0.5f;
            int count = math_solve_quadratic(roots, roots + 1, gravity,
                        remaining - gravity,
                        object->position[2] - *(float *)(control + 0x90));
            float change;
            remaining = 600.0f;
            if (count > 0 && roots[0] > 0.0f && roots[0] < 60.0f)
                remaining = roots[0];
            change = upper - current;
            change += change;
            change /= remaining;
            object->anim_speed = change;
        } else {
            object->position[2] = *(float *)(control + 0x90);
            object->anim_speed = 1.0f;
        }
        if (object->anim_speed > 5.0f)
            object->anim_speed = 5.0f;
        else if (object->anim_speed < 0.0f)
            object->anim_speed = 0.0f;
    } else {
        object->anim_speed = 1.0f;
    }
    if (object->anim_flags & MOBY_ANIM_ENDED) {
        Quad *motion = (Quad *)(control + 0xa0);
        object->position[2] = *(float *)(control + 0x90);
        qzero(motion);
        return 1;
    }
    return 0;
}
