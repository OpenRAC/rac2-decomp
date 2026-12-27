#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/path_enemy.h"
#include "structs/moby.h"

extern float g_path_enemy_rate __attribute__((sda));
extern float g_path_enemy_scale_factor __attribute__((sda));
extern CameraSystem g_camera_l12;
extern void anim_start_blended_pal(char *, int, int, int);

/* Sets up the path enemy on its first frame and every frame scales it and hides it if the hero is close (PAL: 50 Hz rates). */
void path_enemy_init_scale_pal(Moby *moby) {
    PathEnemyVars *state = moby->pvars;
    float rate;

    if (moby->state == 0) {
        moby->update_dist = 0xC8;
        moby->draw_dist = 0xC8;
        qcopy(state->last_position, moby->position);
        state->last_position[3] = moby->rot[2];
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, PATH_ENEMY_IS_GONE, 0);
        if (moby->next_seq != 0) {
            anim_start_blended_pal(moby, 0, 0, 0);
        }
        {
            float half = 0.5f;
            float quarter = 0.25f;
            float fraction = 0.4f;
            float turn = DEG_PER_SEC(900);
            float step = PAL_ACCEL(PER_SEC_SQ(20));
            float pi = 3.14159f;
            rate = g_path_enemy_rate * PAL_SPEED(PER_SEC(1));
            state->move.arrive_distance = quarter;
            state->move.radius = fraction;
            state->move.max_step_down = state->move.max_step_up = state->move.clearance = half;
            state->move.walk_angle = turn;
            state->move.gravity = step;
            state->move.area_path = -1;
            state->move.max_slope = pi;
        }
        moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(32)), rate, PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))));
        state->slot = 0;
        state->anim_index = 0;
    }
    moby->scale = moby->pclass->scale * g_path_enemy_scale_factor;
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_l12.pos) < 24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x16;
        }
    }
}
