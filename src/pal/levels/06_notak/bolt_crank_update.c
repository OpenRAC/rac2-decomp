#include "common.h"
#include "structs/pad.h"
#include "structs/checkpoint.h"
#include "enums/hero_anim.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/moby.h"
#include "globals/hero_position.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"

extern CheckpointState g_level_l06_checkpoint;
extern MobyStates g_level_l06_state_mobys;

extern int PadPressedWithin(u32 mask, int, void *out);
extern void divide_vector_xyz(void *, void *, float);
extern void level_capture_checkpoint_state(void *vec_a, void *vec_b);

extern char g_moby_nibble_table[], g_moby_group_flags[];
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_cheat_mirrored_hero;
extern HeroPosition g_hero_l06_position;
extern char *g_region_table MACRO_ADDR, *g_target_l06_list[];
extern int g_camera_l06_state_ptr[];
extern int g_current_map_index_gp SDATA(D_001A79F0);
extern float g_hero_spring_distance SDATA(D_L06_001B06E8);
extern char *g_region_table_sda SDATA(D_L06_001B290C);
extern int hero_l00_set_move_state_pal(int,int);
extern void object_set_kind_five_settings(float,float);
extern void save_moby_bytes(void *,int,void *,int,void *);
extern void set_hero_animation_pal(int,int,float);
extern void StepAngleTowardTarget(void *angle, float target, int direction, float step);

