#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/hover_enemy.h"
#include "structs/hero.h"
extern void hover_enemy_init_pal(void *), moby_update_ground_check(void *), moby_transform_joint_point(void *,int,void *), vec_clear_128(void *), transform_vector(void *,void *,void *), FastVecAdd(void *,void *,void *), mat_get_euler_angles(void *,void *), moby_rotate_about_point(void *,void *,float,float,float), SetDeathBits_pal(void *,int,int), DeleteMoby(void *), hover_enemy_alert_group(void *), group_pick_nearest_target(void *);
extern int weapon_select_aim_target(void *,int,int,int,float,float);
extern float fast_vec_dist(void *,void *),coll_probe_ground_height_below(void *,int,float);
extern int moby_apply_damage_to_object_pal(void *,void *,int),CollLine(void *,void *,int,void *,int),moby_count_group_not_in_state(int,int);
extern int GetCollHitMaterial(void);
extern int group_pass_lead_token(void *);
extern char g_camera_eye_state[];
extern char g_default_effect_vector[16] MACRO_ADDR;
extern int g_moby_group_count MACRO_ADDR;
extern short *g_moby_group_lists[];
extern char *g_moby_pool_start MACRO_ADDR;

/* Per-frame body update of the hovering enemy: ground checks, damage reactions and alerting its group (PAL build). */
void hover_enemy_update_body_group_pal(Moby *self)
{
    float matrix[16];
    float pos_a[4],pos_b[4];
    HoverEnemyVars *data=self->pvars;
    float height;
    int result,kind,mode;
    short *list;
    Moby *other;
    if(self->state==0) hover_enemy_init_pal(self);
    if(self->in_view && fast_vec_dist(self->position,g_camera_eye_state)<24.0f) {
        moby_update_ground_check(self);
        self->shadow_range=22;
    }
    moby_transform_joint_to_world(self,0,data->joint_0);
    moby_transform_joint_to_world(self,1,data->joint_1);
    moby_transform_joint_to_world(self,2,data->joint_2);
    moby_transform_joint_point(self,3,matrix);
    vec_clear_128(data->muzzle);
    data->muzzle[2]=0.0f;
    data->muzzle[0]=0.25f;
    transform_vector(data->muzzle,data->muzzle,matrix);
    FastVecAdd(data->muzzle,data->muzzle,matrix+12);
    result=moby_apply_damage_to_object_pal(self,&data->reaction,0);
    height=coll_probe_ground_height_below(self->position,0,0.5f);
    if(height==0.0f || self->position[2]-height>20.0f) {
        if(data->reaction.phase==1) {
            if(self->flags&MOBY_OWN_MATRIX) {
                mat_get_euler_angles(self->rot_rows,self->rot);
                self->flags&=~MOBY_OWN_MATRIX;
            }
            qcopy(pos_a,g_default_effect_vector);
            pos_a[2]+=0.5f;
            moby_rotate_about_point(self,pos_a,0.05f,0.05f,0.0f);
        }
    } else {
        qcopy(pos_a,self->position);
        qcopy(pos_b,self->position);
        pos_b[2]-=1.0f;
        if(CollLine(pos_a,pos_b,0,self,0)) {
            kind=GetCollHitMaterial();
            if(kind==1 || kind==11) {
                SetDeathBits_pal(self,0,3);
                DeleteMoby(self);
                return;
            }
        }
    }
    if(result) {
        if(result==5) {
            data->reaction.spin[0]=0;
            data->reaction.spin[1]=1.0053098f;
        }
        hover_enemy_alert_group(self);
        group_pass_lead_token(self);
        if((result==4 || result==5) && g_moby_group_count>=self->group && moby_count_group_not_in_state(self->group,-1)>=2) {
            list=g_moby_group_lists[self->group];
            do {
                other=g_moby_pool_start+((*list&0x7FFF)<<8);
                if(other->oclass==0x9B4 && *(int *)((u8 *)((char *)other->pvars) + 0x2A4)==0) {
                    *(int *)((u8 *)((char *)other->pvars) + 0x2A4)=1;
                    goto done_list;
                }
            } while(*list++>=0);
        }
    }
done_list:
    weapon_select_aim_target(self,data->sight_area,0,0,0.0f,0.0f);
    mode=self->state;
    if(mode!=3 && mode!=12 && mode!=13 && mode!=14 && mode!=16 && data->takes_turns && data->aim.moby==g_hero.moby)
        group_pick_nearest_target(self);
}
