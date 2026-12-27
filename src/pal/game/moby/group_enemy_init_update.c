#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
/* group_enemy_init_update_pal, the PAL copy of group_enemy_init_update: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename moby_apply_damage_to_object becomes moby_apply_damage_to_object_pal; rename part_spawn_explosion_with_sparks becomes part_spawn_explosion_with_sparks_pal; rename SetDeathBits becomes SetDeathBits_pal. */
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/robot.h"
extern void anim_start_blended_pal(void *,int,int,int);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void group_alert_peers_type_b(void *);
extern int weapon_select_aim_target(void *,int,void *,float,float,int);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern void SetDeathBits_pal(void *,int,int);
extern void enemy_destroy_child_cleanup_b(void *);
extern CollisionHit g_collision_hit NOT_SDA;
extern int g_moby_group_count MACRO_ADDR;
extern Moby *g_moby_pool_start MACRO_ADDR;
extern char *g_cuboids MACRO_ADDR;
extern CameraSystem g_camera;
extern unsigned short *g_moby_group_lists[];
/* Sets up the object on its first frame, then every frame handles being hit, alerting group members and falling out of the world. Returns 1 when the object has been removed or finished (PAL: 50 Hz timings). */
int group_enemy_init_update_pal(Moby *self)
{
    RobotVars *data=self->pvars;
    int changed, result;
    float pos[4];
    unsigned short *list;
    Moby *peer;
    char *pd;
    if (self->state==0) {
        self->scale*=1.1f;
        self->unk_7E|=1;
        data->info.look_range=FloatToInt(20.0f);
        data->info.look_height=FloatToInt(16.0f);
        if(math_random_int_below(2)==1) self->flags|=0x8000;
        data->approach_angle*=DEG(1);
        data->blocks.move=((char *)&data->move.radius);
        data->blade_angle=0; data->fall_frames=0; data->fall_sound=-1;
        qcopy(data->start_position,self->position);
        data->blade_speed=8.0f; data->reaction.state=15; data->reaction.behavior=5; data->reaction.bounce=0.4f;
        data->blades_stop=0; data->called_help=0;
        data->reaction.radius=0.5f; data->reaction.height=0.9f;
        if(data->falls_away) data->reaction.radius=0.07f;
        data->move.radius=0.8f; data->move.clearance=0.5f;
        data->move.max_step_up=0.9f; data->move.max_step_down=0.9f;
        data->move.max_slope=DEG(89); data->move.walk_angle=DEG(30);
        data->move.body_turns[0]=((char *)&data->left_turn.manip.joint); data->move.body_turns[1]=((char *)&data->right_turn.manip.joint);
        data->move.gravity=0.008f;
        moby_set_controller_speed_limits(self,PAL_ACCEL(0.0033333334f),0.120000005f,PAL_ACCEL(DEG_PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(360))));
        qcopy(data->wander.home,self->position);
        data->wander.height=1.0f; data->wander.home_radius=3.0f; data->wander.hero_radius=10.0f;
        data->stroll_timer=math_random_int_range(100,583);
        data->info.morph=1; data->info.weight=3;
        data->fall_velocity=0; data->falling=0; data->blade_damage=data->info.damage;
        moby_transform_joint_to_world(self,3,data->drop_position);
        data->drop_position[2]+=20.0f;
        moby_transform_joint_to_world(self,3,data->body_position);
        if(CollLine(data->body_position,data->drop_position,0,self,0)) data->drop_position[2]=g_collision_hit.point.f[2];
        if(!data->starts_high && data->drop_point==-1) {
            self->position[2]=coll_probe_ground_height_below(self->position,0,0.5f);
            moby_set_state(self,1,0);
            if(self->next_seq!=0) anim_start_blended_pal(self,0,0,0);
            if(data->strolls) {
                moby_set_state(self,2,0);
                if(self->next_seq!=4) anim_start_blended_pal(self,4,0,8);
            }
        } else {
            moby_set_state(self,3,2);
            if(self->next_seq!=12) anim_start_blended_pal(self,12,0,0);
            self->collision=0; data->info.aim_height=2.5f;
            data->hit_box=CreateMoby(0xAB7);
            if(!data->hit_box) return 1;
            data->hit_box->update_dist=self->update_dist;
            data->hit_box->draw_dist=(unsigned short)self->draw_dist;
            data->hit_box->in_view=1;
            data->hit_box->light=(long long)self->light;
            data->hit_box->flags|=0x41;
            qcopy_nc(data->hit_box->position,self->position);
            refresh_moby_spatial_bounds(data->hit_box);
        }
        if(data->drop_point!=-1) {
            moby_set_state(self,2,0);
            qcopy(data->drop_position,g_cuboids+(data->drop_point<<7)+0x30);
            self->update_dist=128;
        }
        enemy_spawn_child_parts(self,data->blades,0,2);
    }
    if(self->in_view && fast_vec_dist(self->position,(char *)g_camera.pos)<24.0f) {
        moby_update_ground_check(self); self->shadow_range=22;
    }
    changed=0; if(data->info.morph==2) changed=1;
    moby_transform_joint_to_world(self,3,data->body_position);
    result=moby_apply_damage_to_object_pal(self,&data->reaction.fade.timer,0);
    if(result || changed) {
        data->info.aim_height=0.5f;
        if(result==5) { *(int *)data->reaction.spin=0; data->reaction.spin[1]=PAL_SPEED(PER_SEC(DEG(2880))); }
        group_alert_peers_type_b(self);
        if((result==4 || result==5 || changed) && self->group<=g_moby_group_count && moby_count_group_not_in_state(self->group,-1)>=2) {
            list=g_moby_group_lists[self->group];
            for (;;) {
                peer=&g_moby_pool_start[*list&0x7FFF];
                if (peer->oclass==MOBY_CLASS_FLYING_ENEMY) {
                    pd=peer->pvars;
                    if (!*(int *)(pd + 0x294)) { *(int *)(pd + 0x294)=1; break; }
                } else if (peer->oclass==MOBY_CLASS_ROBOT) {
                    pd=peer->pvars;
                    if (!*(int *)(pd + 0x294)) { *(int *)(pd + 0x294)=1; goto done1; }
                }
                if ((short)*list++<0) break;
            }
            done1:;
        }
    }
    qcopy(pos,self->position);
    if(self->position[2]-coll_probe_ground_height_below(pos,0,0.5f)>20.0f && self->group<=g_moby_group_count && !data->called_help) {
        data->called_help=1;
        if(moby_count_group_not_in_state(self->group,-1)>=2) {
            list=g_moby_group_lists[self->group];
            for (;;) {
                peer=&g_moby_pool_start[*list&0x7FFF];
                if (peer->oclass==MOBY_CLASS_FLYING_ENEMY) {
                    pd=peer->pvars;
                    if (!*(int *)(pd + 0x294)) { *(int *)(pd + 0x294)=1; break; }
                } else if (peer->oclass==MOBY_CLASS_ROBOT) {
                    pd=peer->pvars;
                    if (!*(int *)(pd + 0x294)) { *(int *)(pd + 0x294)=1; goto done2; }
                }
                if ((short)*list++<0) break;
            }
            done2:;
        }
    }
    if(data->falls_away && self->position[0]<170.7f && self->behavior!=6) moby_set_state(self,16,6);
    data->target_near=weapon_select_aim_target(self,data->near_area,0,data->near_range,10.0f,0);
    data->target_far=weapon_select_aim_target(self,data->far_area,0,data->far_range,10.0f,0);
    if(self->position[2]<90.0f) {
        group_destroy_attached_parts(self,data->blades);
        part_spawn_explosion_with_sparks_pal(self,self->position,-1,0.5f,13.0f);
        SetDeathBits_pal(self,0,3);
        return 1;
    }
    if(changed) {enemy_destroy_child_cleanup_b(self); return 1;}
    return 0;
}
