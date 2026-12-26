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
        if (vars->unk_120 != 0)
            params.b = (float)vars->unk_120 * 1.7f;
        moby_init_controller_params(obj, (char *)vars + 0x60, (char *)&params, 0, 0, 0, 0, 0, 0, 0, 0);
        if (vars->unk_120 != 0) {
            vars->unk_0D0 = 0;
            vars->unk_100 = 0;
            vars->unk_0D4 = 0;
        }
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        moby_update_sway(obj, (char *)vars + 0x60, 0);
        break;
    }
}
