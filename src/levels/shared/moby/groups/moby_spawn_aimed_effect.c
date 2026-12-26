#include "common.h"
#include "pvars/projectile_trail_impact.h"
#include "structs/moby.h"
#include "structs/vector.h"



extern float fast_arc_tan(float x, float y);

extern float vec_length_xy(char *a);

extern void func_002A0F48(char *a);

extern char *part_spawn_sized(char *object, int a1, u32 a2, int a3, float f12, float f13);


/* Creates a small moving effect object at a position, aims it along a direction and returns it. */
char *moby_spawn_aimed_effect(Moby *object, char *direction, char *position, float speed)
{
    Moby *spawned = CreateMoby(0x3A6 /* moby class 934 */);
    ProjectileTrailImpactVars *vars;
    float length;

    if (spawned != 0) {
        spawned->update_dist = 0xFF;
        spawned->draw_dist = 0xFF;
        spawned->in_view = 1;
        spawned->state = 0;
        spawned->light = object->light;
        qcopy(spawned->position, position);
        vars = spawned->pvars;
        qcopy(vars, direction);
        vars->unk_3C = object;
        vars->unk_38 = 0xF0;
        vars->speed = speed;
        spawned->rot[2] = fast_arc_tan(*(float *)direction, *(float *)(direction + 4));
        length = vec_length_xy(direction);
        spawned->rot[1] =
            -fast_arc_tan(length, *(float *)(direction + 8));
        vars->child =
            part_spawn_sized(spawned, -1, 0xF0208080, 0x60, 0.1f, 0.01f);
        func_002A0F48(spawned);
        spawned->in_view = 0;
        spawned->flags |= MOBY_HIDDEN;
    }
    return spawned;
}
