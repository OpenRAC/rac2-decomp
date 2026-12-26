#include "common.h"
#include "pvars/looping_effect.h"
#include "structs/moby.h"

typedef struct {
    int a;
    float b;
    int c;
    int d;
} Quad;

extern void moby_init_controller_params(char *, char *, char *, char *, char *, char *, char *, char *,
                          char *, char *, char *);
extern void moby_set_state(char *, int, int);
extern void moby_update_sway(char *, char *, int);

/* Per-frame update for a moby that starts a looping effect when it spawns and then keeps it running. */
void looping_effect_update(char *moby) {
    Moby *obj = moby;
    LoopingEffectVars *vars = obj->pvars;
    Quad params;

    switch (obj->state) {
    case 0:
        qzero_nc(&params);
        if (vars->strength != 0)
            params.b = (float)vars->strength * 1.7f;
        moby_init_controller_params(obj, &vars->sway, (char *)&params, 0, 0, 0, 0, 0, 0, 0, 0);
        if (vars->strength != 0) {
            vars->sway.scale[1] = 0;
            vars->sway.amplitude[1] = 0;
            vars->sway.scale[2] = 0;
        }
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        moby_update_sway(obj, &vars->sway, 0);
        break;
    }
}
