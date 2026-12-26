#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern s32 func_31D1D8(s32 size);
extern f32 func_3279B8(void);
extern s32 func_3AE870(void *a0, s32 a1);
extern void func_2B71F0(void *a0);
extern void func_31D540(void *a0);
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

    moby = (u8 *)func_31D1D8(0xE78 /* moby class 3704 */);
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
        spin = func_3279B8();
        moby->rot[0] = spin;
        spin = func_3279B8();
        moby->rot[1] = spin;
        spin = func_3279B8();
        moby->rot[2] = spin;
        result = func_3AE870(position, 0);
        *(u32 *)(vars + 0x1C) = result;
        if (result == 0) {
            func_2B71F0(g_spinning_object_data);
            func_31D540(moby);
            moby = 0;
        }
    }
    return (s32)moby;
}
