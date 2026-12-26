#include "include_asm.h"
#include "common.h"
#include "pvars/notak_trail_projectile.h"
#include "structs/moby.h"

extern float fast_arc_tan(float x, float y);
extern float vec_length_xy(char *a);
extern int g_child_slot_used[];
extern int g_child_slot_light_ids[];

/* The func_L09_003A06B0 spawn for the level-06 slots: marks slot `index` busy, records it
   in the child's state and clears its handle. */
/* Spawns a child moby (class 4069) in a numbered slot, aimed along a direction. */
char *moby_spawn_child_in_slot(Moby *object, char *direction, char *position, int index, float speed)
{
    Moby *child = CreateMoby(0xFE5 /* moby class 4069 */);
    NotakTrailProjectileVars *child_vars;
    float flat_length;

    if (child != 0) {
        child->update_dist = 0xFF;
        child->draw_dist = 0xFF;
        child->in_view = 1;
        child->state = 0;
        child->light = object->light;
        qcopy(child->position, position);
        g_child_slot_used[index] = 1;
        child_vars = child->pvars;
        qcopy(child_vars, direction);
        child_vars->life = 0xF0;
        child_vars->owner = object;
        child_vars->distance = speed;
        child_vars->trail_slot = index;
        child_vars->sound_slot = -1;
        child->rot[2] = fast_arc_tan(*(float *)direction, *(float *)(direction + 4));
        flat_length = vec_length_xy(direction);
        child->rot[1] = -fast_arc_tan(flat_length, *(float *)(direction + 8));
        g_child_slot_light_ids[index] = -1;
    }
    return child;
}
