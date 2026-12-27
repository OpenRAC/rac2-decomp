#include "common.h"
#include "structs/space_ship_ammo.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"

extern int g_space_ship_max_health[] MACRO_ADDR;
extern SpaceShipAmmo *g_space_ship_ammo[] MACRO_ADDR;
extern char *g_pickup_slot_table[3][60];
extern float g_planet_radius __attribute__((sda));

/* Looks for the nearest spawned pickup that the ship needs and is close enough. Copies its position to the output and returns 1 if found. */
int pickup_find_nearest_needed(Moby *obj, VecQuad *out) {
    int count = g_space_ship_max_health[0];
    SpaceShipAmmo *ammo = g_space_ship_ammo[0];
    int flags = 0, found = 0, i, bit;
    float best;
    SpaceShipVars *state = obj->pvars;
    if (ammo->ammo <= 2) flags |= 2;
    if (ammo->second_ammo <= 0) flags |= 2;
    if (state->info.health < (float)(count - count / 6)) flags |= 1;
    best = 30.0f;
    for (bit = 1, i = 0; i < 3; i++, bit <<= 1) {
        if (flags & bit) {
            int n;
            char **slot = g_pickup_slot_table[i];
            for (n = 49; n >= 0; n--, slot++) {
                if (*slot) {
                    float dist = fast_vec_dist(*slot + 0x10, obj->position);
                    if (dist < best && gravity_get_center_distance(*slot + 0x10) - g_planet_radius < 3.0f) {
                        qcopy_nc(out, *slot + 0x10);
                        best = dist;
                        found = 1;
                    }
                }
            }
        }
    }
    return found;
}
