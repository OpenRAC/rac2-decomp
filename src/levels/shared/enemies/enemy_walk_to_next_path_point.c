#include "common.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
#include "vector_math.h"
#include "game/gameplay.h"

/* enemy_walk_to_next_path_point (292 bytes; 09_dobbo, 12_todano, 20_yeedil). The direction word that
 * retail builds in $t0 (-1, or 1 when the frame's index is below its end) is the fifth integer
 * argument of path_step_along_entry, as in path_step_along_entry's callers. The frame's index and end
 * are re-read, not cached, and the -1 the result is compared with is a literal. */


extern LevelPath *g_paths_l09[];

extern int path_step_along_entry(char *object, int index, void *out, int a, int b, float f);


extern float math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);

/* Steps the run's frame to the next entry of the level's table and hands the
   distance from the object to that entry's point to the stage. */
/* Walks the enemy along its path to the next point and turns it to face along the way. */
int enemy_walk_to_next_path_point(Moby *object, int index)
{
    TrooperVars *frame = object->pvars;
    int ret = 1;
    int dir = -1;
    int step;
    int next;
    short idx;
    float dist;

    if (frame->move.path_point < frame->move.path_goal)
        dir = ret;
    next = path_step_along_entry(object, index, object->position, frame->move.path_point, dir,
                              frame->move.max_speed);
    idx = (short)next;
    frame->move.path_point = next;
    if (idx != -1) {
        if (idx != frame->move.path_goal)
            ret = 0;
    }
    step = idx + 1;
    if (path_get_entry_id(index) < step) {
        float *rec = (float *)((u8 *)g_paths_l09[index] + (step) * 16);

        dist = fast_arc_tan(rec[4] - object->position[0],
                             rec[5] - object->position[1]);
    } else {
        dist = fast_arc_tan(frame->aim.position[0] - object->position[0],
                             frame->aim.position[1] - object->position[1]);
    }
    math_approach_target_with_direction_mode(&object->rot[2], dist, &frame->move.turn_velocity, frame->move.turn_accel, frame->move.turn_braking, frame->move.max_turn_speed, 0);
    return ret;
}
