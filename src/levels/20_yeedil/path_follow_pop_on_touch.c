#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
/* Updates the path-constrained position only inside the measured distance gate.
 * The two-dimensional limiter consumes the threshold in the floating argument bank. */
#include "moby_classes.h"
#include "pvars/pop_target.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_level_frame_count_l20 __attribute__((sda));
extern float g_pop_touch_radius __attribute__((sda));
extern char *g_nearby_mobys_l20[] __attribute__((nosda));

extern int coll_process_hit(char *a, float f, int b, char *c, int d);
extern void moby_vanish_with_effect(char *);
extern void moby_local_to_world_point(char *, char *);

/* Pulls the object along its path, and pops it if an object of moby class 4576 is touching it. */
void path_follow_pop_on_touch(Moby *moby) {
    PopTargetVars *state = moby->pvars;
    int count;
    int i;

    if (state->has_popped != 0) {
        if ((g_level_frame_count_l20 & 7) == (((int)moby >> 8) & 7)) {
            count = coll_process_hit(moby->position, 1.5f, 0, moby, 0);
            for (i = 0; i < count; i++) {
                if (((Moby *)g_nearby_mobys_l20[i])->oclass == MOBY_CLASS_YEEDIL_BOSS) {
                    moby_vanish_with_effect(moby);
                    return;
                }
            }
        }
    }
    {
        VecQuad path_point;
        VecQuad offset;
        char *pos = moby->position;

        moby_local_to_world_point(state->target_moby, (char *)&path_point);
        FastVecSub(&offset, pos, (char *)&path_point);
        if (vec_length_xy(&offset) < g_pop_touch_radius) {
            vec_set_length_xy(&offset, &offset, g_pop_touch_radius);
            FastVecAdd(pos, &offset, &path_point);
            qcopy(state->push.position, pos);
            path_push_point_away(state->wall_path, pos, pos, 0.5f);
        }
    }
}
