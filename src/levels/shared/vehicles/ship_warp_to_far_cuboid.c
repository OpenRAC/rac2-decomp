#include "common.h"
#include "structs/ship_flight.h"
#include "pvars/hero_ship.h"
#include "structs/camera.h"
#include "structs/cuboid.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/vehicles.h"

extern CameraDef *g_camera_defs_l05 MACRO_ADDR;
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;
extern Cuboid *g_cuboids_l05 MACRO_ADDR;
extern char g_ship_saved_position[] MACRO_ADDR;

/* Picks the best-scoring of the entity's nine slots (or the runner-up on a random draw), copies
   its transform to the object and to the entity, and resets the object. */
/* Puts the ship back at the best of nine saved spots, or sometimes the second best, and clears its state. */
void ship_warp_to_far_cuboid(Camera *obj)
{
    ShipCameraInfo *entry = g_camera_defs_l05[obj->def_index].info;
    Moby *self = &g_moby_pool_start_l05[entry->ship_moby];
    HeroShipVars *state = self->pvars;
    s32 best = -1;
    s32 second = -1;
    float next = 0.0f;
    float top = 0.0f;
    s32 i;
    s32 pick;
    Cuboid *rec;

    for (i = 0; i < 9; i++) {
        s32 *slot = &state->respawn_cuboids[i];
        if (*slot >= 0) {
            float score = fast_vec_dist(self->position, g_cuboids_l05[*slot].position);
            if (top < score) {
                next = top;
                second = best;
                top = score;
                best = *slot;
            } else if (next < score) {
                second = *slot;
                next = score;
            }
        }
    }
    pick = best;
    if (math_random_int_below(2) != 0)
        pick = second >= 0 ? second : pick;
    rec = &g_cuboids_l05[pick];
    qcopy(obj->pos, rec->position);
    qcopy(g_ship_saved_position, obj->pos);
    qcopy(self->position, obj->pos);
    vec_scale_to_length(obj, rec, 1.0f);
    vec_scale_to_length(obj->basis[1], rec->axes[1], 1.0f);
    vec_scale_to_length(obj->basis[2], rec->axes[2], 1.0f);
    qzero(((ShipCamState *)obj->state_buf)->steering.angles);
    ship_place_moby(obj);
    ship_restore_settings();
}
