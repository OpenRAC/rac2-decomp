#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/math.h"

typedef struct {
    u8 q[8];
    f32 height;
    u8 pad0C[4];
    s32 drop;
    s32 state;
} L03Vars9C38;


extern f32 g_slim_ship_turn_rate __attribute__((sda));
extern f32 g_slim_ship_accel __attribute__((sda));


/* Starts the object falling; when not quiet it first lifts the object a little and gives it a downward push. */
void moby_start_drop(Moby *self, s32 quiet) {
    L03Vars9C38 *vars = self->pvars;

    if (self->state != 2) {
        self->flags = (self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        self->collision = ((s32 *)self->pclass)[4];
        moby_set_state(self, 2, -1);
        qcopy(self->position, vars);
        vars->drop = 0;
        if (quiet == 0) {
            self->position[2] = self->position[2] + 10.0f;
            math_step_value_toward_target(&self->position[2], &vars->drop, vars->height, 1.0f,
                          g_slim_ship_turn_rate * PER_SEC_SQ(1), g_slim_ship_accel * PER_SEC(1));
        }
    }
    self->flags |= MOBY_HAS_SHADOW;
    moby_update_ground_check(self);
    vars->state = 4;
}
