#include "common.h"
#include "game/moby.h"

#include "pvars/attached_effect.h"
#include "structs/moby.h"

extern void moby_init_controller_params_pal();
extern void moby_update_sway_pal(char *a0, char *a1, s32 a2);

/* Starts an effect attached to the object and keeps it following the object each frame. */
void attached_effect_update_pal(Moby *moby)
{
    AttachedEffectVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        vars->unk_05C |= 1;
        moby_init_controller_params_pal(moby, &vars->sway, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby_update_sway_pal(moby, &vars->sway, 0);
        break;
    }
}
