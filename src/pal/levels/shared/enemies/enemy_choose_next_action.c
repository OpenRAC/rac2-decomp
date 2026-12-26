#include "common.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
extern int g_trooper_anim_period __attribute__((sda));
extern void trooper_fire_arm_shot_pal(char *);
extern int path_is_entry_reachable_pal(void *, int);
extern void enemy_set_animation_state_pal(void *, int, int, int);
extern int path_toggle_handle_cache(char *);
extern void anim_start_blended_pal(void *, int, int, int);

/* Picks the enemy's next action from its current command and whether its trigger is ready (PAL). */
void enemy_choose_next_action_pal(Moby *moby)
{
    TrooperVars *vars = moby->pvars;
    Moby *parent;
    int ready = 1;
    if (vars->path != -1) {
        ready = path_is_entry_reachable_pal(moby, vars->path) != 0;
        if (vars->move.blocked_frames >= 0x33) ready = 1;
    }
    if (ready) {
        switch (moby->behavior) {
        case TROOPER_COMES: {
            int alternate;
            vars->move.flags &= ~4;
            if (vars->wake_flags & 2) vars->wake_flags = 0;
            enemy_select_path(moby, vars->after_entry_path, -1);
            alternate = vars->leaves_entry;
            if (alternate) {
                enemy_set_animation_state_pal(moby, 4, 0, math_random_int_range(7, 12));
                moby_set_state(moby, TROOPER_TURNS_TO_PATH, TROOPER_FIGHTS);
            } else {
                enemy_set_animation_state_pal(moby, 12, 0, math_random_int_range(7, 12));
                moby_set_state(moby, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
            }
            return;
        }
        case TROOPER_GOES_HOME:
            enemy_select_path(moby, vars->start_path, -1);
            moby_set_state(moby, TROOPER_STANDS, TROOPER_SLEEPS);
            return;
        case TROOPER_FIGHTS: {
            int result = path_toggle_handle_cache(moby);
            if (!vars->keeps_moving || result) {
                enemy_set_animation_state_pal(moby, 12, 0, math_random_int_range(7, 12));
                moby_set_state(moby, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
                vars->shot_timer = PAL_FRAMES(g_trooper_anim_period);
            }
            return;
        }
        case TROOPER_SLEEPS:
        case TROOPER_LOOKS_AROUND: {
            int result;
            path_toggle_handle_cache(moby);
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                result = rand() & 1;
                enemy_set_animation_state_pal(moby, result, 0, math_random_int_range(10, 20));
                moby_set_state(moby, TROOPER_STANDS, -1);
            }
            return;
        }
        }
    } else if ((vars->keeps_moving && moby->behavior == TROOPER_FIGHTS) || (vars->shoots_on_entry && moby->behavior == TROOPER_COMES)) {
        parent = vars->torso;
        if (parent && parent->oclass == MOBY_CLASS_MEGACORP_TROOPER_TORSO && parent->state != MOBY_FREE && parent->state != MOBY_DELETED) {
            vars->checks_other_arm = 0;
            vars->shoots_up = 1;
            if (parent->seq == 10) trooper_fire_arm_shot_pal(moby);
            else if (parent->next_seq != 10) anim_start_blended_pal(parent, 10, 0, 10);
        }
    }
}
