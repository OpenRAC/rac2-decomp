#include "common.h"
#include "pvars/hoverbike_racer.h"
#include "pvars/enemy_hoverbike.h"
#include "pvars/race_item_box.h"
#include "structs/moby.h"
#include "units.h"
#include "game/math.h"
#include "game/animation.h"
extern int g_is_pal_video __attribute__((sda));
extern int g_race_time_ticks;

/* Updates the record's flag from the two point tests, prints the message when the
   record has one and its counter runs, then advances the counter and the value. */
void racer_update_checkpoint_progress_pal(Moby *racer, EnemyHoverbikeVars *vars)
{
    char *racerPos = (char *)racer->position;
    int counter;

    if (IsPointInCuboid(racerPos, vars->checkpoint_area)) {
        vars->passed_checkpoint = 1;
    }
    if (!IsPointInCuboid(racerPos, vars->finish_area)) {
        return;
    }
    if (vars->passed_checkpoint == 0) {
        return;
    }
    counter = vars->lap;
    if (vars->rider && counter > 0) {
        anim_start_blended(vars->rider, 9, 0, 0xA);
        counter = vars->lap;
    }
    if (counter < 4) {
        float frames = (float)vars->place_penalty;
        float seconds;
        float newValue;

        if (g_is_pal_video != 0) {
            seconds = frames * 0.02f;
        } else {
            seconds = frames * PER_SEC(1);
        }
        newValue = vars->extra_speed + vars->lap_time - seconds;
        vars->extra_speed = newValue;
        if (newValue < 0.0f) {
            vars->extra_speed = 0.0f;
        }
        vars->place_penalty = 0;
        vars->passed_checkpoint = 0;
        vars->lap = vars->lap + 1;
        if (vars->lap != 3) {
            return;
        }
        if (vars->target->state == 2) {
            vars->finish_time = g_race_time_ticks;
        }
    }
}
