#include "common.h"
#include "structs/moby_blocks.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/hero.h"
/* func_L07_00323038 in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -g). */
#include "structs/moby.h"
#include "structs/vector.h"
extern void coll_find_ground_below_object(void *, void *, float);
extern int math_solve_quadratic(float *, float *, float, float, float);
extern int g_frame_l07_counter __attribute__((sda));

/* Tunes the speed of an object's jump so it lands at the right place. Returns 1 once the jump has ended. */
int hero_adjust_jump_speed_to_target(Moby *object, float lower, float target, float upper)
{
    float roots[2];
    MoveController *control = (char *)moby_get_vars_word_18((unsigned int)object);
    float current;
    if (!control)
        return 0;
    control->last_frame = g_frame_l07_counter;
    if (!(control->flags & 0x10))
        moby_start_effect_from_entry((int)object, fast_arc_tan(control->velocity[0], control->velocity[1]));
    coll_find_ground_below_object(object, control, 64.0f);
    current = moby_get_anim_value((char *)object);
    if (object->seq == object->next_seq && lower <= current && current <= upper) {
        float remaining;
        control->velocity[2] -= control->gravity;
        hero_set_control_motion_and_step((char *)object, control->velocity);
        remaining = control->velocity[2];
        if (remaining > 0.0f) {
            float frames = remaining / control->gravity;
            float change = target - current;
            change += change;
            change /= frames;
            object->anim_speed = change;
        } else if (object->position[2] > control->ground_height) {
            float gravity = control->gravity * -0.5f;
            int count = math_solve_quadratic(roots, roots + 1, gravity,
                        remaining - gravity,
                        object->position[2] - control->ground_height);
            float change;
            remaining = 600.0f;
            if (count > 0 && roots[0] > 0.0f && roots[0] < 60.0f)
                remaining = roots[0];
            change = upper - current;
            change += change;
            change /= remaining;
            object->anim_speed = change;
        } else {
            object->position[2] = control->ground_height;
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
        VecQuad *motion = (VecQuad *)(control->velocity);
        object->position[2] = control->ground_height;
        qzero(motion);
        return 1;
    }
    return 0;
}
