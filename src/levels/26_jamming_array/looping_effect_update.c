#include "common.h"
#include "game/moby.h"

#include "pvars/looping_effect.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef struct {
    int a;
    float b;
    int c;
    int d;
} Quad;
extern void moby_init_controller_params(char *, char *, char *, char *, char *, char *, char *, char *,
                          char *, char *, char *);
extern void moby_update_sway(char *, char *, int);


void looping_effect_update(char *moby_arg) {
    Moby *moby = moby_arg;
    LoopingEffectVars *vars = moby->pvars;
    Quad params;

    switch (moby->state) {
    case 0:
        qzero_nc(&params);
        if (vars->strength != 0)
            params.b = (float)vars->strength * 1.7f;
        moby_init_controller_params(moby, &vars->sway, (char *)&params, 0, 0, 0, 0, 0, 0, 0, 0);
        if (vars->strength != 0) {
            vars->sway.scale[1] = 0;
            vars->sway.amplitude[1] = 0;
            vars->sway.scale[2] = 0;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby_update_sway(moby, &vars->sway, 0);
        break;
    }
}

