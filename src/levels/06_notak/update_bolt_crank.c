#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
extern char g_moby_nibble_table[], g_moby_group_flags[];
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_state_flag_c;
typedef struct { char pad[0x464]; unsigned char collected[0]; } CrankLevelState;
extern CrankLevelState g_level_collected_flags;
typedef struct { float position[4]; float rotation[4]; } CrankCamera;
extern CrankCamera g_hero_l06_position;
extern char g_record_label[];
extern char *g_region_table MACRO_ADDR, *g_target_l06_list[];
extern int g_camera_l06_state_ptr[];
extern int D_001A79F0_gp SDATA(D_001A79F0);
extern float g_hero_spring_distance SDATA(D_L06_001B06E8);
extern char *D_L06_001B290C_sda SDATA(D_L06_001B290C);
extern float FastAddRotations(float,float);
extern float vec_distance_xy(void *,void *);
extern float FastDiffRots(float,float);
extern float fast_arc_tan(float,float);
extern float math_fabs(float);
extern int PadPressedWithin(int,int,int);
extern float fast_vec_dist(void *,void *);
extern int hero_l00_set_move_state(int,int);
extern void SetCamera5Pose(void *,void *,int,int,int);
extern void cam_set_state_rotation(void *);
extern void object_copy_vector_to_selected(void *);
extern void object_set_kind_five_settings(float,float);
extern void cam_set_mode_state(int);
extern float ApproachValue(void *,float,float);
extern float fast_subtract_rotations(float,float);
extern void record_add_or_update_entry(void *,int,void *,int,void *);
extern void moby_mark_table_entry_flagged(int);
extern void level_capture_checkpoint_state(void *,void *);
extern int PlayMobySound(int,int,void *);
extern float vec_length_xy(void *);
extern void divide_vector_xyz(void *,void *,float);
extern void euler_to_matrix(void *,void *);
extern void transform_vector(void *,void *,void *);
extern float FastCos(float);
extern float FastSin(float);
extern float FastVecDot(void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void set_hero_animation(int,int,float);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern float math_spring_float_to_goal(void *,void *,float,float,float,float);
/* EE argument banks preserve this ordering of the two integers and two floats. */
extern void StepAngleTowardTarget(void *angle, float target, int direction, float step);
extern float coll_probe_ground_height_below(void *,int,float);
extern void FastMemZero16(void *,int);
/* Bolt crank interaction, completion tracking and player motion around the crank. */
void UpdateBoltCrank(Moby *obj)
{
    float matrix[16];
    Vec4 input, motion, facing, axis, temp, delta;
    float distance;
    char *ctx=*(char **)((u8 *)obj + 0x68);
    float angle, turn, inputLength, targetYaw, heroZ, groundHeight, difference;
    int i, clear;
    unsigned short id;
    unsigned char *save;
    char *nearby;
    int packed;
    if (!ctx) { *(float *)((u8 *)obj + 0xF8)=FastAddRotations(*(float *)((u8 *)obj + 0xF8),0.10471977f); return; }
    if (g_hero.state.current!=HERO_STATE_CRANK && *(unsigned char *)((u8 *)obj + 0x20)==3) {
        *(unsigned char *)((u8 *)obj + 0x20)=1;
        if (g_camera_l06_state_ptr[0]) cam_set_mode_state(4);
        return;
    }
    switch (*(unsigned char *)((u8 *)obj + 0x20)) {
    case 0:
        *(float *)((u8 *)ctx + 0x3C)=*(float *)((u8 *)obj + 0x18); *(unsigned char *)((u8 *)obj + 0x20)=1; break;
    case 1:
        id=(u16)obj->uid;
        if (g_level_collected_flags.collected[(short)id]) goto used;
        packed=*(unsigned char *)((u8 *)g_moby_nibble_table + (((short)id>>1)+(g_current_map_index<<10)));
        if ((id&1) ? ((packed>>4)&7) : (packed&7)) {
used:
            *(unsigned char *)((u8 *)obj + 0x20)=5; *(float *)((u8 *)obj + 0x18)-=0.5f; *(float *)((u8 *)ctx + 0)=1.0f; break;
        }
        if (vec_distance_xy(obj->position,g_hero.motion.pos)<1.75f && !g_hero.items[0].thrown && !g_hero.vehicle_mode
            && FastDiffRots(g_hero.motion.rot[2],fast_arc_tan(*(float *)((u8 *)obj + 0x10)-g_hero.motion.pos[0],*(float *)((u8 *)obj + 0x14)-g_hero.motion.pos[1]))<1.5707965f
            && math_fabs(g_hero.motion.pos[2]-0.3f-*(float *)((u8 *)obj + 0x18))<0.2f && g_hero.items[0].item_id==ITEM_WRENCH
            && (int)g_hero.items[0].moby && PadPressedWithin(0x80,7,0) && (unsigned)*(int *)((u8 *)ctx + 0x14)>=31
            && *(float *)((u8 *)obj + 0x18)==*(float *)((u8 *)ctx + 0x3C) && *(float *)((u8 *)ctx + 0)<1.0f) {
            *(int *)((u8 *)ctx + 0x14)=0; clear=1; g_hero_spring_distance=0;
            for(i=0,nearby=g_target_l06_list[0]; nearby; nearby=g_target_l06_list[++i]) {
                if(fast_vec_dist(obj->position,nearby+0x10)<3.25f) {clear=0;break;}
            }
            if(clear) {
                hero_l00_set_move_state(HERO_STATE_CRANK,1);
                SetCamera5Pose(g_hero_l06_position.position,g_hero_l06_position.rotation,3,0xB4,0);
                cam_set_state_rotation(g_region_table+(*(int *)((u8 *)ctx + 0x20)<<7)+0x70);
                object_copy_vector_to_selected(g_region_table+(*(int *)((u8 *)ctx + 0x20)<<7)+0x30);
                object_set_kind_five_settings(*(float *)((u8 *)ctx + 0x28),*(float *)((u8 *)ctx + 0x2C));
                *(unsigned char *)((u8 *)obj + 0x20)=3; *(int *)((u8 *)ctx + 0x24)=0; *(float *)((u8 *)ctx + 0x18)=*(float *)((u8 *)ctx + 0)*6.2831854820251465f**(float *)((u8 *)ctx + 0x30);
            }
            break;
        }
        if(*(float *)((u8 *)ctx + 0)<1.0f) {
            (*(int *)((u8 *)ctx + 0x14))++;
            ApproachValue(ctx,0.0f,0.016666668f);
            if(*(float *)((u8 *)ctx + 0)>0.0f) *(float *)((u8 *)obj + 0xF8)=fast_subtract_rotations(*(float *)((u8 *)obj + 0xF8),*(float *)((u8 *)ctx + 0x30)*0.104719765f);
            *(float *)((u8 *)obj + 0x18)+=0.008333334f;
            if(*(float *)((u8 *)obj + 0x18)>=*(float *)((u8 *)ctx + 0x3C)) *(float *)((u8 *)obj + 0x18)=*(float *)((u8 *)ctx + 0x3C);
        } else if(*(int *)((u8 *)ctx + 0x38)) {
            if(*(int *)((u8 *)ctx + 0x34)!=-1 && !(*(unsigned char *)((u8 *)g_moby_group_flags + (*(unsigned char *)((u8 *)obj + 0xB0)+(D_001A79F0_gp<<4)))&0x80)) {
                record_add_or_update_entry(ctx,4,obj,2,g_record_label); moby_mark_table_entry_flagged(*(unsigned char *)((u8 *)obj + 0xB0));
                if(*(int *)((u8 *)ctx + 0x34)!=-1) level_capture_checkpoint_state(g_region_table+(*(int *)((u8 *)ctx + 0x34)<<7)+0x30,g_region_table+(*(int *)((u8 *)ctx + 0x34)<<7)+0x70);
            }
            *(float *)((u8 *)obj + 0x18)-=0.008333334f;
            if(*(float *)((u8 *)obj + 0x18)<=*(float *)((u8 *)ctx + 0x3C)-0.5f) *(float *)((u8 *)obj + 0x18)=*(float *)((u8 *)ctx + 0x3C)-0.5f;
        }
        break;
    case 3:
        temp.q=0; temp.f[2]=g_hero_l06_position.rotation[2]; axis.q=temp.q;
        angle=fast_arc_tan(g_hero.motion.pos[0]-*(float *)((u8 *)obj + 0x10),g_hero.motion.pos[1]-*(float *)((u8 *)obj + 0x14));
        if((PadPressedWithin(0x80,7,0) && g_hero.state_timer>=61) || *(float *)((u8 *)ctx + 0)==1.0f) {
            hero_l00_set_move_state(HERO_STATE_IDLE,1);
            if(*(int *)((u8 *)ctx + 0x38)) {*(unsigned char *)((u8 *)obj + 0x20)=1;}
            else
            if(*(float *)((u8 *)ctx + 0)==1.0f) {
                record_add_or_update_entry(ctx,4,obj,2,g_record_label); *(unsigned char *)((u8 *)obj + 0x20)=4;
                id=(u16)obj->uid;
                if(id&1) {
                    save=(unsigned char *)g_moby_nibble_table+(((short)id>>1)+(g_current_map_index<<10));
                    if(((*save>>4)&7)!=7) *save+=16;
                } else {
                    save=(unsigned char *)g_moby_nibble_table+(((short)id>>1)+(g_current_map_index<<10));
                    if((*save&7)!=7) ++*save;
                }
                PlayMobySound(0,0,obj);
                if(*(int *)((u8 *)ctx + 0x34)!=-1 && !(*(unsigned char *)((u8 *)g_moby_group_flags + (*(unsigned char *)((u8 *)obj + 0xB0)+(D_001A79F0_gp<<4)))&0x80)) {
                    record_add_or_update_entry(ctx,4,obj,2,g_record_label); moby_mark_table_entry_flagged(*(unsigned char *)((u8 *)obj + 0xB0));
                    if(*(int *)((u8 *)ctx + 0x34)!=-1) level_capture_checkpoint_state(D_L06_001B290C_sda+(*(int *)((u8 *)ctx + 0x34)<<7)+0x30,D_L06_001B290C_sda+(*(int *)((u8 *)ctx + 0x34)<<7)+0x70);
                }
            }
            cam_set_mode_state(3); break;
        }
        input.f[1]=-g_hero.stick_x; input.f[0]=-g_hero.stick_y;
        inputLength=vec_length_xy(&input);
        if(inputLength>1.0f) divide_vector_xyz(&input,&input,inputLength);
        euler_to_matrix(matrix,&axis); transform_vector(&input,&input,matrix);
        facing.f[0]=FastCos(*(float *)((u8 *)((char *)g_hero.moby) + 0xF8));
        facing.f[1]=FastSin(*(float *)((u8 *)((char *)g_hero.moby) + 0xF8)); *(int *)((u8 *)(&facing) + 8)=0;
        difference=FastVecDot(&facing,&input)-*(float *)((u8 *)ctx + 0x1C);
        if(difference>0.001527777872979641f) difference=0.001527777872979641f;
        if(difference< -0.001527777872979641f) difference= -0.001527777872979641f;
        *(float *)((u8 *)ctx + 0x1C)+=difference;
        if(*(float *)((u8 *)ctx + 0x1C)>0.06166667118668556f) *(float *)((u8 *)ctx + 0x1C)=0.06166667118668556f;
        if(*(float *)((u8 *)ctx + 0x1C)<0) *(float *)((u8 *)ctx + 0x1C)=0;
        if(math_fabs(*(float *)((u8 *)ctx + 0x1C))<0.00038194446824491024f) *(float *)((u8 *)ctx + 0x1C)=0;
        vec_scale_to_length(&motion,&facing,*(float *)((u8 *)ctx + 0x1C));
        if((g_hero.anim_flags&2) && *(unsigned char *)((u8 *)((char *)g_hero.moby) + 0x43)==0x44) set_hero_animation(0x3F,0,7.0f);
        if(*(unsigned char *)((u8 *)((char *)g_hero.moby) + 0x43)!=0x44 && !g_hero.anim_changing) {
            if(*(unsigned char *)((u8 *)((char *)g_hero.moby) + 0x42)==0x40 && math_fabs(*(float *)((u8 *)ctx + 0x1C))==0) set_hero_animation(0x3F,0,14.0f);
            else if(*(unsigned char *)((u8 *)((char *)g_hero.moby) + 0x42)==0x3F) {if(*(float *)((u8 *)ctx + 0x1C)>0) set_hero_animation(0x40,0,14.0f);}
            else if(*(unsigned char *)((u8 *)((char *)g_hero.moby) + 0x42)==0x40 && *(float *)((u8 *)ctx + 0x1C)>0.03700000420212746f) set_hero_animation(0x41,0,14.0f);
            else if(*(unsigned char *)((u8 *)((char *)g_hero.moby) + 0x42)==0x41 && *(float *)((u8 *)ctx + 0x1C)<0.024666668847203255f) set_hero_animation(0x40,0,16.0f);
        }
        heroZ=g_hero.motion.pos[2]; FastVecAdd(g_hero.motion.pos,g_hero.motion.pos,&motion);
        turn=fast_arc_tan(g_hero.motion.pos[0]-*(float *)((u8 *)obj + 0x10),g_hero.motion.pos[1]-*(float *)((u8 *)obj + 0x14));
        motion.f[0]=FastCos(turn)*1.05f; motion.f[1]=FastSin(turn)*1.05f; *(int *)((u8 *)(&motion) + 8)=0;
        FastVecAdd(&temp,obj->position,&motion); FastVecSub(&delta,&temp,g_hero.motion.pos);
        *(int *)((u8 *)(&delta) + 8)=0; distance=-vec_length_xy(&delta);
        math_spring_float_to_goal(&distance,&g_hero_spring_distance,0.0f,0.015f,0.3f,0.116666675f);
        vec_scale_to_length(&delta,&delta,g_hero_spring_distance); FastVecAdd(g_hero.motion.pos,g_hero.motion.pos,&delta);
        g_hero.motion.pos[2]=heroZ;
        if (g_state_flag_c) g_hero.motion.move_yaw=FastAddRotations(-1.5707964f,turn);
        else g_hero.motion.move_yaw=FastAddRotations(1.5707964f,turn);
        {
        /* The yaw is part of the player state at offset 0x98. */
        float *playerYaw=(&g_hero.motion.rot[2]);
        Hero *player=(Hero *)((char *)playerYaw-0x98);
        StepAngleTowardTarget(playerYaw,player->motion.move_yaw,0,0.10471977f);
        *(float *)((u8 *)ctx + 0x24)+=0.0027222223579883575f;
        player->motion.pos[2]-=*(float *)((u8 *)ctx + 0x24)-2.0f;
        groundHeight=coll_probe_ground_height_below(player->motion.pos,0,0.5f);
        player->motion.pos[2]-=2.0f;
        if(player->motion.pos[2]<groundHeight) {player->motion.pos[2]=groundHeight; *(int *)((u8 *)ctx + 0x24)=0;}
        if(*(unsigned char *)((u8 *)((char *)player->moby) + 0x43)!=0x44) {
            targetYaw=FastAddRotations(0.26179942f,turn);
            StepAngleTowardTarget(&obj->rot[2],targetYaw,0,0.052359886f);
            if(fast_subtract_rotations(*(float *)((u8 *)obj + 0xF8),targetYaw)>1.0471977f) *(float *)((u8 *)obj + 0xF8)=fast_subtract_rotations(*(float *)((u8 *)obj + 0xF8),1.0471977f);
            else if(fast_subtract_rotations(*(float *)((u8 *)obj + 0xF8),targetYaw)< -1.0471977f) *(float *)((u8 *)obj + 0xF8)=FastAddRotations(*(float *)((u8 *)obj + 0xF8),1.0471977f);
        }
        *(float *)((u8 *)ctx + 0x18)+=FastDiffRots(turn,angle);
        *(float *)((u8 *)ctx + 0)=*(float *)((u8 *)ctx + 0x18)/(*(float *)((u8 *)ctx + 0x30)*6.2831854820251465f);
        if(*(float *)((u8 *)ctx + 0)>1) *(float *)((u8 *)ctx + 0)=1;
        if(*(float *)((u8 *)ctx + 0)<0) *(float *)((u8 *)ctx + 0)=0;
        FastMemZero16(g_hero.motion.velocity,0xA0);
        }
        break;
    case 4: {
        float bottom;
        *(float *)((u8 *)obj + 0x18)-=0.008333334f;
        bottom=*(float *)((u8 *)ctx + 0x3C)-0.5f;
        if(*(float *)((u8 *)obj + 0x18)<=bottom) {
            *(float *)((u8 *)obj + 0x18)=bottom;
            *(unsigned char *)((u8 *)obj + 0x20)=5;
            *(float *)((u8 *)ctx + 0)=1.0f;
        }
        break;
    }
    case 5: *(float *)((u8 *)ctx + 0)=1.0f; break;
    }
}
