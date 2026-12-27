#include "common.h"
#include "structs/ship_flight.h"
#include "pvars/hero_ship.h"
#include "units.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "vector_math.h"


/* Works out where the ship is aiming from its lean and turn, and stores that aim point in the driven moby. */
void ship_update_aim_point(Camera *camera, Moby *moby)
{
    HeroShipVars *state = moby->pvars;
    ShipSteering *input = &((ShipCamState *)camera->state_buf)->steering;
    float point[4];
    float offset[4];

    state->aim_side = (input->angles[2]
                            / (input->limits[2] * DEG(1)))
                           * state->aim_side_scale;
    state->aim_up = (-input->angles[1]
                            / (input->limits[1] * DEG(1)))
                           * state->aim_up_scale;
    FastVecScale(point, camera, state->aim_distance);
    FastVecAdd(point, camera->pos, point);
    FastVecScale(offset, camera->basis[1], state->aim_side);
    FastVecAdd(point, point, offset);
    FastVecScale(offset, camera->basis[2], state->aim_up);
    FastVecAdd(state->aim_point, point, offset);
}
