#include "common.h"
#include "globals/race_challenge_entry.h"
#include "structs/path.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "pvars/hoverbike_racer.h"
#include "pvars/enemy_hoverbike.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "globals/route_path_entry.h"
#include "globals/is_pal_video.h"

extern Moby *g_moby_pool_start_l04;
extern LevelPath *g_paths_l04[];
extern RaceChallengeEntry g_race_challenge_table[];
extern int g_current_race_index __attribute__((sda));
extern float g_race_checkpoint_duration __attribute__((sda));
extern IsPalVideo g_is_pal_video __attribute__((sda));

/* Sets up a race controller's participants: counts the 21 member slots, copies the route links of
   the first racer into the controller, gives each racer a random group (at most four per group),
   its start delay and route duration, then starts it. */
void InitRaceParticipants(Moby *controller)
{
    int used[10];
    HoverbikeRacerVars *race_state = controller->pvars;
    int first;
    int count;
    int i, j, start_delay;
    LevelPath *path;
    EnemyHoverbikeVars *racer_vars;

    count = 0;
    first = 0;
    for (i = 0; i < 21; i++)
        if (race_state->racers[i] != -1)
            count++;
    for (i = 9; i >= 0; i--)
        used[i] = 0;
    for (i = 0; i < 21; i++) {
        if (race_state->racers[i] != -1) {
            racer_vars = g_moby_pool_start_l04[race_state->racers[i]].pvars;
            if (!first) {
                int *dst = race_state->extra_routes;
                int *src = racer_vars->extra_branches;

                for (j = 0; j < 6; j++)
                    race_state->routes[j] = (&racer_vars->path)[j];
                for (j = 0; j < 4; j++)
                    dst[j] = src[j];
                race_state->unk_708 = racer_vars->last_route;
                first = 1;
            }
            racer_vars->racer_count = count;
            racer_vars->target = controller;
            j = math_random_int_range(0, 9);
            while (used[j] >= 4)
                j = math_random_int_range(0, 9);
            used[j]++;
            racer_vars->skill = j + 1;
            start_delay = g_race_challenge_table[g_current_race_index].race_time;
            racer_vars->extra_speed = 0.0f;
            if (g_is_pal_video.is_pal) {
                start_delay = (int)((float)start_delay * PER_SEC(50) + 0.01f);
                if (g_current_race_index == 0)
                    start_delay += race_get_course_finish_count(0) * 100;
                racer_vars->lap_time = (float)start_delay * 0.006666667f;
            } else {
                if (g_current_race_index == 0)
                    start_delay += race_get_course_finish_count(0) * 120;
                racer_vars->lap_time = (float)start_delay * 0.005555556f;
            }
            path = g_paths_l04[race_state->primary];
            racer_vars->goal_distance = path->points[0].w * (float)path->count;
            g_race_checkpoint_duration = racer_vars->goal_distance;
            racer_vars->marker_angle = -1.0f;
            racer_vars->place_penalty = 0;
            racer_vars->marker_path = -1;
            racer_vars->marker_segment = 0;
            racer_vars->marker_x = -1;
            racer_vars->marker_y = -1;
            racer_vars->marker_turn_speed = 0;
            racer_vars->marker_x_speed = 0;
            racer_vars->marker_y_speed = 0;
            racer_reset_for_race(&g_moby_pool_start_l04[race_state->racers[i]]);
            g_moby_pool_start_l04[race_state->racers[i]].state = 1;
        }
    }
}
