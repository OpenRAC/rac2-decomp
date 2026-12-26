#include "common.h"
#include "structs/moby.h"

extern void moby_set_state(u8 *, s32, s32);
extern f32 math_step_value_toward_target(void *, void *, f32, f32, f32, f32);
extern f32 ApproachValue(f32 *, f32, f32);
extern s32 fast_dec_word_timer(void *);
extern f32 g_slim_ship_speed __attribute__((sda));
extern f32 g_slim_ship_turn_rate __attribute__((sda));
extern f32 g_slim_ship_accel __attribute__((sda));

/* Moves the Slim Cognito ship up and down: it rises to a set height, then slowly settles back down. */
void slim_cognito_ship_update(Moby *object)
{
    u8 *vars = object->pvars;
    switch (object->state) {
    case 0:
        qcopy(vars, object->position);
        moby_set_state(object, 1, -1);
        object->collision = 0;
        object->flags = (object->flags | 0x41) & 0xEFFF;
        break;
    case 2:
        math_step_value_toward_target(&object->position[2], vars + 0x10, *(f32 *)(vars + 8), 0.0f,
                     g_slim_ship_turn_rate * 0.00027777778450399637f,
                     g_slim_ship_accel * 0.01666666753590107f);
        if (object->position[2] <= *(f32 *)(vars + 8)) {
            *(f32 *)(vars + 0x10) = 0.0f;
            if (fast_dec_word_timer(vars + 0x14) != 0)
                moby_set_state(object, 3, -1);
        }
        break;
    case 3:
        ApproachValue((f32 *)(vars + 0x10),
                     g_slim_ship_accel * 0.01666666753590107f,
                     g_slim_ship_speed * 0.00027777778450399637f);
        object->position[2] += *(f32 *)(vars + 0x10);
        if (object->in_view == 0) {
            object->collision = 0;
            object->flags = (object->flags | 0x41) & 0xEFFF;
            moby_set_state(object, 1, -1);
        }
        break;
    }
}
