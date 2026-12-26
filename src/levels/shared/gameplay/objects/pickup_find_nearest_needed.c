#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PickupFindVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
} PickupFindVars;

typedef int Quadword __attribute__((mode(TI)));
typedef struct Ctl { int f0, f4, f8, fC; } Ctl;
extern int g_space_ship_max_health[] MACRO_ADDR;
extern Ctl *g_space_ship_pickup_slots[] MACRO_ADDR;
extern char *g_pickup_slot_table[3][60];
extern float g_planet_radius __attribute__((sda));
extern float fast_vec_dist(void *, void *);
extern float gravity_get_center_distance(void *);

/* Looks for the nearest spawned pickup that the ship needs and is close enough. Copies its position to the output and returns 1 if found. */
int pickup_find_nearest_needed(Moby *obj, Quadword *out) {
    int count = g_space_ship_max_health[0];
    Ctl *ctl = g_space_ship_pickup_slots[0];
    int flags = 0, found = 0, i, bit;
    float best;
    PickupFindVars *state = obj->pvars;
    if (ctl->f8 <= 2) flags |= 2;
    if (ctl->fC <= 0) flags |= 2;
    if (state->unk_20 < (float)(count - count / 6)) flags |= 1;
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
