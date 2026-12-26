#include "names.h"
/* func_PAL_00326010, the PAL copy of func_003248A8: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_002B0ED8 becomes func_PAL_002B1A50; rename func_002AC728 becomes func_PAL_002AD288; rename func_002A6C58 becomes func_PAL_002A7650. */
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
extern void anim_start_blended_pal(void *,int,int,int);
extern void func_002A0F48(void *);
extern void enemy_spawn_child_parts(void *,void *,int,int);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void group_alert_peers_type_b(void *);
extern int moby_count_group_not_in_state(int,int);
extern int weapon_select_aim_target(void *,int,void *,float,float,int);
extern void group_destroy_attached_parts(void *,void *);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern void SetDeathBits_pal(void *,int,int);
extern void enemy_destroy_child_cleanup_b(void *);
extern float g_coll_ground_height NOT_SDA;
extern int g_moby_group_count MACRO_ADDR;
extern char *g_moby_pool_start MACRO_ADDR;
extern char *g_vec_record_table MACRO_ADDR;
extern char g_camera_eye_state[];
extern unsigned short *g_moby_group_lists[];
/* Sets up the object on its first frame, then every frame handles being hit, alerting group members and falling out of the world. Returns 1 when the object has been removed or finished (PAL: 50 Hz timings). */
int group_enemy_init_update_pal(Moby *self)
{
    char *data=self->pvars;
    int changed, result;
    float pos[4];
    unsigned short *list;
    Moby *peer;
    char *pd;
    if (self->state==0) {
        self->scale*=1.1f;
        self->unk_7E|=1;
        *(unsigned char *)(data + 0x48)=FloatToInt(20.0f);
        *(unsigned char *)(data + 0x4A)=FloatToInt(16.0f);
        if(math_random_int_below(2)==1) self->flags|=0x8000;
        *(float *)(data + 0x284)*=0.017453294f;
        *(char **)(data + 0x18)=data+0x110;
        *(int *)(data + 0x2AC)=0; *(int *)(data + 0x2BC)=0; *(int *)(data + 0x2C0)=-1;
        qcopy(data+0x520,self->position);
        *(float *)(data + 0x2E8)=8.0f; *(unsigned char *)(data + 0x70)=15; *(int *)(data + 0xA8)=5; *(float *)(data + 0x9C)=0.4f;
        *(int *)(data + 0x2C4)=0; *(int *)(data + 0x2C8)=0;
        *(float *)(data + 0x90)=0.5f; *(float *)(data + 0x94)=0.9f;
        if(*(int *)(data + 0x2EC)) *(float *)(data + 0x90)=0.07f;
        *(float *)(data + 0x110)=0.8f; *(float *)(data + 0x114)=0.5f;
        *(float *)(data + 0x118)=0.9f; *(float *)(data + 0x11C)=0.9f;
        *(float *)(data + 0x120)=1.5533432f; *(float *)(data + 0x140)=0.52359885f;
        *(char **)(data + 0x158)=data+0x530; *(char **)(data + 0x15C)=data+0x5B0;
        *(float *)(data + 0x13C)=0.008f;
        moby_set_controller_speed_limits(self,0.0048f,0.120000005f,0.0016755164f,0.12566373f);
        qcopy(data+0x200,self->position);
        *(float *)(data + 0x210)=1.0f; *(float *)(data + 0x21C)=3.0f; *(float *)(data + 0x220)=10.0f;
        *(int *)(data + 0x2D8)=math_random_int_range(100,583);
        *(unsigned char *)(data + 0x2E)=1; *(unsigned char *)(data + 0x28)=3;
        *(int *)(data + 0x280)=0; *(int *)(data + 0x2E4)=0; *(float *)(data + 0x2CC)=*(unsigned char *)(data + 0x34);
        moby_transform_joint_to_world(self,3,data+0x300);
        *(float *)(data + 0x308)+=20.0f;
        moby_transform_joint_to_world(self,3,data+0x310);
        if(CollLine(data+0x310,data+0x300,0,self,0)) *(float *)(data + 0x308)=g_coll_ground_height;
        if(!*(int *)(data + 0x27C) && *(int *)(data + 0x288)==-1) {
            self->position[2]=coll_probe_ground_height_below(self->position,0,0.5f);
            moby_set_state(self,1,0);
            if(self->next_seq!=0) anim_start_blended_pal(self,0,0,0);
            if(*(int *)(data + 0x2DC)) {
                moby_set_state(self,2,0);
                if(self->next_seq!=4) anim_start_blended_pal(self,4,0,8);
            }
        } else {
            moby_set_state(self,3,2);
            if(self->next_seq!=12) anim_start_blended_pal(self,12,0,0);
            self->collision=0; *(float *)(data + 0x30)=2.5f;
            *(char **)(data + 0x2E0)=CreateMoby(0xAB7);
            if(!*(char **)(data + 0x2E0)) return 1;
            *(unsigned char *)(*(char **)(data + 0x2E0) + 0x30)=self->update_dist;
            *(unsigned short *)(*(char **)(data + 0x2E0) + 0x32)=(unsigned short)self->draw_dist;
            *(unsigned char *)(*(char **)(data + 0x2E0) + 0x31)=1;
            *(long long *)(*(char **)(data + 0x2E0)+0x38)=(long long)self->light;
            *(unsigned short *)(*(char **)(data + 0x2E0) + 0x34)|=0x41;
            qcopy_nc(*(char **)(data + 0x2E0)+0x10,self->position);
            func_002A0F48(*(char **)(data + 0x2E0));
        }
        if(*(int *)(data + 0x288)!=-1) {
            moby_set_state(self,2,0);
            qcopy(data+0x300,g_vec_record_table+(*(int *)(data + 0x288)<<7)+0x30);
            self->update_dist=128;
        }
        enemy_spawn_child_parts(self,data+0x2A0,0,2);
    }
    if(self->in_view && fast_vec_dist(self->position,g_camera_eye_state)<24.0f) {
        moby_update_ground_check(self); self->shadow_range=22;
    }
    changed=0; if(*(unsigned char *)(data + 0x2E)==2) changed=1;
    moby_transform_joint_to_world(self,3,data+0x310);
    result=moby_apply_damage_to_object_pal(self,data+0x60,0);
    if(result || changed) {
        *(float *)(data + 0x30)=0.5f;
        if(result==5) { *(int *)(data + 0xF0)=0; *(float *)(data + 0xF4)=1.0053098f; }
        group_alert_peers_type_b(self);
        if((result==4 || result==5 || changed) && self->group<=g_moby_group_count && moby_count_group_not_in_state(self->group,-1)>=2) {
            list=g_moby_group_lists[self->group];
            for (;;) {
                peer=g_moby_pool_start+((*list&0x7FFF)<<8);
                if (peer->oclass==0xB0A) {
                    pd=peer->pvars;
                    if (!*(int *)(pd + 0x294)) { *(int *)(pd + 0x294)=1; break; }
                } else if (peer->oclass==0xB0B) {
                    pd=peer->pvars;
                    if (!*(int *)(pd + 0x294)) { *(int *)(pd + 0x294)=1; goto done1; }
                }
                if ((short)*list++<0) goto done1;
            }
            done1:;
        }
    }
    qcopy(pos,self->position);
    if(self->position[2]-coll_probe_ground_height_below(pos,0,0.5f)>20.0f && self->group<=g_moby_group_count && !*(int *)(data + 0x2C8)) {
        *(int *)(data + 0x2C8)=1;
        if(moby_count_group_not_in_state(self->group,-1)>=2) {
            list=g_moby_group_lists[self->group];
            for (;;) {
                peer=g_moby_pool_start+((*list&0x7FFF)<<8);
                if (peer->oclass==0xB0A) {
                    pd=peer->pvars;
                    if (!*(int *)(pd + 0x294)) { *(int *)(pd + 0x294)=1; break; }
                } else if (peer->oclass==0xB0B) {
                    pd=peer->pvars;
                    if (!*(int *)(pd + 0x294)) { *(int *)(pd + 0x294)=1; goto done2; }
                }
                if ((short)*list++<0) goto done2;
            }
            done2:;
        }
    }
    if(*(int *)(data + 0x2EC) && self->position[0]<170.7f && self->behavior!=6) moby_set_state(self,16,6);
    *(int *)(data + 0x258)=weapon_select_aim_target(self,*(int *)(data + 0x250),0,*(float *)(data + 0x268),10.0f,0);
    *(int *)(data + 0x25C)=weapon_select_aim_target(self,*(int *)(data + 0x254),0,*(float *)(data + 0x26C),10.0f,0);
    if(self->position[2]<90.0f) {
        group_destroy_attached_parts(self,data+0x2A0);
        part_spawn_explosion_with_sparks_pal(self,self->position,-1,0.5f,13.0f);
        SetDeathBits_pal(self,0,3);
        return 1;
    }
    if(changed) {enemy_destroy_child_cleanup_b(self); return 1;}
    return 0;
}
