#include "names.h"
/* Selects the object action from its command, trigger readiness and linked parent state. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
extern int g_trooper_anim_period __attribute__((sda));
extern void trooper_fire_arm_shot(char *);
extern int path_is_entry_reachable(void *, int);
extern int enemy_select_path(void *, int, int);
extern void enemy_set_animation_state(void *, int, int, int);
extern int path_toggle_handle_cache(char *);
extern void moby_set_state(void *, int, int);
extern int math_random_int_range(int, int);
extern int func_001163B0(void);
extern void anim_start_blended(void *, int, int, int);
/* Picks the enemy's next action from its current command and whether its trigger is ready. */
void enemy_choose_next_action(Moby *obj)
{
    TrooperVars *vars = obj->pvars;
    Moby *parent;
    int ready = 1;
    if (vars->path != -1) {
        ready = path_is_entry_reachable(obj, vars->path) != 0;
        if (vars->move.blocked_frames >= 0x33) ready = 1;
    }
    if (ready) {
        switch (obj->behavior) {
        case TROOPER_COMES: {
            int alternate;
            vars->move.flags &= ~4;
            if (vars->wake_flags & 2) vars->wake_flags = 0;
            enemy_select_path(obj, vars->after_entry_path, -1);
            alternate = vars->leaves_entry;
            if (alternate) {
                enemy_set_animation_state(obj, 4, 0, math_random_int_range(7, 12));
                moby_set_state(obj, TROOPER_TURNS_TO_PATH, TROOPER_FIGHTS);
            } else {
                enemy_set_animation_state(obj, 12, 0, math_random_int_range(7, 12));
                moby_set_state(obj, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
            }
            return;
        }
        case TROOPER_GOES_HOME:
            enemy_select_path(obj, vars->start_path, -1);
            moby_set_state(obj, TROOPER_STANDS, TROOPER_SLEEPS);
            return;
        case TROOPER_FIGHTS: {
            int result = path_toggle_handle_cache(obj);
            if (!vars->keeps_moving || result) {
                enemy_set_animation_state(obj, 12, 0, math_random_int_range(7, 12));
                moby_set_state(obj, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
                vars->shot_timer = g_trooper_anim_period;
            }
            return;
        }
        case TROOPER_SLEEPS:
        case TROOPER_LOOKS_AROUND: {
            int result;
            path_toggle_handle_cache(obj);
            if (obj->anim_flags & MOBY_ANIM_ENDED) {
                result = func_001163B0() & 1;
                enemy_set_animation_state(obj, result, 0, math_random_int_range(10, 20));
                moby_set_state(obj, TROOPER_STANDS, -1);
            }
            return;
        }
        }
    } else if ((vars->keeps_moving && obj->behavior == TROOPER_FIGHTS) || (vars->shoots_on_entry && obj->behavior == TROOPER_COMES)) {
        parent = vars->torso;
        if (parent && parent->oclass == MOBY_CLASS_MEGACORP_TROOPER_TORSO && parent->state != MOBY_FREE && parent->state != MOBY_DELETED) {
            vars->checks_other_arm = 0;
            vars->shoots_up = 1;
            if (parent->seq == 10) trooper_fire_arm_shot(obj);
            else if (parent->next_seq != 10) anim_start_blended(parent, 10, 0, 10);
        }
    }
}
