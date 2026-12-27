#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"


#include "common.h"
#include "moby_classes.h"
#include "structs/vector.h"
typedef struct SpawnObject SpawnObject;
typedef struct { u8 unknown00[0x24]; float scale; } BlueprintPrefix;
typedef struct { VecQuad position; u8 *owner; int timer; } AttachedState;
/* Partial object view; all gaps and offsets are measured accesses, not a
 * complete allocation-size claim. */
struct SpawnObject {
    u8 unknown00[0x10];
    VecQuad position;
    u8 mode;
    u8 unknown21[3];
    BlueprintPrefix *blueprint;
    u8 unknown28[4];
    float scale;
    u8 intensity;
    u8 enabled;
    u16 colour;
    u16 flags;
    u8 unknown36[0x32];
    AttachedState *state;
    u8 unknown6C[0x84];
    VecQuad orientation;
};

extern float g_attached_effect_scale __attribute__((sda));
/* Installs the same aligned input vector in the owner and its attached state. */
/* Same body as part_spawn_attached_effect, with this function's own callees. */
/* Creates an effect object that follows the owner and starts at the given position. */
SpawnObject *effect_create_attached(u8 *owner, VecQuad *position)
{
    Moby *object = CreateMoby(MOBY_CLASS_RAMPING_FLYER);
    if (object != 0) {
        AttachedState *state;
        object->in_view = 1;
        object->update_dist = 255;
        object->draw_dist = 255;
        object->state = 0;
        object->scale = ((BlueprintPrefix *)object->pclass)->scale * g_attached_effect_scale;
        state = object->pvars;
        state->owner = owner;
        qcopy(&state->position, position);
        qcopy(object->position, position);
        state->timer = 0;
        refresh_moby_spatial_bounds(object);
    }
    return (SpawnObject *)object;
}
