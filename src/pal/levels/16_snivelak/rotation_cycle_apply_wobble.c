#include "common.h"
#include "pvars/rotation_cycle.h"
#include "structs/moby.h"
#include "game/moby.h"

extern f32 g_subobject_spin_param __attribute__((sda));
extern f32 g_subobject_angle_scale __attribute__((sda));

/* submits the sub-object at 0x68 with the level's angle scale */
void rotation_cycle_apply_wobble_pal(char *moby) {
    Moby *obj = moby;
    RotationCycleVars *vars = obj->pvars;

    moby_bob(obj, &vars->angle, vars, g_subobject_spin_param, g_subobject_angle_scale * 0.0003490659f, -1.0f);
}
