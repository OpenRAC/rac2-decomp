#include "common.h"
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
    u8 *vars;
    f32 spin;
    s32 result;

    moby = (u8 *)CreateMoby(0xE78 /* moby class 3704 */);
    if (moby != 0) {
        vars = moby->pvars;
        position = moby->position;
        moby->update_dist = 0x40;
        moby->command = 0;
        moby->behavior = 0;
        moby->state = 0;
        *(u32 *)(vars + 0x18) = (u32)owner;
        *(VecQuad *)position = *(VecQuad *)start_pos;
        *(VecQuad *)vars = *(VecQuad *)start_vel;
        *(f32 *)(vars + 0x14) = turn_speed * 0.0002908882452175021f;
        *(f32 *)(vars + 0x10) = move_speed * 0.00027777778450399637f;
        spin = math_random_angle();
        moby->rot[0] = spin;
        spin = math_random_angle();
        moby->rot[1] = spin;
        spin = math_random_angle();
        moby->rot[2] = spin;
        result = moby_create_effect_at_position(position, 0);
        *(u32 *)(vars + 0x1C) = result;
        if (result == 0) {
            STUB_printf(g_spinning_object_data);
            DeleteMoby(moby);
            moby = 0;
        }
    }
    return (s32)moby;
}
