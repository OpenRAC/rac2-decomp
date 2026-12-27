#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"

#include "pvars/hover_tank.h"
#include "structs/moby.h"
#include "game/particles.h"
extern int g_hover_tank_disabled __attribute__((sda));
extern float g_hover_tank_limit_turn_a __attribute__((sda)), g_hover_tank_limit_turn_b __attribute__((sda)), g_hover_tank_limit_turn_c __attribute__((sda)), g_hover_tank_limit_turn_d __attribute__((sda));
extern float g_hover_tank_limit_move_a __attribute__((sda)), g_hover_tank_limit_move_b __attribute__((sda)), g_hover_tank_limit_move_c __attribute__((sda)), g_hover_tank_limit_move_d __attribute__((sda));
extern char g_str_hover_tank_debug[];
extern void STUB_printf(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern void moby_destroy_with_explosion_pal(void *);
extern void moby_ease_turn_angles_pal(void *);
extern void enemy_face_hero_sway_pal(void *);
extern void part_spawn_falling_pal(void *);

/* Runs the hover tank each frame: handles its states, paths and death, then updates its parts (PAL). */
void hover_tank_update_pal(Moby *moby)
{
    HoverTankVars *state;
    char *position;
    int ready;
    if (g_hover_tank_disabled) return;
    position=((char *)moby->position);
    if (!moby_is_in_selected_zone(position)) return;
    state=moby->pvars;
    enemy_step_animation(moby);
    qcopy(position,state->last_position);
    switch (moby->behavior) {
    case HOVER_TANK_IS_OFF: STUB_printf(g_str_hover_tank_debug,moby->uid,moby->oclass); break;
    case HOVER_TANK_WAITS:
        if (state->aim.found==1 || flag_is_third_pending_set(moby)) {
            state->state_flag=state->default_state_flag;
            moby_set_state(moby,HOVER_TANK_MOVES_TO_PATH,HOVER_TANK_PATROLS);
        }
        break;
    case HOVER_TANK_PATROLS_ALERT:
        if (state->aim.found==1) {
            moby_set_controller_speed_limits(moby,g_hover_tank_limit_move_a*PAL_ACCEL(PER_SEC_SQ(1)),g_hover_tank_limit_move_b*PAL_SPEED(PER_SEC(1)),g_hover_tank_limit_move_c*PAL_ACCEL(DEG_PER_SEC_SQ(1)),g_hover_tank_limit_move_d*PAL_SPEED(DEG_PER_SEC(1)));
            moby_set_state(moby,HOVER_TANK_MOVES_TO_NEAREST_POINT,HOVER_TANK_FIGHTS);
        }
        break;
    case HOVER_TANK_PATROLS: case HOVER_TANK_WAS_HIT: break;
    case HOVER_TANK_FIGHTS:
        if (state->aim.found!=1 && !state->alert_level) {
            if (moby->next_seq) anim_start_blended_pal(moby,0,0,0);
            moby_set_controller_speed_limits(moby,g_hover_tank_limit_turn_a*PAL_ACCEL(PER_SEC_SQ(1)),g_hover_tank_limit_turn_b*PAL_SPEED(PER_SEC(1)),g_hover_tank_limit_turn_c*PAL_ACCEL(DEG_PER_SEC_SQ(1)),g_hover_tank_limit_turn_d*PAL_SPEED(DEG_PER_SEC(1)));
            moby_set_state(moby,HOVER_TANK_FOLLOWS_PATH,HOVER_TANK_PATROLS_ALERT);
        }
        break;
    }
    switch (moby->state) {
    case 0: STUB_printf(g_str_hover_tank_debug,moby->uid,moby->oclass); break;
    case HOVER_TANK_STANDS: break;
    case HOVER_TANK_MOVES_TO_PATH:
        ready = 1;
        if (state->path!=-1) ready = path_advance_index_and_move(moby,state->path) != 0;
        if (ready) {
            moby_set_controller_speed_limits(moby,g_hover_tank_limit_turn_a*PAL_ACCEL(PER_SEC_SQ(1)),g_hover_tank_limit_turn_b*PAL_SPEED(PER_SEC(1)),g_hover_tank_limit_turn_c*PAL_ACCEL(DEG_PER_SEC_SQ(1)),g_hover_tank_limit_turn_d*PAL_SPEED(DEG_PER_SEC(1)));
            path_start_moby_on_entry(moby,state->path_index,-1);
            state->is_destroyed=1;
            moby_set_state(moby,HOVER_TANK_FOLLOWS_PATH,HOVER_TANK_PATROLS_ALERT);
        } break;
    case HOVER_TANK_FOLLOWS_PATH:
        ready = 1;
        if (state->path_index!=-1) ready = path_advance_index_and_move(moby,state->path_index) != 0;
        if (ready) {
            if(state->move.path_goal) state->move.path_goal=0;
            else state->move.path_goal=path_get_entry_id(state->path_index);
        } break;
    case HOVER_TANK_MOVES_TO_NEAREST_POINT:
        if(state->path_index!=-1) path_steer_moby_to_nearest(moby,state->path_index);
        break;
    case HOVER_TANK_IS_HIT:
        if(moby_dispatch_action_by_kind(moby,&state->reaction.fade.timer)&2) {
            if(state->info.health<=0) moby_set_state(moby,HOVER_TANK_EXPLODES,-1);
            else {
                state->unk_37C=0;
                if(state->is_destroyed) {
                    state->alert_level=0;
                    state->state_flag=state->default_state_flag;
                    moby_set_state(moby,HOVER_TANK_MOVES_TO_NEAREST_POINT,HOVER_TANK_FIGHTS);
                } else {
                    if(moby->next_seq) anim_start_blended_pal(moby,0,0,0);
                    state->state_flag=state->default_state_flag;
                    moby_set_state(moby,HOVER_TANK_MOVES_TO_PATH,HOVER_TANK_PATROLS);
                }
            }
        } break;
    case HOVER_TANK_EXPLODES: moby_destroy_with_explosion_pal(moby); break;
    }
    moby_ease_turn_angles_pal(moby);
    (*(int *)moby->rot)=0;
    enemy_face_hero_sway_pal(moby);
    part_spawn_falling_pal(moby);
    enemy_bump_frame_counter(moby);
}
