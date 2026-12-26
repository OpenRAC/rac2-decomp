#include "names.h"
/* func_PAL_L22_004123B0, the PAL copy of func_L22_0040D638: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_002B0ED8 becomes func_PAL_002B1A50; scale D_L22_001B119C. */
#include "common.h"
#include "pvars/flying_enemy.h"
#include "structs/moby.h"

typedef union { unsigned int q __attribute__((mode(TI))); float f[4]; } Vec;
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int math_random_int_below(int);
extern void gravity_get_up_direction(void *,void *,int);
extern void moby_set_controller_speed_limits(void *,float,float,float,float);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern int coll_test_point(void *,int,int,float);
extern int lane_pick_random_point_away_from_ship(void *,int,float);
extern void arena_push_point_out(void *,float);
extern float fast_vec_dist(void *,void *);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void vec_negate_and_forward(void *,void *,int);
extern char *g_space_ship_owner_moby;
extern short g_space_ship_mode;
extern int g_flying_enemy_spawn_count, g_flying_enemy_spawn_blocked;
extern char g_flying_enemy_target_point[], g_flying_enemy_home_point[];
extern float g_enemy_random_scale;
extern int g_flyer_default_state __attribute__((sda));
extern char *g_collision_l22_hit __attribute__((section(".data")));
/* Updates a flying enemy: sets it up, picks a random point to fly to, respawns it at the home point when far away and refreshes its facing. (PAL: 50 Hz timings) */
void flying_enemy_update_states_pal(Moby *moby) {
    Vec offset;
    int state = moby->state;
    FlyingEnemyVars *vars = moby->pvars;
    if (state == 0) {
        moby->draw_dist=80; moby->update_dist=255; moby->flags|=0x100;
        vars->reaction.state=5; vars->reaction.behavior=3;
        vars->reaction.bounce=0.15f; vars->reaction.radius=0.5f; vars->reaction.height=0.5f;
        if (vars->info.max_health==0) { vars->info.max_health=1; vars->info.health=1.0f; }
        vars->move.flags|=5;
        vars->move.arrive_distance=0.5f; vars->move.clearance=-7.0f; vars->move.radius=7.0f;
        vars->move.max_step_up=0.4f; vars->move.max_step_down=0.4f;
        vars->move.max_slope=1.5707964897155762f;
        vars->move.walk_angle=1.5533431768417358f;
        moby_set_controller_speed_limits(moby,0.0096f,0.24000001f,0.0025132746f,0.25132746f);
        vars->ship_mode=0; vars->has_crashed=1; moby->collision=0;
        moby->flags=(moby->flags|0x41)&0xefff;
        moby_set_state(moby,1,4);
    } else if (state == 1) {
        if (g_space_ship_owner_moby) {
            moby_set_state(moby,6,4);
            if (math_random_int_below(2)) {
                vars->reaction.flags=0;
                moby->flags=(moby->flags&0xffbe)|0x1000;
                moby->collision=moby->pclass->collision;
                lane_pick_random_point_away_from_ship(moby->position,1,7.2f);
                if (coll_test_point(moby->position,1,0,3.0f) && *(short *)((u8 *)g_collision_l22_hit + 0xaa)==0xedd && *(unsigned char *)((u8 *)g_collision_l22_hit + 0x20)!=6) {
                    char *axis=(char *)moby+0xc0+16*math_random_int_below(2);
                    float scale;
                    if (math_random_int_below(2)) scale=g_enemy_random_scale;
                    else scale=-g_enemy_random_scale;
                    FastVecScale(&offset,axis,scale);
                    FastVecAdd(moby->position,moby->position,&offset);
                    arena_push_point_out(moby->position,7.2f);
                }
                qcopy(vars->target,moby->position);
                vars->mode=0;
                moby_set_state(moby,2,0);
                if (moby->next_seq!=1) anim_start_blended_pal(moby,1,0,0);
            } else vars->mode=state;
        }
    } else if (g_space_ship_mode==2) {
        if ((*(unsigned short *)((u8 *)g_space_ship_owner_moby + 0x34)^1)&1) {
            float distance;
            if (state == 6) goto respawn;
            {
                distance=fast_vec_dist(g_flying_enemy_target_point,moby->position);
                if (moby->state!=6 && distance<55.0f) vars->ship_mode=g_space_ship_mode;
            }
            if (moby->state==6 || distance>55.0f) {
respawn:
                if (g_flying_enemy_spawn_count<16 && !g_flying_enemy_spawn_blocked) {
                    g_flying_enemy_spawn_count++;
                    vars->reaction.flags=0;
                    moby->flags=(moby->flags&0xffbe)|0x1000;
                    moby->collision=moby->pclass->collision;
                    qcopy(moby->position,g_flying_enemy_home_point);
                    moby_set_state(moby,8,5);
                    g_flying_enemy_spawn_blocked=(((int)(g_flyer_default_state) * 5 + 2) / 6);
                    vars->ship_mode=g_space_ship_mode;
                }
            }
        }
    }
    if (moby->state!=6) {
        moby->scale=moby->pclass->scale*0.4f;
        moby_apply_damage_to_object_pal(moby,&vars->reaction.fade.timer,0);
        gravity_get_up_direction(moby->position,vars->up,0);
        vec_negate_and_forward(moby->rot_rows,vars->up,0);
    }
}
