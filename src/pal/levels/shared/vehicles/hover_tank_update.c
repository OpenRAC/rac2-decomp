#include "include_asm.h"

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
extern void anim_start_blended_pal(void *,int,int,int);
extern int path_advance_index_and_move(void *,int);
extern int path_start_moby_on_entry(void *,int,int);
extern int path_get_entry_id(int);
extern int path_steer_moby_to_nearest(void *,int);
extern long long moby_dispatch_action_by_kind(void *,void *);
extern void moby_destroy_with_explosion_pal(void *);
extern void moby_ease_turn_angles_pal(void *);
extern void enemy_face_hero_sway_pal(void *);
extern void part_spawn_falling_pal(void *);
extern void enemy_bump_frame_counter(void *);

/* Runs the hover tank each frame: handles its states, paths and death, then updates its parts (PAL). */
void hover_tank_update_pal(Moby *object)
{
    HoverTankVars *state;
    char *position;
    int ready;
    if (g_hover_tank_disabled) return;
    position=((char *)object->position);
    if (!moby_is_in_selected_zone(position)) return;
    state=(object->pvars);
    enemy_step_animation(object);
    qcopy(position,state->last_position);
    switch ((object->behavior)) {
    case 0: STUB_printf(g_str_hover_tank_debug,(object->uid),(object->oclass)); break;
    case 1:
        if ((state->aim.found)==1 || flag_is_third_pending_set(object)) {
            (state->state_flag)=(state->default_state_flag);
            moby_set_state(object,2,2);
        }
        break;
    case 3:
        if ((state->aim.found)==1) {
            moby_set_controller_speed_limits(object,g_hover_tank_limit_move_a*0.00040000002f,g_hover_tank_limit_move_b*0.020000001f,g_hover_tank_limit_move_c*6.981318e-06f,g_hover_tank_limit_move_d*0.0003490659f);
            moby_set_state(object,4,4);
        }
        break;
    case 2: case 5: break;
    case 4:
        if ((state->aim.found)!=1 && !(state->alert_level)) {
            if ((object->next_seq)) anim_start_blended_pal(object,0,0,0);
            moby_set_controller_speed_limits(object,g_hover_tank_limit_turn_a*0.00040000002f,g_hover_tank_limit_turn_b*0.020000001f,g_hover_tank_limit_turn_c*6.981318e-06f,g_hover_tank_limit_turn_d*0.0003490659f);
            moby_set_state(object,3,3);
        }
        break;
    }
    switch ((object->state)) {
    case 0: STUB_printf(g_str_hover_tank_debug,(object->uid),(object->oclass)); break;
    case 1: break;
    case 2:
        ready = 1;
        if ((state->path)!=-1) ready = path_advance_index_and_move(object,(state->path)) != 0;
        if (ready) {
            moby_set_controller_speed_limits(object,g_hover_tank_limit_turn_a*0.00040000002f,g_hover_tank_limit_turn_b*0.020000001f,g_hover_tank_limit_turn_c*6.981318e-06f,g_hover_tank_limit_turn_d*0.0003490659f);
            path_start_moby_on_entry(object,(state->path_index),-1);
            (state->is_destroyed)=1;
            moby_set_state(object,3,3);
        } break;
    case 3:
        ready = 1;
        if ((state->path_index)!=-1) ready = path_advance_index_and_move(object,(state->path_index)) != 0;
        if (ready) {
            if((state->move.path_goal)) (state->move.path_goal)=0;
            else (state->move.path_goal)=path_get_entry_id((state->path_index));
        } break;
    case 4:
        if((state->path_index)!=-1) path_steer_moby_to_nearest(object,(state->path_index));
        break;
    case 5:
        if(moby_dispatch_action_by_kind(object,&state->reaction.fade.timer)&2) {
            if((state->info.health)<=0) moby_set_state(object,6,-1);
            else {
                (state->unk_37C)=0;
                if((state->is_destroyed)) {
                    (state->alert_level)=0;
                    (state->state_flag)=(state->default_state_flag);
                    moby_set_state(object,4,4);
                } else {
                    if((object->next_seq)) anim_start_blended_pal(object,0,0,0);
                    (state->state_flag)=(state->default_state_flag);
                    moby_set_state(object,2,2);
                }
            }
        } break;
    case 6: moby_destroy_with_explosion_pal(object); break;
    }
    moby_ease_turn_angles_pal(object);
    (*(int *)object->rot)=0;
    enemy_face_hero_sway_pal(object);
    part_spawn_falling_pal(object);
    enemy_bump_frame_counter(object);
}
