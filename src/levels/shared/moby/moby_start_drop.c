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

/* Starts the object falling; when not quiet it first lifts the object a little and gives it a downward push. */
void moby_start_drop(Moby *self, s32 quiet) {
    L03Vars9C38 *vars = self->pvars;

    if (self->state != 2) {
        self->flags = (self->flags & 0xFFBE) | 0x1000;
        self->collision = ((s32 *)self->pclass)[4];
        moby_set_state(self, 2, -1);
        qcopy(self->position, vars);
        vars->drop = 0;
        if (quiet == 0) {
            self->position[2] = self->position[2] + 10.0f;
            math_step_value_toward_target(&self->position[2], &vars->drop, vars->height, 1.0f,
                          g_slim_ship_turn_rate * 0.00027777778f, g_slim_ship_accel * 0.016666668f);
        }
    }
    self->flags |= 0x400;
    moby_update_ground_check(self);
    vars->state = 4;
}
