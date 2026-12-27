#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/path_follower.h"
#include "structs/moby.h"
extern LevelPath *g_paths_l11[];

/* Moves a moby along a level 11 path back and forth. It waits at each end, then eases along the
   path points and flips direction when it arrives (PAL: 50 Hz timings). */
void path_follower_update_l11_pal(u8 *moby_arg) {
    Moby *moby = moby_arg;
    PathFollowerVars *vars = moby->pvars;
    LevelPath *path;
    s32 segment;
    f32 blend;
    switch (moby->state) {
    case 0:
        if (vars->path == -1) {
            moby->flags |= MOBY_NO_UPDATE;
            break;
        }
        moby->update_dist = 255;
        moby_set_state(moby, 1, -1);
        qcopy(moby->position, g_paths_l11[vars->path]->points);
        vars->acceleration = PAL_ACCEL(PER_SEC_SQ(4)) / (vars->speed_scale * vars->speed_scale);
        vars->wait_frames = (s32)(vars->wait_time * 50.0f);
        break;
    case 1:
        if (fast_dec_word_timer(&vars->wait_frames)) {
            moby_set_state(moby, 2, -1);
            vars->goal_end = (vars->goal_end + 1) & 1;
        }
        break;
    case 2:
        path = g_paths_l11[vars->path];
        math_step_value_toward_target(&vars->amount, &vars->velocity, (f32)vars->goal_end, vars->acceleration, vars->acceleration, 1.0f);
        segment = FloatToInt(vars->amount * (f32)(path->count - 1));
        blend = vars->amount * (f32)(path->count - 1) - (f32)segment;
        if (segment > path->count - 2) {
            segment = path->count - 2;
            blend = 1.0f;
        }
        lerp_vector(moby->position, &path->points[segment], (unsigned char *)&path->points[segment + 1], blend);
        if (vars->goal_end ? vars->amount >= (f32)vars->goal_end : vars->amount <= (f32)vars->goal_end) {
            moby_set_state(moby, 1, -1);
            vars->wait_frames = (s32)(vars->wait_time * 50.0f);
        }
        break;
    }
}
