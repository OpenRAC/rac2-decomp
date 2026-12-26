#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
/* The caller deliberately supplies source even though this callee reloads it. */
extern void hero_copy_mount_transform_to_object(char *, VecQuad *);

/* Moves the hero and the object it is riding to a new position and rotation, then syncs this object to it. */
void hero_move_with_mount_to_transform(char *context, VecQuad *source)
{
    Moby *actor;
    VecQuad *transform = (VecQuad *)&g_hero.motion;
    transform[0] = source[0];
    transform[1] = source[1];
    actor = g_hero.moby;
    if (actor != 0) {
        *(VecQuad *)actor->position = transform[0];
        *(VecQuad *)actor->rot = transform[1];
        refresh_moby_spatial_bounds(actor);
    }
    hero_copy_mount_transform_to_object(context, source);
}
