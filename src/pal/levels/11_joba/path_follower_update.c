#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/path_follower.h"
#include "structs/moby.h"
extern u8 *g_path_l11_table[];

/* Moves a moby along a level 11 path back and forth. It waits at each end, then eases along the
   path points and flips direction when it arrives (PAL: 50 Hz timings). */
void path_l11_follower_update_pal(u8 *object) {
    Moby *moby = object;
    PathFollowerVars *vars = moby->pvars;
    u8 *path;
    s32 i;
    f32 t;
    switch (moby->state) {
    case 0:
        if (vars->path == -1) {
            moby->flags |= MOBY_NO_UPDATE;
            break;
        }
        moby->update_dist = 255;
        moby_set_state(moby, 1, -1);
        qcopy(moby->position, g_path_l11_table[vars->path] + 0x10);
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
        path = g_path_l11_table[vars->path];
        math_step_value_toward_target(&vars->amount, &vars->velocity, (f32)vars->goal_end, vars->acceleration, vars->acceleration, 1.0f);
        i = FloatToInt(vars->amount * (f32)(*(s32 *)path - 1));
        t = vars->amount * (f32)(*(s32 *)path - 1) - (f32)i;
        if (i > *(s32 *)path - 2) {
            i = *(s32 *)path - 2;
            t = 1.0f;
        }
        lerp_vector(moby->position, path + 0x10 + i * 16, path + 0x20 + i * 16, t);
        if (vars->goal_end ? vars->amount >= (f32)vars->goal_end : vars->amount <= (f32)vars->goal_end) {
            moby_set_state(moby, 1, -1);
            vars->wait_frames = (s32)(vars->wait_time * 50.0f);
        }
        break;
    }
}