/* Bolt crank interaction, completion tracking and player motion around the crank. */
void bolt_crank_update_pal(Moby *obj)
{
    float matrix[16];
    Vec4 input, motion, facing, axis, temp, delta;
    float distance;
    char *ctx=obj->pvars;
    float angle, turn, inputLength, targetYaw, heroZ, groundHeight, difference;
    int i, clear;
    unsigned short id;
    unsigned char *save;
    char *nearby;
    int packed;
    if (!ctx) { obj->rot[2]=FastAddRotations(obj->rot[2],0.12566373f); return; }
    if (g_hero.state.current!=HERO_STATE_CRANK && obj->state==3) {
        obj->state=1;
        if (g_camera_l06_state_ptr[0]) cam_set_mode_state(4);
        return;
    }
    switch (obj->state) {
    case 0:
        *(float *)((u8 *)ctx + 0x3C)=obj->position[2]; obj->state=1; break;
    case 1:
        id=(u16)obj->uid;
        if (g_level_l06_checkpoint.mobys.gone[(short)id]) goto used;
        packed=*(unsigned char *)((u8 *)g_moby_nibble_table + (((short)id>>1)+(g_current_map_index<<10)));
        if ((id&1) ? ((packed>>4)&7) : (packed&7)) {
used:
            obj->state=5; obj->position[2]-=0.5f; *(float *)((u8 *)ctx)=1.0f; break;
        }
        if (vec_distance_xy(obj->position,g_hero.motion.pos)<1.75f && !g_hero.items[0].thrown && !g_hero.vehicle_mode
            && FastDiffRots(g_hero.motion.rot[2],fast_arc_tan(obj->position[0]-g_hero.motion.pos[0],obj->position[1]-g_hero.motion.pos[1]))<1.5707965f
            && math_fabs(g_hero.motion.pos[2]-0.3f-obj->position[2])<0.2f && g_hero.items[0].item_id==ITEM_WRENCH
            && (int)g_hero.items[0].moby && PadPressedWithin(PAD_SQUARE,6,0) && (unsigned)*(int *)((u8 *)ctx + 0x14)>=26
            && obj->position[2]==*(float *)((u8 *)ctx + 0x3C) && *(float *)((u8 *)ctx)<1.0f) {
            *(int *)((u8 *)ctx + 0x14)=0; clear=1; g_hero_spring_distance=0;
            for(i=0,nearby=g_target_l06_list[0]; nearby; nearby=g_target_l06_list[++i]) {
                if(fast_vec_dist(obj->position,nearby+0x10)<3.25f) {clear=0;break;}
            }
            if(clear) {
                hero_l00_set_move_state_pal(HERO_STATE_CRANK,1);
                SetCamera5Pose(g_hero_l06_position.position,g_hero_l06_position.rotation,3,0x96,0);
                cam_set_state_rotation(g_region_table+(*(int *)((u8 *)ctx + 0x20)<<7)+0x70);
                object_copy_vector_to_selected(g_region_table+(*(int *)((u8 *)ctx + 0x20)<<7)+0x30);
                object_set_kind_five_settings(*(float *)((u8 *)ctx + 0x28),*(float *)((u8 *)ctx + 0x2C));
                obj->state=3; *(int *)((u8 *)ctx + 0x24)=0; *(float *)((u8 *)ctx + 0x18)=*(float *)((u8 *)ctx)*6.2831855f**(float *)((u8 *)ctx + 0x30);
            }
            break;
        }
        if(*(float *)((u8 *)ctx)<1.0f) {
            (*(int *)((u8 *)ctx + 0x14))++;
            ApproachValue(ctx,0.0f,0.02f);
            if(*(float *)((u8 *)ctx)>0.0f) obj->rot[2]=fast_subtract_rotations(obj->rot[2],*(float *)((u8 *)ctx + 0x30)*0.12566371f);
            obj->position[2]+=0.010000001f;
            if(obj->position[2]>=*(float *)((u8 *)ctx + 0x3C)) obj->position[2]=*(float *)((u8 *)ctx + 0x3C);
        } else if(*(int *)((u8 *)ctx + 0x38)) {
            if(*(int *)((u8 *)ctx + 0x34)!=-1 && !(*(unsigned char *)((u8 *)g_moby_group_flags + (obj->mission+(g_current_map_index_gp<<4)))&0x80)) {
                save_moby_bytes(ctx,4,obj,2,&g_level_l06_state_mobys); moby_mark_table_entry_flagged(obj->mission);
                if(*(int *)((u8 *)ctx + 0x34)!=-1) level_capture_checkpoint_state(g_region_table+(*(int *)((u8 *)ctx + 0x34)<<7)+0x30,g_region_table+(*(int *)((u8 *)ctx + 0x34)<<7)+0x70);
            }
            obj->position[2]-=0.010000001f;
            if(obj->position[2]<=*(float *)((u8 *)ctx + 0x3C)-0.5f) obj->position[2]=*(float *)((u8 *)ctx + 0x3C)-0.5f;
        }
        break;
    case 3:
        temp.q=0; temp.f[2]=g_hero_l06_position.rotation[2]; axis.q=temp.q;
        angle=fast_arc_tan(g_hero.motion.pos[0]-obj->position[0],g_hero.motion.pos[1]-obj->position[1]);
        if((PadPressedWithin(PAD_SQUARE,6,0) && g_hero.state_timer>=51) || *(float *)((u8 *)ctx)==1.0f) {
            hero_l00_set_move_state_pal(HERO_STATE_IDLE,1);
            if(*(int *)((u8 *)ctx + 0x38)) {obj->state=1;}
            else
            if(*(float *)((u8 *)ctx)==1.0f) {
                save_moby_bytes(ctx,4,obj,2,&g_level_l06_state_mobys); obj->state=4;
                id=(u16)obj->uid;
                if(id&1) {
                    save=(unsigned char *)g_moby_nibble_table+(((short)id>>1)+(g_current_map_index<<10));
                    if(((*save>>4)&7)!=7) *save+=16;
                } else {
                    save=(unsigned char *)g_moby_nibble_table+(((short)id>>1)+(g_current_map_index<<10));
                    if((*save&7)!=7) ++*save;
                }
                PlayMobySound(0,0,obj);
                if(*(int *)((u8 *)ctx + 0x34)!=-1 && !(*(unsigned char *)((u8 *)g_moby_group_flags + (obj->mission+(g_current_map_index_gp<<4)))&0x80)) {
                    save_moby_bytes(ctx,4,obj,2,&g_level_l06_state_mobys); moby_mark_table_entry_flagged(obj->mission);
                    if(*(int *)((u8 *)ctx + 0x34)!=-1) level_capture_checkpoint_state(g_region_table_sda+(*(int *)((u8 *)ctx + 0x34)<<7)+0x30,g_region_table_sda+(*(int *)((u8 *)ctx + 0x34)<<7)+0x70);
                }
            }
            cam_set_mode_state(3); break;
        }
        input.f[1]=-g_hero.stick_x; input.f[0]=-g_hero.stick_y;
        inputLength=vec_length_xy(&input);
        if(inputLength>1.0f) divide_vector_xyz(&input,&input,inputLength);
        euler_to_matrix(matrix,&axis); transform_vector(&input,&input,matrix);
        facing.f[0]=FastCos(g_hero.moby->rot[2]);
        facing.f[1]=FastSin(g_hero.moby->rot[2]); *(int *)((u8 *)(&facing) + 8)=0;
        difference=FastVecDot(&facing,&input)-*(float *)((u8 *)ctx + 0x1C);
        if(difference>0.0022f) difference=0.0022f;
        if(difference< -0.0022f) difference= -0.0022f;
        *(float *)((u8 *)ctx + 0x1C)+=difference;
        if(*(float *)((u8 *)ctx + 0x1C)>0.07400001f) *(float *)((u8 *)ctx + 0x1C)=0.07400001f;
        if(*(float *)((u8 *)ctx + 0x1C)<0) *(float *)((u8 *)ctx + 0x1C)=0;
        if(math_fabs(*(float *)((u8 *)ctx + 0x1C))<0.00055f) *(float *)((u8 *)ctx + 0x1C)=0;
        vec_scale_to_length(&motion,&facing,*(float *)((u8 *)ctx + 0x1C));
        if((g_hero.anim_flags&2) && g_hero.moby->next_seq==HERO_ANIM_CRANK) set_hero_animation_pal(HERO_ANIM_CRANK_WAIT,0,6.0f);
        if(g_hero.moby->next_seq!=HERO_ANIM_CRANK && !g_hero.anim_changing) {
            if(g_hero.moby->seq==HERO_ANIM_CRANK_PUSH && math_fabs(*(float *)((u8 *)ctx + 0x1C))==0) set_hero_animation_pal(HERO_ANIM_CRANK_WAIT,0,12.0f);
            else if(g_hero.moby->seq==HERO_ANIM_CRANK_WAIT) {if(*(float *)((u8 *)ctx + 0x1C)>0) set_hero_animation_pal(HERO_ANIM_CRANK_PUSH,0,12.0f);}
            else if(g_hero.moby->seq==HERO_ANIM_CRANK_PUSH && *(float *)((u8 *)ctx + 0x1C)>0.044400007f) set_hero_animation_pal(HERO_ANIM_CRANK_PUSH_FAST,0,12.0f);
            else if(g_hero.moby->seq==HERO_ANIM_CRANK_PUSH_FAST && *(float *)((u8 *)ctx + 0x1C)<0.029600004f) set_hero_animation_pal(HERO_ANIM_CRANK_PUSH,0,13.0f);
        }
        heroZ=g_hero.motion.pos[2]; FastVecAdd(g_hero.motion.pos,g_hero.motion.pos,&motion);
        turn=fast_arc_tan(g_hero.motion.pos[0]-obj->position[0],g_hero.motion.pos[1]-obj->position[1]);
        motion.f[0]=FastCos(turn)*1.05f; motion.f[1]=FastSin(turn)*1.05f; *(int *)((u8 *)(&motion) + 8)=0;
        FastVecAdd(&temp,obj->position,&motion); FastVecSub(&delta,&temp,g_hero.motion.pos);
        *(int *)((u8 *)(&delta) + 8)=0; distance=-vec_length_xy(&delta);
        math_spring_float_to_goal(&distance,&g_hero_spring_distance,0.0f,0.0216f,0.43200004f,0.14000002f);
        vec_scale_to_length(&delta,&delta,g_hero_spring_distance); FastVecAdd(g_hero.motion.pos,g_hero.motion.pos,&delta);
        g_hero.motion.pos[2]=heroZ;
        if (g_cheat_mirrored_hero) g_hero.motion.move_yaw=FastAddRotations(-1.5707964f,turn);
        else g_hero.motion.move_yaw=FastAddRotations(1.5707964f,turn);
        {
        /* The yaw is part of the player state at offset 0x98. */
        float *playerYaw=(&g_hero.motion.rot[2]);
        Hero *player=(Hero *)((char *)playerYaw-0x98);
        StepAngleTowardTarget(playerYaw,player->motion.move_yaw,0,0.12566373f);
        *(float *)((u8 *)ctx + 0x24)+=0.00392f;
        player->motion.pos[2]-=*(float *)((u8 *)ctx + 0x24)-2.0f;
        groundHeight=coll_probe_ground_height_below(player->motion.pos,0,0.5f);
        player->motion.pos[2]-=2.0f;
        if(player->motion.pos[2]<groundHeight) {player->motion.pos[2]=groundHeight; *(int *)((u8 *)ctx + 0x24)=0;}
        if(player->moby->next_seq!=0x44) {
            targetYaw=FastAddRotations(0.26179942f,turn);
            StepAngleTowardTarget(&obj->rot[2],targetYaw,0,0.062831864f);
            if(fast_subtract_rotations(obj->rot[2],targetYaw)>1.0471977f) obj->rot[2]=fast_subtract_rotations(obj->rot[2],1.0471977f);
            else if(fast_subtract_rotations(obj->rot[2],targetYaw)< -1.0471977f) obj->rot[2]=FastAddRotations(obj->rot[2],1.0471977f);
        }
        *(float *)((u8 *)ctx + 0x18)+=FastDiffRots(turn,angle);
        *(float *)((u8 *)ctx)=*(float *)((u8 *)ctx + 0x18)/(*(float *)((u8 *)ctx + 0x30)*6.2831855f);
        if(*(float *)((u8 *)ctx)>1) *(float *)((u8 *)ctx)=1;
        if(*(float *)((u8 *)ctx)<0) *(float *)((u8 *)ctx)=0;
        FastMemZero16(g_hero.motion.velocity,0xA0);
        }
        break;
    case 4: {
        float bottom;
        obj->position[2]-=0.010000001f;
        bottom=*(float *)((u8 *)ctx + 0x3C)-0.5f;
        if(obj->position[2]<=bottom) {
            obj->position[2]=bottom;
            obj->state=5;
            *(float *)((u8 *)ctx)=1.0f;
        }
        break;
    }
    case 5: *(float *)((u8 *)ctx)=1.0f; break;
    }
}
