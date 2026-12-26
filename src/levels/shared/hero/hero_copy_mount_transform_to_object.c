#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern void func_002A0F48(char *);

/* The second argument is supplied by the caller but never read: the body reloads the source. */
/* Copies the position and rotation from the hero's mount object onto this object. */
void hero_copy_mount_transform_to_object(Moby *obj, VecQuad *unused) {
    char *source = g_hero.moby;

    *(VecQuad *)obj->position = *(VecQuad *)(source + 0x10);
    *(VecQuad *)obj->rot = *(VecQuad *)(source + 0xF0);
    func_002A0F48(obj);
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
