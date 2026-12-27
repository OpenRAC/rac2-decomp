#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "pvars/thrown_object.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

extern u8 *moby_create_effect_at_position(void *a0, s32 a1);
extern void STUB_printf(void *a0);
extern u8 g_spinning_object_data[];

/* Creates a new object (moby class 3704) at a position with a start velocity and a random spin; returns it, or 0 if its first setup step fails. */
s32 moby_spawn_spinning_object_pal(void *owner, void *start_pos, void *start_vel, f32 turn_speed, f32 move_speed)
{
    Moby *moby;
    u8 *position;
    ThrownObjectVars *state;
    f32 angle;
    s32 handle;

    moby = (u8 *)CreateMoby(MOBY_CLASS_THROWN_OBJECT);
    if (moby != 0) {
        state = moby->pvars;
        position = moby->position;
        moby->update_dist = 0x40;
        moby->command = 0;
        moby->behavior = 0;
        moby->state = 0;
        state->owner = owner;
        vec_copy(position, start_pos);
        vec_copy(state->velocity, start_vel);
        state->spin = turn_speed * PAL_SPEED(0.00029088825f);
        state->gravity = move_speed * PAL_ACCEL(0.00027777778f);
        angle = math_random_angle();
        moby->rot[0] = angle;
        angle = math_random_angle();
        moby->rot[1] = angle;
        angle = math_random_angle();
        moby->rot[2] = angle;
        handle = moby_create_effect_at_position(position, 0);
        *(u32 *)&state->mount = handle;
        if (handle == 0) {
            STUB_printf(g_spinning_object_data);
            DeleteMoby(moby);
            moby = 0;
        }
    }
    return (s32)moby;
}
