#include "names.h"
/* func_PAL_00322DA0, the PAL copy of func_003216E8: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_002B0ED8 becomes func_PAL_002B1A50; rename func_002AC728 becomes func_PAL_002AD288; rename func_002A6C58 becomes func_PAL_002A7650; expr 0.004166667f becomes 0.006f; expr 0.06666667f becomes 0.080000006f; expr 0.008333334f becomes 0.012f; expr 0.13333334f becomes 0.16000001f. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/robot.h"

/* Camera position used by the facing-vector helpers. */
/* func_0031F210 is in 0031F210-ribbon.c. */

/* func_0031FC28 is in 0031F210-pickup-g8.c. */

/* func_003202E8 is in 0031F210-g8.c. */

extern void moby_set_state(unsigned char *, unsigned char, int);
extern void func_002A0F48(void *);
extern void group_alert_peers_type_a(char *);
extern void robot_destroy_child_cleanup(char *);
extern void vec_clear_128(void *);
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern int CollLine(void *, void *, int, char *, int);
extern float coll_probe_ground_height_below(void *, int, float);
extern void anim_start_blended_pal(char *, int, int, int);
extern int moby_count_group_not_in_state(int, int);
extern int weapon_select_aim_target(char *, int, float, float, int, int);
extern void part_spawn_explosion_with_sparks_pal(char *, void *, int, float, float);
extern void SetDeathBits_pal(char *, int, int);
extern void moby_update_ground_check(char *);
extern void moby_transform_joint_point(char *, int, float *);
extern void transform_vector(void *, void *, void *);
extern void FastVecAdd(float *, float *, float *);
extern int moby_apply_damage_to_object_pal(char *, void *, int);
extern float fast_vec_dist(void *, void *);
extern float g_coll_hit_position[];
extern char *g_vec_record_table MACRO_ADDR;
extern char g_camera_eye_state[];
extern int g_moby_group_count MACRO_ADDR;
extern short *g_moby_group_lists[];
extern char *g_moby_pool_start MACRO_ADDR;
/* Sets up the robot enemy on its first frame, then each frame checks hits and damage. Returns 1 when the enemy should be removed (PAL: 50 Hz timings). */
int robot_init_check_health_pal(Moby *object)
{
    float matrix[16];
    HoveringRobotVars *data = object->pvars;
    int status, special;
    char *child;
    short *list;
    Moby *other;
    if (!object->state) {
        object->scale *= 1.1f;
        object->unk_7E |= 1;
        data->blocks.move=&data->move;
        data->approach_angle *= 0.017453294f;
        data->info.look_range=FloatToInt(20.0f);
        data->info.look_height=FloatToInt(16.0f);
        if(math_random_int_below(2)==1) object->flags|=0x8000;
        data->reaction.radius=0.5f;
        data->reaction.height=0.5f;
        data->move.clearance=0.5f;
        data->reaction.state=15;
        data->reaction.behavior=5;
        data->reaction.small_anim=19;
        data->reaction.big_anim=21;
        data->reaction.death_anim=23;
        data->reaction.tumble_anim=24;
        data->reaction.speed=0.120000005f;
        data->reaction.rise_speed=0.080000006f;
        data->reaction.gravity=0.006f;
        data->reaction.fall_gravity=0.012f;
        data->reaction.drag=0.006f;
        data->reaction.bounce=0.4f;
        data->reaction.small_top_time=-1;data->reaction.small_land_time=-1;data->reaction.big_top_time=-1;data->reaction.big_land_time=-1;data->reaction.death_top_time=-1;data->reaction.death_land_time=-1;
        data->fall_sound=-1;
        data->move.radius=0.8f;
        data->move.max_step_up=0.4f;
        data->move.max_step_down=0.4f;
        data->move.max_slope=1.134464144706726f;
        data->move.walk_angle=0.52359885f;
        data->move.gravity=0.008f;
        data->move.body_turns[0]=&data->left_turn;
        data->move.body_turns[1]=&data->right_turn;
        moby_set_controller_speed_limits(object,0.0064000003f,0.16000001f,0.0016755164f,0.12566373f);
        qcopy(data->wander.home,object->position);
        data->info.morph=1;
        data->fall_velocity=0;
        data->wander.height=1.0f;
        data->wander.home_radius=5.0f;
        data->wander.hero_radius=10.0f;
        data->flame_damage=(float)data->info.damage;
        data->info.weight=3;
        moby_transform_joint_to_world(object,0,data->drop_position);
        data->drop_position[2]+=20.0f;
        moby_transform_joint_to_world(object,0,data->glow_position);
        if(CollLine(data->glow_position,data->drop_position,0,object,0)) qcopy(data->drop_position,g_coll_hit_position);
        if(!data->starts_high && data->drop_point==-1) {
            object->position[2]=coll_probe_ground_height_below(object->position,0,0.5f);
            moby_set_state((unsigned char *)object,1,0);
            if(object->next_seq) anim_start_blended_pal(object,0,0,0);
        } else {
            moby_set_state((unsigned char *)object,3,2);
            if(object->next_seq!=11) anim_start_blended_pal(object,11,0,0);
            object->collision=0;data->info.aim_height=2.5f;
            child=CreateMoby(0xab7);
            data->hit_box=child;
            if(!child) return 1;
            *(unsigned char *)(child + 0x30)=object->update_dist;
            data->hit_box->draw_dist=(unsigned short)object->draw_dist;
            data->hit_box->in_view=1;
            *(long long *)&data->hit_box->light=*(long long *)&object->light;
            data->hit_box->flags|=0x41;
            qcopy_nc(data->hit_box->position,object->position);
            func_002A0F48(data->hit_box);
        }
        if(data->drop_point!=-1) {
            moby_set_state((unsigned char *)object,2,0);
            qcopy(data->drop_position,g_vec_record_table+(data->drop_point<<7)+0x30);
            object->update_dist=0x80;
        }
    }
    if(object->in_view && fast_vec_dist(object->position,g_camera_eye_state)<24.0f) {
        moby_update_ground_check(object);object->shadow_range=22;
    }
    moby_transform_joint_to_world(object,0,data->glow_position);
    moby_transform_joint_to_world(object,1,data->glow_position[1]);
    moby_transform_joint_to_world(object,2,data->glow_position[2]);
    moby_transform_joint_point(object,3,matrix);
    vec_clear_128(data->eye_position);
    data->eye_position[2]=0;data->eye_position[0]=0.25f;
    transform_vector(data->eye_position,data->eye_position,matrix);
    FastVecAdd(data->eye_position,data->eye_position,matrix+12);
    special=0;
    if(data->info.morph==2) special=1;
    status=moby_apply_damage_to_object_pal(object,&data->reaction,0);
    if(status || special) {
        data->info.aim_height=0.5f;
        if(status==5) {data->reaction.spin[0]=0;data->reaction.spin[1]=1.0053098f;}
        group_alert_peers_type_a(object);
        if((status==4 || status==5 || special) && g_moby_group_count>=object->group && moby_count_group_not_in_state(object->group,-1)>=2) {
            list=g_moby_group_lists[object->group];
            for (;;) {
                other=(char *)(g_moby_pool_start+((*list & 0x7fff)<<8));
                if (other->oclass==0xb0a) {
                    HoveringRobotVars *d=other->pvars;
                    if (!d->may_fight) {d->may_fight=1;break;}
                } else if (other->oclass==0xb0b) {
                    HoveringRobotVars *d=other->pvars;
                    if (!d->may_fight) {
                        d->may_fight=1;
                        if (!data->calls_all) break;
                    }
                }
                if (*list++ < 0) break;
            }
        }
    }
    data->target_near=weapon_select_aim_target(object,data->near_area,data->near_range,10.0f,0,0);
        data->target_far=weapon_select_aim_target(object,data->far_area,data->far_range,10.0f,0,0);
        if(object->position[2]<90.0f) {
            part_spawn_explosion_with_sparks_pal(object,object->position,-1,0.5f,13.0f);
            SetDeathBits_pal(object,0,3);return 1;
        }
    if(special) {robot_destroy_child_cleanup(object);return 1;}
    return 0;
}

