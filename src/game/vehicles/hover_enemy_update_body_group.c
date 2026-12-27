#include "common.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/hover_enemy.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"
extern void hover_enemy_init(void *), hover_enemy_alert_group(void *), group_pick_nearest_target(void *);
extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern intCollLine(void *,void *,int,void *,int);
extern CameraSystem g_camera;
extern Vec4 g_zero_vector MACRO_ADDR;
extern int g_moby_group_count MACRO_ADDR;
extern short *g_moby_group_lists[];
extern Moby *g_moby_pool_start MACRO_ADDR;
/* Handles the enemy's body each frame: ground checks, damage, waking its group mates and picking a target. */
void hover_enemy_update_body_group(Moby *self)
{
    float matrix[16];
    float a[4],b[4];
    HoverEnemyVars *vars=self->pvars;
    float height;
    int result,kind,mode;
    short *list;
    Moby *moby;
    if(self->state==0) hover_enemy_init(self);
    if(self->in_view && fast_vec_dist(self->position,(char *)g_camera.pos)<24.0f) {
        moby_update_ground_check(self);
        self->shadow_range=22;
    }
    moby_transform_joint_to_world(self,0,vars->joint_0);
    moby_transform_joint_to_world(self,1,vars->joint_1);
    moby_transform_joint_to_world(self,2,vars->joint_2);
    moby_transform_joint_point(self,3,matrix);
    vec_clear_128(vars->muzzle);
    vars->muzzle[2]=0.0f;
    vars->muzzle[0]=0.25f;
    transform_vector(vars->muzzle,vars->muzzle,matrix);
    FastVecAdd(vars->muzzle,vars->muzzle,matrix+12);
    result=moby_apply_damage_to_object(self,&vars->reaction,0);
    height=coll_probe_ground_height_below(self->position,0,0.5f);
    if(height==0.0f || self->position[2]-height>20.0f) {
        if(vars->reaction.phase==1) {
            if(self->flags&MOBY_OWN_MATRIX) {
                mat_get_euler_angles(self->rot_rows,self->rot);
                self->flags&=~MOBY_OWN_MATRIX;
            }
            qcopy(a,&g_zero_vector);
            a[2]+=0.5f;
            moby_rotate_about_point(self,a,0.05f,0.05f,0.0f);
        }
    } else {
        qcopy(a,self->position);
        qcopy(b,self->position);
        b[2]-=1.0f;
        if(CollLine(a,b,0,self,0)) {
            kind=GetCollHitMaterial();
            if(kind==1 || kind==11) {
                SetDeathBits(self,0,3);
                DeleteMoby(self);
                return;
            }
        }
    }
    if(result) {
        if(result==5) {
            vars->reaction.spin[0]=0;
            vars->reaction.spin[1]=PER_SEC(DEG(2880));
        }
        hover_enemy_alert_group(self);
        group_pass_lead_token(self);
        if((result==4 || result==5) && g_moby_group_count>=self->group && moby_count_group_not_in_state(self->group,-1)>=2) {
            list=g_moby_group_lists[self->group];
            do {
                moby=&g_moby_pool_start[*list&0x7FFF];
                if(moby->oclass==MOBY_CLASS_SHOOTING_ENEMY && *(int *)((u8 *)(moby->pvars) + 0x2A4)==0) {
                    *(int *)((u8 *)(moby->pvars) + 0x2A4)=1;
                    break;
                }
            } while(*list++>=0);
        }
    }
    weapon_select_aim_target(self, vars->sight_area, 0.0f, 0.0f, 0, 0);
    mode=self->state;
    if(mode!=3 && mode!=12 && mode!=13 && mode!=14 && mode!=16 && vars->takes_turns && vars->aim.moby==g_hero.moby)
        group_pick_nearest_target(self);
}
