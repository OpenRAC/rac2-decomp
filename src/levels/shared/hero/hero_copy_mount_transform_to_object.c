#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"

/* The second argument is supplied by the caller but never read: the body reloads the source. */
/* Copies the position and rotation from the hero's mount object onto this object. */
void hero_copy_mount_transform_to_object(Moby *obj, VecQuad *unused) {
    Moby *source = g_hero.moby;

    *(VecQuad *)obj->position = *(VecQuad *)source->position;
    *(VecQuad *)obj->rot = *(VecQuad *)source->rot;
    refresh_moby_spatial_bounds(obj);
}

/* Saves the hero's current position and rotation into the given buffer, then moves this object there. */
void hero_save_transform_snap_object(char *obj, VecQuad *saved) {
    VecQuad *transform = (VecQuad *)&g_hero.motion;

    VecQuad *src;
    VecQuad *dst;

    saved[0] = transform[0];
    src = transform + 1;
    dst = saved + 1;
    *dst = *src;
    hero_copy_mount_transform_to_object(obj, saved);
}
