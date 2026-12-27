typedef unsigned long long u64;
#include "include_asm.h"
#include "names.h"

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct {
    unsigned char reserved_00[0x18];
    unsigned char enabled;
    unsigned char count;
    unsigned char kind;
    unsigned char reserved_1b[0x65];
    unsigned char payload[1];
} SDataCallDispatchContext;


extern int g_spherical_world;

extern void part_spawn_sparks_around_moby(void *owner, void *payload, int count);

extern int moby_update_ground_motion(void *owner, SDataCallDispatchContext *context);

extern int moby_update_positional_gravity_motion(void *owner, SDataCallDispatchContext *context);

/* Runs the stored action for an object depending on its kind, and switches the action off when it reports it is done. */
u64 moby_dispatch_action_by_kind(void *owner, SDataCallDispatchContext *context)
{
    u64 result = 0;
    if (context->enabled == 1 && context->count != 0)
        part_spawn_sparks_around_moby(owner, context->payload, context->count);
    switch (context->kind) {
    case 0:
    case 1:
    case 2:
        if (g_spherical_world == 0)
            result = moby_update_ground_motion(owner, context);
        else
            result = moby_update_positional_gravity_motion(owner, context);
        break;
    default:
        break;
    }
    if ((result & 2) != 0) context->enabled = 0;
    return result;
}
