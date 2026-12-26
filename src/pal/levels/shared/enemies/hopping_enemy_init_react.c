#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/hopping_enemy.h"
extern int g_robot_kill_counter[3] __attribute__((sda));
extern int g_hero_l12_lock_flag __attribute__((sda));
extern char *g_hopping_enemy_vertex_table[3] __attribute__((sda));
extern char g_hopping_enemy_target_pos[16] __attribute__((sda));
extern char g_hero_prev_position[];
extern float g_hopping_enemy_hop_rate __attribute__((sda));
extern int FloatToInt(float);
extern float fast_vec_dist(void *, void *);
extern float coll_get_ground_distance_below(void *, void *, void *);
extern void DeleteMoby(void *);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float math_random_angle(void);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void hopping_enemy_alert_group(void *);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
extern void gravity_get_up_direction(void *, void *, int);

/* Sets up the hopping enemy on its first frame, then handles its hit reactions and its distance check to the hero. */
void hopping_enemy_init_react_pal(Moby *obj) {
    HoppingEnemyVars *vars = obj->pvars;
    int result;

    if (!obj->state) {
        if (g_robot_kill_counter[0] == 2 && obj->position[2] > 400.0f) {
            if (!g_hero_l12_lock_flag) return;
            coll_get_ground_distance_below(obj->position,obj,obj->position);
            vars->on_sphere=1;
            obj->ray_collision=3;
            obj->flags|=0x100;
            vars->reaction.min_height=fast_vec_dist(obj->position,g_hopping_enemy_target_pos)-1.5f;
        } else {
            obj->ray_collision=12;
            vars->reaction.min_height=obj->position[2]-1.0f;
        }
        if (vars->area==-1) { DeleteMoby(obj); return; }
        { char *v=g_hopping_enemy_vertex_table[0]+vars->area*0x30;
        if (*(short *)((u8 *)v + 0x30)) {
            vars->area_path=*(int *)((u8 *)*(char **)((u8 *)v + 0x3C) + 0);
            vars->move.area_path=vars->area_path;
        } else vars->area_path=-1; }
        vars->size=math_random_float_range(1.0f,1.3329999446868896f);
        obj->scale=obj->pclass->scale*vars->size;
        vars->info.look_range=FloatToInt(15.0f);
        vars->info.look_height=FloatToInt(6.4f);
        vars->reaction.state=11; vars->reaction.behavior=3;
        vars->reaction.radius=0.2f; vars->reaction.height=0.2f; vars->reaction.bounce=0.4f;
        if(vars->area!=-1) {
            char *v=g_hopping_enemy_vertex_table[0]+(vars->area*0x30+0x20);
            if(v && *(short *)((u8 *)v + 0x10)>0) vars->reaction.area_path=*(int *)((u8 *)*(char **)((u8 *)v + 0x1C) + 0);
        }
        vars->info.weight=3;
        vars->info.aim_height=0.3330000042915344f;
        vars->move.arrive_distance=0.05f;
        vars->move.clearance=vars->size*0.2f;
        vars->move.radius=vars->size*0.3f;
        vars->move.max_step_down=vars->move.max_step_up=0.4f;
        vars->move.max_slope=1.5707964897155762f;
        vars->move.walk_angle=0.523598849773407f;
        vars->move.flags|=0x280;
        { float angle=math_random_signed_float_range(18.0f,22.0f);
        vars->move.walk_anim=7; vars->move.run_anim=6; vars->move.weave_min_frames=100; vars->move.weave_max_frames=150;
        vars->move.weave_angle=angle*0.01745329424738884f;
        vars->move.max_anim_speed=3.0f; vars->move.anim_base_speed=g_hopping_enemy_hop_rate*0.020000001f; }
        vars->phase=math_random_angle();
        if(vars->stays_in_path) {
            obj->collision=0; obj->flags=(obj->flags|0x41)&0xEFFF;
            moby_set_state(obj,13,4);
            if(obj->next_seq!=10) anim_start_blended_pal(obj,10,0,0);
        } else {
            moby_set_state(obj,HOPPING_ENEMY_STANDS,HOPPING_ENEMY_IS_CALM);
            if(obj->next_seq) anim_start_blended_pal(obj,0,0,0);
        }
        qcopy(vars->home,obj->position);
    }
    if(obj->in_view && fast_vec_dist(obj->position,g_hero_prev_position)<24.0f) {
        moby_update_ground_check(obj); obj->shadow_range=22;
    }
    result=moby_apply_damage_to_object_pal(obj,&vars->reaction,0);
    if(result) {
        hopping_enemy_alert_group(obj);
        if(result>=4) moby_set_state(obj,HOPPING_ENEMY_EXPLODES,-1);
    }
    if((unsigned)(obj->behavior-3)>=2)
        vars->sees_hero=weapon_select_aim_target(obj,vars->area,0,0,16.0f,0.0f);
    if(vars->on_sphere) gravity_get_up_direction(obj->position,vars->up,0);
}
