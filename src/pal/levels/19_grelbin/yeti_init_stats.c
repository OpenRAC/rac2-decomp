#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/collision.h"
#include "vector_math.h"

#include "pvars/yeti.h"
#include "structs/moby.h"

extern int g_active_yeti_count __attribute__((sda));
extern int g_level_frame_count_l19;
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void group_mark_entities(void *);
extern int weapon_select_aim_target(void *, int, float, float, void *, int);

/* Sets up a Y.E.T.I. on its first frame (speed, turning and size). Returns 1 when the Y.E.T.I. is done and should be removed. (PAL version) */
int yeti_init_stats_pal(Moby *moby)
{
    YetiVars *vars = moby->pvars;
    if (moby->state == 0) {
        g_active_yeti_count = 0;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(14.4f);
        vars->info.is_living = 1;
        if (math_random_int_below(2)) moby->flags|=MOBY_MIRRORED;
        moby->scale*=1.45f;
        moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        moby->flags = (moby->flags|MOBY_HIDDEN)&~MOBY_IS_TARGET;
        moby->in_view = 0;
        moby->collision = 0;
        vars->unk_268 = 0;
        vars->turn_speed = math_random_signed_float_range(5.0f, 25.0f)*DEG(1);
        qcopy(vars->range, moby->position);
        vars->reaction.state = 25;
        vars->reaction.behavior = 3;
        vars->reaction.death_anim = 9;
        vars->reaction.small_anim = 14;
        vars->reaction.bounce = 0.15f;
        vars->info.aim_height = 1.5f;
        vars->reaction.radius = 0.5f;
        vars->reaction.height = 0.5f;
        vars->reaction.ignores_small = 1;
        vars->info.morph = 1;
        if (vars->info.max_health == 0) {
            vars->info.max_health = 1;
            vars->info.health = 1.0f;
        }
        vars->move.arrive_distance = 0.5f;
        vars->move.clearance = 0.8f;
        vars->move.radius = 1.0f;
        vars->move.max_step_up = 0.75f;
        vars->move.max_step_down = 0.75f;
        vars->move.max_slope = DEG(90);
        vars->move.walk_angle = DEG(30);
        moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(2880))));
        moby_set_state(moby, YETI_STANDS, YETI_IS_HIDDEN);
        if (moby->next_seq != 12) anim_start_blended_pal(moby, 12, 0, 0);
    }
    if (vars->info.morph == 2) {
        g_active_yeti_count--;
        return 1;
    }
    if (moby_apply_damage_to_object_pal(moby, &vars->reaction.fade.timer, 0)) group_mark_entities(moby);
    if (g_level_frame_count_l19 >= 6) {
        vars->sees_target = weapon_select_aim_target(moby, vars->aim_target_2, vars->far_range, 10.0f, vars->range, 0);
        vars->sees_target_2 = weapon_select_aim_target(moby, vars->aim_target, vars->near_range, 10.0f, vars->range, 0);
    }
    return 0;
}
