#include "common.h"
#include "units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
/* -frac2-qcopy for the 128-bit position copy into +0x710.
 * The field-store order is the source order sched1 needs: its register-weight
 * tie-break emits the stores that are a constant's last use first, so the
 * stores sharing a constant (0x11, 3, 6, 0.5, 0.1, 1/240, 0.4) come first here.
 * The tail is one call with the type, or 1 when there is no type
 * (type 3 needs i730 set).
 */
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/levels/actor_init.h"


/* Sets the actor's speeds, sizes and hit settings on its first frame, then starts its first animation state. */
void actor_init(Moby *self)
{
    State *s = self->pvars;
    short start_state;

    s->b70 = 8;
    s->iA8 = 4;
    s->f80 = PER_SEC(4);
    s->b71 = 0x11;
    s->f7C = PER_SEC(6);
    s->f84 = PER_SEC_SQ(15);
    s->f90 = 0.5f;
    s->f94 = 0.5f;
    s->f9C = 0.4f;
    s->bCC = 3;
    s->bCD = 6;
    s->bCE = 3;
    s->b76 = 0x12;
    s->f88 = PER_SEC_SQ(30);
    s->f20 = 16.0f;
    s->b72 = 0x11;
    s->b77 = 0x13;
    s->f8C = PER_SEC_SQ(15);
    s->bCF = 6;
    s->bD2 = 0xD;
    s->bD3 = 0x1A;
    s->h24 = 0x10;
    s->b28 = 3;
    self->update_dist = 0xC8;
    self->draw_dist = 0xC8;
    s->f144 = 0.25f;
    s->f110 = 0.4f;
    s->f114 = 0.5f;
    s->f118 = 0.5f;
    s->f11C = 0.5f;
    s->f140 = DEG_PER_SEC(900);
    s->f13C = PER_SEC_SQ(20);
    s->i14C = -1;
    s->f120 = 3.14159f;
    moby_set_controller_speed_limits(self, 0.0033333334f, PER_SEC(6),
                DEG(0.2f), PER_SEC(DEG(720)));

    s->f740 = s->f740 * DEG(1);
    s->p158 = s->area680;
    s->p15C = s->area600;
    if (s->i738 != -1)
        s->i14C = s->i738;
    s->i750 = path_build_route_nodes(self, s->i73C, s->area200, 0x20);
    s->h77C = math_random_int_below(2);

    s->vec710 = *(VecQuad *)self->position;

    start_state = s->h774;
    if (start_state > 0 && (start_state != 3 || s->i730 != -1))
        moby_set_state(self, start_state, 1);
    else
        moby_set_state(self, 1, 1);
}
