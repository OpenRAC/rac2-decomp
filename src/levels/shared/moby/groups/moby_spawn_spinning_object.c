#include "common.h"
#include "pvars/thrown_object.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

extern void *moby_create_effect_at_position(void *a0, s32 a1);
extern void STUB_printf(void *a0);
extern u8 g_spinning_object_data[];


/* Creates a new object (moby class 3704) at a position with a start velocity and a random spin;
   returns it, or 0 if its first setup step fails. */
s32 moby_spawn_spinning_object(void *owner, void *start_pos, void *start_vel, f32 turn_speed, f32 move_speed)
{
    Moby *moby;
    u8 *position;
    ThrownObjectVars *vars;
    f32 spin;
    s32 result;

    moby = (u8 *)CreateMoby(MOBY_CLASS_THROWN_OBJECT);
    if (moby != 0) {
        vars = moby->pvars;
        position = moby->position;
        moby->update_dist = 0x40;
        moby->command = 0;
        moby->behavior = 0;
        moby->state = 0;
        vars->owner = (u32)owner;
        vec_copy(position, start_pos);
        vec_copy(vars, start_vel);
        vars->spin = turn_speed * 0.00029088825f;
        vars->gravity = move_speed * 0.00027777778f;
        spin = math_random_angle();
        moby->rot[0] = spin;
        spin = math_random_angle();
        moby->rot[1] = spin;
        spin = math_random_angle();
        moby->rot[2] = spin;
        result = moby_create_effect_at_position(position, 0);
        vars->mount = result;
        if (result == 0) {
            STUB_printf(g_spinning_object_data);
            DeleteMoby(moby);
            moby = 0;
        }
    }
    return (s32)moby;
}
