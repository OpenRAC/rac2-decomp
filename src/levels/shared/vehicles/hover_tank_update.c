#include "common.h"
#include "pvars/hover_tank.h"
#include "structs/moby.h"
extern int g_hover_tank_disabled __attribute__((sda));
extern float g_hover_tank_limit_turn_a __attribute__((sda)), g_hover_tank_limit_turn_b __attribute__((sda)), g_hover_tank_limit_turn_c __attribute__((sda)), g_hover_tank_limit_turn_d __attribute__((sda));
extern float g_hover_tank_limit_move_a __attribute__((sda)), g_hover_tank_limit_move_b __attribute__((sda)), g_hover_tank_limit_move_c __attribute__((sda)), g_hover_tank_limit_move_d __attribute__((sda));
extern char g_str_hover_tank_debug[];
extern int moby_is_in_selected_zone(void *);
extern void enemy_step_animation(void *);
extern void STUB_printf(void *,int,int);
extern int flag_is_third_pending_set(void *);
extern void moby_set_state(void *,int,int);
extern void moby_set_controller_speed_limits(void *,float,float,float,float);
extern void anim_start_blended(void *,int,int,int);
extern int path_advance_index_and_move(void *,int);
extern int path_start_moby_on_entry(void *,int,int);
extern int path_get_entry_id(int);
extern int path_steer_moby_to_nearest(void *,int);
extern long long moby_dispatch_action_by_kind(void *,void *);
extern void moby_destroy_with_explosion(void *);
extern void moby_ease_turn_angles(void *);
extern void enemy_face_hero_sway(void *);
extern void part_spawn_falling(void *);
extern void enemy_bump_frame_counter(void *);
/* Per-frame update of this enemy: handles its state changes, starts its animations and keeps its position in sync. */
void hover_tank_update(Moby *moby)
{
    HoverTankVars *state;
    char *position;
    int ready;
    if (g_hover_tank_disabled) return;
    position=((char *)moby->position);
    if (!moby_is_in_selected_zone(position)) return;
    state=(moby->pvars);
    enemy_step_animation(moby);
    qcopy(position,state->last_position);
    switch ((moby->behavior)) {
    case 0: STUB_printf(g_str_hover_tank_debug,(moby->uid),(moby->oclass)); break;
    case 1:
        if ((state->aim.found)==1 || flag_is_third_pending_set(moby)) {
            (state->state_flag)=(state->default_state_flag);
            moby_set_state(moby,2,2);
        }
        break;
    case 3:
        if ((state->aim.found)==1) {
            moby_set_controller_speed_limits(moby,g_hover_tank_limit_move_a*0.00027777778f,g_hover_tank_limit_move_b*0.016666668f,g_hover_tank_limit_move_c*4.84813745061e-06f,g_hover_tank_limit_move_d*0.000290888245218f);
            moby_set_state(moby,4,4);
        }
        break;
    case 2: case 5: break;
    case 4:
        if ((state->aim.found)!=1 && !(state->alert_level)) {
            if ((moby->next_seq)) anim_start_blended(moby,0,0,0);
            moby_set_controller_speed_limits(moby,g_hover_tank_limit_turn_a*0.00027777778f,g_hover_tank_limit_turn_b*0.016666668f,g_hover_tank_limit_turn_c*4.84813745061e-06f,g_hover_tank_limit_turn_d*0.000290888245218f);
            moby_set_state(moby,3,3);
        }
        break;
    }
    switch ((moby->state)) {
    case 0: STUB_printf(g_str_hover_tank_debug,(moby->uid),(moby->oclass)); break;
    case 1: break;
    case 2:
        ready = 1;
        if ((state->path)!=-1) ready = path_advance_index_and_move(moby,(state->path)) != 0;
        if (ready) {
            moby_set_controller_speed_limits(moby,g_hover_tank_limit_turn_a*0.00027777778f,g_hover_tank_limit_turn_b*0.016666668f,g_hover_tank_limit_turn_c*4.84813745061e-06f,g_hover_tank_limit_turn_d*0.000290888245218f);
            path_start_moby_on_entry(moby,(state->path_index),-1);
            (state->is_destroyed)=1;
            moby_set_state(moby,3,3);
        } break;
    case 3:
        ready = 1;
        if ((state->path_index)!=-1) ready = path_advance_index_and_move(moby,(state->path_index)) != 0;
        if (ready) {
            if((state->move.path_goal)) (state->move.path_goal)=0;
            else (state->move.path_goal)=path_get_entry_id((state->path_index));
        } break;
    case 4:
        if((state->path_index)!=-1) path_steer_moby_to_nearest(moby,(state->path_index));
        break;
    case 5:
        if(moby_dispatch_action_by_kind(moby,&state->reaction.fade.timer)&2) {
            if((state->info.health)<=0) moby_set_state(moby,6,-1);
            else {
                (state->unk_37C)=0;
                if((state->is_destroyed)) {
                    (state->alert_level)=0;
                    (state->state_flag)=(state->default_state_flag);
                    moby_set_state(moby,4,4);
                } else {
                    if((moby->next_seq)) anim_start_blended(moby,0,0,0);
                    (state->state_flag)=(state->default_state_flag);
                    moby_set_state(moby,2,2);
                }
            }
        } break;
    case 6: moby_destroy_with_explosion(moby); break;
    }
    moby_ease_turn_angles(moby);
    (*(int *)moby->rot)=0;
    enemy_face_hero_sway(moby);
    part_spawn_falling(moby);
    enemy_bump_frame_counter(moby);
}
