#include "common.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/checkpoint.h"
#include "enums/hero_anim.h"
#include "pvars/bolt_crank.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/moby.h"
#include "globals/hero_position.h"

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
extern void object_set_kind_five_settings(float,float);
extern void save_moby_bytes(void *,int,void *,int,void *);
/* EE argument banks preserve this ordering of the two integers and two floats. */
extern void StepAngleTowardTarget(void *angle, float target, int direction, float step);
/* Bolt crank interaction, completion tracking and player motion around the crank. */
void UpdateBoltCrank(Moby *obj)
{
    float matrix[16];
    Vec4 input, motion, facing, axis, temp, delta;
    float distance;
    BoltCrankVars *ctx=obj->pvars;
    float angle, turn, inputLength, targetYaw, heroZ, groundHeight, difference;
    int i, clear;
    unsigned short id;
    unsigned char *save;
    char *nearby;
    int packed;
    if (!ctx) { obj->rot[2]=FastAddRotations(obj->rot[2],PER_SEC(DEG(360))); return; }
    if (g_hero.state.current!=HERO_STATE_CRANK && obj->state==3) {
        obj->state=1;
        if (g_camera_l06_state_ptr[0]) cam_set_mode_state(4);
        return;
    }
    switch (obj->state) {
    case 0:
        ctx->start_z=obj->position[2]; obj->state=1; break;
    case 1:
        id=(u16)obj->uid;
        if (g_level_l06_checkpoint.mobys.gone[(short)id]) goto used;
        packed=*(unsigned char *)((u8 *)g_moby_nibble_table + (((short)id>>1)+(g_current_map_index<<10)));
        if ((id&1) ? ((packed>>4)&7) : (packed&7)) {
used:
            obj->state=5; obj->position[2]-=0.5f; ctx->progress=1.0f; break;
        }
        if (vec_distance_xy(obj->position,g_hero.motion.pos)<1.75f && !g_hero.items[0].thrown && !g_hero.vehicle_mode
            && FastDiffRots(g_hero.motion.rot[2],fast_arc_tan(obj->position[0]-g_hero.motion.pos[0],obj->position[1]-g_hero.motion.pos[1]))<DEG(90)
            && math_fabs(g_hero.motion.pos[2]-0.3f-obj->position[2])<0.2f && g_hero.items[0].item_id==ITEM_WRENCH
            && (int)g_hero.items[0].moby && PadPressedWithin(PAD_SQUARE,7,0) && (unsigned)ctx->frames>=31
            && obj->position[2]==ctx->start_z && ctx->progress<1.0f) {
            ctx->frames=0; clear=1; g_hero_spring_distance=0;
            for(i=0,nearby=g_target_l06_list[0]; nearby; nearby=g_target_l06_list[++i]) {
                if(fast_vec_dist(obj->position,nearby+0x10)<3.25f) {clear=0;break;}
            }
            if(clear) {
                hero_l00_set_move_state(HERO_STATE_CRANK,1);
                SetCamera5Pose(g_hero_l06_position.position,g_hero_l06_position.rotation,3,0xB4,0);
                cam_set_state_rotation(g_region_table+(ctx->cuboid<<7)+0x70);
                object_copy_vector_to_selected(g_region_table+(ctx->cuboid<<7)+0x30);
                object_set_kind_five_settings(ctx->camera_distance,ctx->camera_height);
                obj->state=3; ctx->fall_speed=0; ctx->angle=ctx->progress*(2 * PI)*ctx->turns;
            }
            break;
        }
        if(ctx->progress<1.0f) {
            ctx->frames++;
            ApproachValue(ctx,0.0f,PER_SEC(1));
            if(ctx->progress>0.0f) obj->rot[2]=fast_subtract_rotations(obj->rot[2],ctx->turns*DEG(6));
            obj->position[2]+=PER_SEC_SQ(30);
            if(obj->position[2]>=ctx->start_z) obj->position[2]=ctx->start_z;
        } else if(ctx->is_done) {
            if(ctx->checkpoint_cuboid!=-1 && !(*(unsigned char *)((u8 *)g_moby_group_flags + (obj->mission+(g_current_map_index_gp<<4)))&0x80)) {
                save_moby_bytes(ctx,4,obj,2,&g_level_l06_state_mobys); moby_mark_table_entry_flagged(obj->mission);
                if(ctx->checkpoint_cuboid!=-1) level_capture_checkpoint_state(g_region_table+(ctx->checkpoint_cuboid<<7)+0x30,g_region_table+(ctx->checkpoint_cuboid<<7)+0x70);
            }
            obj->position[2]-=PER_SEC_SQ(30);
            if(obj->position[2]<=ctx->start_z-0.5f) obj->position[2]=ctx->start_z-0.5f;
        }
        break;
    case 3:
        temp.q=0; temp.f[2]=g_hero_l06_position.rotation[2]; axis.q=temp.q;
        angle=fast_arc_tan(g_hero.motion.pos[0]-obj->position[0],g_hero.motion.pos[1]-obj->position[1]);
        if((PadPressedWithin(PAD_SQUARE,7,0) && g_hero.state_timer>=61) || ctx->progress==1.0f) {
            hero_l00_set_move_state(HERO_STATE_IDLE,1);
            if(ctx->is_done) {obj->state=1;}
            else
            if(ctx->progress==1.0f) {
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
                if(ctx->checkpoint_cuboid!=-1 && !(*(unsigned char *)((u8 *)g_moby_group_flags + (obj->mission+(g_current_map_index_gp<<4)))&0x80)) {
                    save_moby_bytes(ctx,4,obj,2,&g_level_l06_state_mobys); moby_mark_table_entry_flagged(obj->mission);
                    if(ctx->checkpoint_cuboid!=-1) level_capture_checkpoint_state(g_region_table_sda+(ctx->checkpoint_cuboid<<7)+0x30,g_region_table_sda+(ctx->checkpoint_cuboid<<7)+0x70);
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
        difference=FastVecDot(&facing,&input)-ctx->push;
        if(difference>PER_SEC_SQ(5.5f)) difference=PER_SEC_SQ(5.5f);
        if(difference< -PER_SEC_SQ(5.5f)) difference= -PER_SEC_SQ(5.5f);
        ctx->push+=difference;
        if(ctx->push>PER_SEC(3.7f)) ctx->push=PER_SEC(3.7f);
        if(ctx->push<0) ctx->push=0;
        if(math_fabs(ctx->push)<0.00038194447f) ctx->push=0;
        vec_scale_to_length(&motion,&facing,ctx->push);
        if((g_hero.anim_flags&2) && g_hero.moby->next_seq==HERO_ANIM_CRANK) set_hero_animation(HERO_ANIM_CRANK_WAIT,0,7.0f);
        if(g_hero.moby->next_seq!=HERO_ANIM_CRANK && !g_hero.anim_changing) {
            if(g_hero.moby->seq==HERO_ANIM_CRANK_PUSH && math_fabs(ctx->push)==0) set_hero_animation(HERO_ANIM_CRANK_WAIT,0,14.0f);
            else if(g_hero.moby->seq==HERO_ANIM_CRANK_WAIT) {if(ctx->push>0) set_hero_animation(HERO_ANIM_CRANK_PUSH,0,14.0f);}
            else if(g_hero.moby->seq==HERO_ANIM_CRANK_PUSH && ctx->push>0.037000004f) set_hero_animation(HERO_ANIM_CRANK_PUSH_FAST,0,14.0f);
            else if(g_hero.moby->seq==HERO_ANIM_CRANK_PUSH_FAST && ctx->push<0.024666669f) set_hero_animation(HERO_ANIM_CRANK_PUSH,0,16.0f);
        }
        heroZ=g_hero.motion.pos[2]; FastVecAdd(g_hero.motion.pos,g_hero.motion.pos,&motion);
        turn=fast_arc_tan(g_hero.motion.pos[0]-obj->position[0],g_hero.motion.pos[1]-obj->position[1]);
        motion.f[0]=FastCos(turn)*1.05f; motion.f[1]=FastSin(turn)*1.05f; *(int *)((u8 *)(&motion) + 8)=0;
        FastVecAdd(&temp,obj->position,&motion); FastVecSub(&delta,&temp,g_hero.motion.pos);
        *(int *)((u8 *)(&delta) + 8)=0; distance=-vec_length_xy(&delta);
        math_spring_float_to_goal(&distance,&g_hero_spring_distance,0.0f,0.015f,0.3f,PER_SEC(7));
        vec_scale_to_length(&delta,&delta,g_hero_spring_distance); FastVecAdd(g_hero.motion.pos,g_hero.motion.pos,&delta);
        g_hero.motion.pos[2]=heroZ;
        if (g_cheat_mirrored_hero) g_hero.motion.move_yaw=FastAddRotations(-(PI / 2),turn);
        else g_hero.motion.move_yaw=FastAddRotations(PI / 2,turn);
        {
        /* The yaw is part of the player state at offset 0x98. */
        float *playerYaw=(&g_hero.motion.rot[2]);
        Hero *player=(Hero *)((char *)playerYaw-0x98);
        StepAngleTowardTarget(playerYaw,player->motion.move_yaw,0,PER_SEC(DEG(360)));
        *(float *)&ctx->fall_speed+=0.0027222224f;
        player->motion.pos[2]-=*(float *)&ctx->fall_speed-2.0f;
        groundHeight=coll_probe_ground_height_below(player->motion.pos,0,0.5f);
        player->motion.pos[2]-=2.0f;
        if(player->motion.pos[2]<groundHeight) {player->motion.pos[2]=groundHeight; ctx->fall_speed=0;}
        if(player->moby->next_seq!=0x44) {
            targetYaw=FastAddRotations(DEG_PER_SEC(900),turn);
            StepAngleTowardTarget(&obj->rot[2],targetYaw,0,PER_SEC(DEG(180)));
            if(fast_subtract_rotations(obj->rot[2],targetYaw)>DEG(60)) obj->rot[2]=fast_subtract_rotations(obj->rot[2],DEG(60));
            else if(fast_subtract_rotations(obj->rot[2],targetYaw)< -DEG(60)) obj->rot[2]=FastAddRotations(obj->rot[2],DEG(60));
        }
        ctx->angle+=FastDiffRots(turn,angle);
        ctx->progress=ctx->angle/(ctx->turns*(2 * PI));
        if(ctx->progress>1) ctx->progress=1;
        if(ctx->progress<0) ctx->progress=0;
        FastMemZero16(g_hero.motion.velocity,0xA0);
        }
        break;
    case 4: {
        float bottom;
        obj->position[2]-=PER_SEC_SQ(30);
        bottom=ctx->start_z-0.5f;
        if(obj->position[2]<=bottom) {
            obj->position[2]=bottom;
            obj->state=5;
            ctx->progress=1.0f;
        }
        break;
    }
    case 5: ctx->progress=1.0f; break;
    }
}
