#include "common.h"
#include "pvars/path_enemy.h"
#include "structs/moby.h"

extern float g_path_enemy_rate __attribute__((sda));
extern float g_path_enemy_scale_factor __attribute__((sda));
extern u8 g_hero_prev_position[];

extern void moby_set_state(char *, int, int);
extern void anim_start_blended(char *, int, int, int);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);

/* Sets up the path enemy on its first frame and every frame scales it and hides it if the hero is close. */
void path_enemy_init_scale(Moby *moby) {
    PathEnemyVars *state = moby->pvars;
    float rate;

    if (moby->state == 0) {
        moby->update_dist = 0xC8;
        moby->draw_dist = 0xC8;
        qcopy(state->last_position, moby->position);
        state->last_position[3] = moby->rot[2];
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 1, 0);
        if (moby->next_seq != 0) {
            anim_start_blended(moby, 0, 0, 0);
        }
        {
            float half = 0.5f;
            float quarter = 0.25f;
            float fraction = 0.4f;
            float turn = 0.261799425f;
            float step = 0.00555555569f;
            float pi = 3.14159012f;
            rate = g_path_enemy_rate * 0.016666668f;
            state->move.arrive_distance = quarter;
            state->move.radius = fraction;
            state->move.max_step_down = state->move.max_step_up = state->move.clearance = half;
            state->move.walk_angle = turn;
            state->move.gravity = step;
            state->move.area_path = -1;
            state->move.max_slope = pi;
        }
        moby_set_controller_speed_limits(moby, 0.0088888891f, rate, 0.00349065894f, 0.209439546f);
        state->slot = 0;
        state->anim_index = 0;
    }
    moby->scale = moby->pclass->scale * g_path_enemy_scale_factor;
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_hero_prev_position) < 24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x16;
        }
    }
}
