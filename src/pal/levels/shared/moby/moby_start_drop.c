#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef struct {
    u8 q[8];
    f32 height;
    u8 pad0C[4];
    s32 drop;
    s32 state;
} L03Vars9C38;
extern f32 g_slim_ship_turn_rate __attribute__((sda));
extern f32 g_slim_ship_accel __attribute__((sda));
extern void moby_set_state(void *, int, int);
extern void moby_update_ground_check(void *);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);

/* Starts the object falling; when not quiet it first lifts the object a little and gives it a downward push (PAL: 50 Hz rates). */
void moby_start_drop_pal(Moby *moby, s32 quiet) {
    L03Vars9C38 *vars = moby->pvars;

    if (moby->state != 2) {
        moby->flags = (moby->flags & 0xFFBE) | 0x1000;
        moby->collision = ((s32 *)moby->pclass)[4];
        moby_set_state(moby, 2, -1);
        qcopy(moby->position, vars);
        vars->drop = 0;
        if (quiet == 0) {
            moby->position[2] = moby->position[2] + 10.0f;
            math_step_value_toward_target(&moby->position[2], &vars->drop, vars->height, 1.0f,
                          g_slim_ship_turn_rate * 0.00040000002f, g_slim_ship_accel * 0.020000001f);
        }
    }
    moby->flags |= 0x400;
    moby_update_ground_check(moby);
    vars->state = 4;
}
