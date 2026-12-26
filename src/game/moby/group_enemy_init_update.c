#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "pvars/robot.h"
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern int math_random_int_range(int,int);
extern void moby_set_controller_speed_limits(void *,float,float,float,float);
extern int CollLine(void *,void *,int,void *,int);
extern float coll_probe_ground_height_below(void *,int,float);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern void func_002A0F48(void *);
extern void enemy_spawn_child_parts(void *,void *,int,int);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object(void *,void *,int);
extern void group_alert_peers_type_b(void *);
extern int moby_count_group_not_in_state(int,int);
extern int weapon_select_aim_target(void *,int,void *,float,float,int);
extern void group_destroy_attached_parts(void *,void *);
extern void part_spawn_explosion_with_sparks(void *,void *,int,float,float);
extern void SetDeathBits(void *,int,int);
extern void enemy_destroy_child_cleanup_b(void *);
extern float g_coll_ground_height NOT_SDA;
extern int g_moby_group_count MACRO_ADDR;
extern char *g_moby_pool_start MACRO_ADDR;
extern char *g_vec_record_table MACRO_ADDR;
extern char g_camera_eye_state[];
extern unsigned short *g_moby_group_lists[];
/* Sets up the object on its first frame, then every frame handles being hit, alerting group members and falling out of the world. Returns 1 when the object has been removed or finished. */
int group_enemy_init_update(Moby *self)
{
    RobotVars *vars=self->pvars;
    int changed, result;
    float pos[4];
    unsigned short *list;
    Moby *peer_obj;
    RobotVars *peer_vars;
    if (self->state==0) {
        self->scale*=1.1f;
        self->unk_7E|=1;
        vars->info.look_range=FloatToInt(20.0f);
        vars->info.look_height=FloatToInt(16.0f);
        if(math_random_int_below(2)==1) self->flags|=MOBY_MIRRORED;
        vars->approach_angle*=0.017453294f;
        vars->blocks.move=&vars->move;
        vars->blade_angle=0; vars->fall_frames=0; vars->fall_sound=-1;
        qcopy(vars->start_position,self->position);
        vars->blade_speed=8.0f; vars->reaction.state=15; vars->reaction.behavior=5; vars->reaction.bounce=0.4f;
        vars->blades_stop=0; vars->called_help=0;
        vars->reaction.radius=0.5f; vars->reaction.height=0.9f;
        if(vars->falls_away) vars->reaction.radius=0.07f;
        vars->move.radius=0.8f; vars->move.clearance=0.5f;
        vars->move.max_step_up=0.9f; vars->move.max_step_down=0.9f;
        vars->move.max_slope=1.5533432f; vars->move.walk_angle=0.52359885f;
        vars->move.body_turns[0]=&vars->left_turn; vars->move.body_turns[1]=&vars->right_turn;
        vars->move.gravity=0.0055555557f;
        moby_set_controller_speed_limits(self,0.0033333334f,0.10000001f,0.001163553f,0.10471977f);
        qcopy(vars->wander.home,self->position);
        vars->wander.height=1.0f; vars->wander.home_radius=3.0f; vars->wander.hero_radius=10.0f;
        vars->stroll_timer=math_random_int_range(120,700);
        vars->info.morph=1; vars->info.weight=3;
        vars->fall_velocity=0; vars->falling=0; vars->blade_damage=vars->info.damage;
        moby_transform_joint_to_world(self,3,vars->drop_position);
        vars->drop_position[2]+=20.0f;
        moby_transform_joint_to_world(self,3,vars->body_position);
        if(CollLine(vars->body_position,vars->drop_position,0,self,0)) vars->drop_position[2]=g_coll_ground_height;
        if(!vars->starts_high && vars->drop_point==-1) {
            self->position[2]=coll_probe_ground_height_below(self->position,0,0.5f);
            moby_set_state(self,ROBOT_STANDS,ROBOT_IS_CALM);
            if(self->next_seq!=0) anim_start_blended(self,0,0,0);
            if(vars->strolls) {
                moby_set_state(self,ROBOT_STROLLS,ROBOT_IS_CALM);
                if(self->next_seq!=4) anim_start_blended(self,4,0,10);
            }
        } else {
            moby_set_state(self,ROBOT_HANGS,ROBOT_WAITS_TO_DROP);
            if(self->next_seq!=12) anim_start_blended(self,12,0,0);
            self->collision=0; vars->info.aim_height=2.5f;
            vars->hit_box=CreateMoby(0xAB7);
            if(!vars->hit_box) return 1;
            vars->hit_box->update_dist=self->update_dist;
            vars->hit_box->draw_dist=(unsigned short)self->draw_dist;
            vars->hit_box->in_view=1;
            *(long long *)&vars->hit_box->light=*(long long *)&self->light;
            vars->hit_box->flags|=0x41;
            qcopy_nc(vars->hit_box->position,self->position);
            func_002A0F48(vars->hit_box);
        }
        if(vars->drop_point!=-1) {
            moby_set_state(self,ROBOT_STROLLS,ROBOT_IS_CALM);
            qcopy(vars->drop_position,g_vec_record_table+(vars->drop_point<<7)+0x30);
            self->update_dist=128;
        }
        enemy_spawn_child_parts(self,vars->blades,0,2);
    }
    if(self->in_view && fast_vec_dist(self->position,g_camera_eye_state)<24.0f) {
        moby_update_ground_check(self); self->shadow_range=22;
    }
    changed=0; if(vars->info.morph==2) changed=1;
    moby_transform_joint_to_world(self,3,vars->body_position);
    result=moby_apply_damage_to_object(self,&vars->reaction,0);
    if(result || changed) {
        vars->info.aim_height=0.5f;
        if(result==5) { vars->reaction.spin[0]=0; vars->reaction.spin[1]=0.8377582f; }
        group_alert_peers_type_b(self);
        if((result==4 || result==5 || changed) && self->group<=g_moby_group_count && moby_count_group_not_in_state(self->group,-1)>=2) {
            list=g_moby_group_lists[self->group];
            for (;;) {
                peer_obj=g_moby_pool_start+((*list&0x7FFF)<<8);
                if (peer_obj->oclass==0xB0A) {
                    peer_vars=peer_obj->pvars;
                    if (!peer_vars->may_fight) { peer_vars->may_fight=1; break; }
                } else if (peer_obj->oclass==0xB0B) {
                    peer_vars=peer_obj->pvars;
                    if (!peer_vars->may_fight) { peer_vars->may_fight=1; goto done1; }
                }
                if ((short)*list++<0) goto done1;
            }
            done1:;
        }
    }
    qcopy(pos,self->position);
    if(self->position[2]-coll_probe_ground_height_below(pos,0,0.5f)>20.0f && self->group<=g_moby_group_count && !vars->called_help) {
        vars->called_help=1;
        if(moby_count_group_not_in_state(self->group,-1)>=2) {
            list=g_moby_group_lists[self->group];
            for (;;) {
                peer_obj=g_moby_pool_start+((*list&0x7FFF)<<8);
                if (peer_obj->oclass==0xB0A) {
                    peer_vars=peer_obj->pvars;
                    if (!peer_vars->may_fight) { peer_vars->may_fight=1; break; }
                } else if (peer_obj->oclass==0xB0B) {
                    peer_vars=peer_obj->pvars;
                    if (!peer_vars->may_fight) { peer_vars->may_fight=1; goto done2; }
                }
                if ((short)*list++<0) goto done2;
            }
            done2:;
        }
    }
    if(vars->falls_away && self->position[0]<170.7f && self->behavior!=ROBOT_FALLS_AWAY) moby_set_state(self,ROBOT_DROPS_OUT,ROBOT_FALLS_AWAY);
    vars->target_near=weapon_select_aim_target(self,vars->near_area,0,vars->near_range,10.0f,0);
    vars->target_far=weapon_select_aim_target(self,vars->far_area,0,vars->far_range,10.0f,0);
    if(self->position[2]<90.0f) {
        group_destroy_attached_parts(self,vars->blades);
        part_spawn_explosion_with_sparks(self,self->position,-1,0.5f,13.0f);
        SetDeathBits(self,0,3);
        return 1;
    }
    if(changed) {enemy_destroy_child_cleanup_b(self); return 1;}
    return 0;
}
