#include "common.h"
#include "pvars/vehicle_handle.h"
#include "structs/moby.h"

extern void func_002A0F48(u8 *p);

/* Places the object at the position and rotation stored in its private data. */
void moby_place_at_stored_transform(Moby *moby) {
    VehicleHandleVars *vars = moby->pvars;
    qcopy(moby->position, vars);
    qcopy(moby->rot, vars->turn_speed);
    func_002A0F48(moby);
}
