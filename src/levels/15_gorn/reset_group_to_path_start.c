#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/flight_motion.h"
#include "globals/gorn_slot_entry.h"
#include "pvars/gorn_ship.h"

/* The grouped 16-byte transfer. As an inline its address argument is built in the parameter's own
   register, so a later use of the same record computes its address again, as retail does. */
static __inline__ void GornCopyQuad(void *dst, void *src) {
    vec_copy(dst, src);
}

typedef struct GornPathPoint {
    float position[3];
    float action;
} GornPathPoint;

typedef struct GornPath {
    int count;
    int pad[3];
    GornPathPoint points[1];
} GornPath;

extern GornSlotEntry g_gorn_slot_table[];
extern u16 *g_moby_group_lists_l15[];
extern int g_paths_l15[];
extern Moby *g_moby_pool_start_l15[] __attribute__((sda));

/* Clears the arena's 128 records of 0x60 bytes, then walks the entry's two-byte id list and puts
   every object back at its saved position, on the first point of its path. */
void ResetGroupToPathStart(Moby *self) {
    GornSlotEntry *slots;
    int i;
    u16 *list;
    u16 *entry;
    int id;
    GornShipVars *state;
    FlightMotion *owner;
    GornPath *path;
    u8 *velocity;

    slots = g_gorn_slot_table;
    for (i = 0; i < 128; i++) {
        slots[i].active = 0;
    }
    list = g_moby_group_lists_l15[self->group];
    if (list == 0)
        return;
    entry = list;
    do {
        id = *entry & 0x7FFF;
        state = g_moby_pool_start_l15[0][id].pvars;
        owner = moby_get_flight_motion(&g_moby_pool_start_l15[0][id]);
        g_moby_pool_start_l15[0][id].parts_left = 0x3F;
        GornCopyQuad(g_moby_pool_start_l15[0][id].position, state->last_position);
        set_identity_rotation_rows(((float *)g_moby_pool_start_l15[0][id].rot_rows[0]));
        *(int *)&state->fall_speed = 0;
        vec_clear_128(state->angles);
        self->alpha = 0x7F;
        self->flags &= ~MOBY_SEE_THROUGH;
        g_moby_pool_start_l15[0][id].state = 1;
        path = (GornPath *)g_paths_l15[state->path];
        state->route_index = 1;
        GornCopyQuad(g_moby_pool_start_l15[0][id].position, path->points);
        g_moby_pool_start_l15[0][id].position[3] = 0;
        follower_set_state(&g_moby_pool_start_l15[0][id], 2);
        velocity = owner->velocity;
        follower_set_push_vector(&g_moby_pool_start_l15[0][id], &path->points[(state->route_index)++]);
        FastVecSub(velocity, owner->goal, g_moby_pool_start_l15[0][id].position);
        vec_scale_to_length(velocity, velocity, PER_SEC(1));
        owner->state_timer = 2000000;
        state->fire_delay = 0;
        state->shot_index = math_random_int_below(2);
    } while (*(short *)entry++ >= 0);
}