extern void group_alert_peers_type_a(char *);

void robot_destroy_child_cleanup(char *object);

/* func_00321FE0 is in the -G8 sibling. */

/* func_00322138 is in 0031F210-q.c. */

extern void moby_transform_joint_point(char *, int, float *);
extern void FastVecAdd(float *, float *, float *);
/* Integer and FP arguments keep their order in the separate EE banks. */
/* Effect at an object's joint: func_002A8C28 at the joint and at two points along its axis,
   three grey func_002C65A0 particles at the joint and one func_002C16C0 particle at the near
   point, which at random takes flags 0x48 and the 0x707070 tint. */
extern void moby_set_state(unsigned char *, unsigned char, int);
/* func_003248A8 is in 0031F210-init.c. */

/* func_00325158 is in 0031F210-turn-g8.c. */

/* func_00325320 is in the -G8 sibling. */

/* func_00325A88 (cursor bookkeeping and a 16-byte copy) is a near miss:
   nonmatching/game/func_00325A88.c */
/* func_00325B28 is in the -G8 sibling. */

extern void func_002A0F48(void *);

/* func_00325D30 and func_00325DA0 are in 0031F210-group-g8.c. */

/* func_00325EC0 is in 0031F210-effects-g8.c. */

/* func_00326198 is in 0031F210-state-g8.c. */

/* negates two floats read from a fixed global table, clamps each to [-1,1] into an object reached through the parameter's +104 pointer, packs the pair into a two-float stack buffer, passes it to two callees and stores the second callee's float return value at object+48 */
/* func_00326EC0 is in 0031F210-basis-g8.c. */
