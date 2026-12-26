#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
extern const char g_str_enemy_state_debug[];
extern float g_trooper_limit_turn_a __attribute__((sda)), g_trooper_limit_turn_b __attribute__((sda));
extern float g_enemy_anim_limit_turn_a __attribute__((sda)), g_enemy_anim_limit_turn_b __attribute__((sda));
extern float g_trooper_limit_turn_c __attribute__((sda)), g_trooper_limit_turn_d __attribute__((sda));
extern void STUB_printf(const char *, ...);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void anim_start_blended_pal(void *, int, int, int);

/* Switches the enemy and its partner to a new animation and sets how fast it turns and moves in that animation (PAL). */
void enemy_set_animation_state_pal(Moby *object, int state, int start_frame, int blend_time) {
    TrooperVars *data = object->pvars;
    STUB_printf(g_str_enemy_state_debug, object->uid, state);
    if (state == 12) {
        moby_set_controller_speed_limits(object, g_trooper_limit_turn_a * 0.00040000002f, g_trooper_limit_turn_b * 0.020000001f,
                      g_trooper_limit_turn_c * 6.981318e-06f, g_trooper_limit_turn_d * 0.0003490659f);
        data->move.turn_braking += data->move.turn_braking;
    } else {
        moby_set_controller_speed_limits(object, g_enemy_anim_limit_turn_a * 0.00040000002f, g_enemy_anim_limit_turn_b * 0.020000001f,
                      g_trooper_limit_turn_c * 6.981318e-06f, g_trooper_limit_turn_d * 0.0003490659f);
        data->move.turn_braking += data->move.turn_braking;
    }
    if ((unsigned)(state-13)<3) {
        data->reaction.speed=0; data->reaction.rise_speed=0; data->reaction.gravity=0; data->reaction.fall_gravity=0; data->reaction.drag=0;
        data->reaction.small_anim=15; data->reaction.big_anim=15; data->reaction.death_anim=15;
        data->reaction.small_top_time=7; data->reaction.small_land_time=19; data->reaction.big_top_time=7; data->reaction.big_land_time=19;
        data->reaction.death_top_time=7; data->reaction.death_land_time=19; data->reaction.no_motion=1;
    } else if (state==16) {
        data->reaction.speed=0.44000003f; data->reaction.rise_speed=0.14000002f; data->reaction.gravity=0.006f;
        data->reaction.fall_gravity=0.012f; data->reaction.drag=0.006f;
        data->reaction.small_anim=18; data->reaction.big_anim=17; data->reaction.death_anim=20;
        data->reaction.small_top_time=5; data->reaction.small_land_time=9; data->reaction.big_top_time=4; data->reaction.big_land_time=7;
        data->reaction.death_top_time=10; data->reaction.death_land_time=17; data->reaction.no_motion=0;
    }
    if ((data->ride_state || (data->path!=-1 && data->path==data->entry_path)) && state!=15) {
        if (object->next_seq!=14) anim_start_blended_pal(object,14,start_frame,blend_time);
    } else if (object->next_seq!=state) anim_start_blended_pal(object,state,start_frame,blend_time);
    { char *partner=data->torso;
    if (partner && *(unsigned char *)(partner + 0x43)!=state) anim_start_blended_pal(partner,state,start_frame,blend_time); }
}
