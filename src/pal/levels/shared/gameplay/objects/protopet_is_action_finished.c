#include "common.h"

#include "structs/moby.h"
#include "pvars/protopet.h"


/* Tells if the object has run out of time or steps. */
int protopet_is_action_finished_pal(Moby *moby) {
    int result;
    ProtopetVars *vars;

    result = 0;
    vars = moby->pvars;
    if (((unsigned short) moby->state_time >= 0xC9) || (vars->bite_count >= vars->hops_left)) {
        result = 1;
    }
    return result;
}
