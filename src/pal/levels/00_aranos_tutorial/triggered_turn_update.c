#include "include_asm.h"

#include "common.h"
#include "pvars/triggered2759.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern unsigned char g_game_flag_table;
extern unsigned char g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern int g_game_l00_mode __attribute__((sda));
extern char *g_aranos_launch_poses __attribute__((sda));
extern int g_turn_state_table[];
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void euler_rotation_basis(void *,void *);
extern void euler_to_matrix(void *,void *);
extern float FastAddRotations(float,float);
extern float FastDiffRots(float,float);
extern void moby_mark_table_entry_flagged(int);
extern void moby_set_state(void *,int,int);
extern int moby_count_group_not_in_state(int,int);
extern void StepAngleTowardTarget(void *,int,float,float);
extern int flag_set_first_pending(void *);
extern void level_capture_checkpoint_state(void *,void *);
extern int PlayMobySound(int,int,void *);
extern void hero_reset_position_and_direction_pal(void *,void *,int,int);
extern void hero_start_target_state(void *,int,float);
extern void moby_set_flag_bit(void *,int);
extern void cam_lock_entry(int);
extern int cam_is_trigger_ready(int);

/* Turns the object by a set angle when triggered, with a sound and an optional camera cut, then settles at the final angle (PAL copy). */
void triggered_turn_update_pal(Moby *obj) {
    union { VecQuad q; float f[4]; } first,second;
    Triggered2759Vars *ctx=obj->pvars;
    if(!ctx) return;
    if((unsigned char)obj->state==0) {
        if(g_turn_state_table[ctx->unk_00]==0) {
            if(ctx->unk_08) { obj->state=3; return; }
            if(!ctx->unk_14) { obj->state=2; return; }
            ctx->unk_18=obj->rot[1];
            obj->rot[1]=FastAddRotations(obj->rot[1],-1.5707965f);
            moby_set_state(obj,4,-1);
            return;
        }
        if(moby_count_group_not_in_state(ctx->unk_00,-1)==0) {
            if((g_moby_group_flags[(unsigned char)obj->mission+g_current_map_index*16]&0x80)==0) {
                obj->state=1;
                if(!ctx->unk_08) return;
                g_game_flag_table=1;
                cam_lock_entry(ctx->unk_10);
                moby_mark_table_entry_flagged((unsigned char)obj->mission);
                first.q=*(VecQuad *)(g_aranos_launch_poses+ctx->unk_0C*128+0x30);
                second.q=*(VecQuad *)(g_aranos_launch_poses+ctx->unk_0C*128+0x70);
                level_capture_checkpoint_state(&first,&second);
                return;
            }
            obj->state=3;
        } else if(g_moby_group_flags[(unsigned char)obj->mission+g_current_map_index*16]&0x80) obj->state=3;
    }
    if((unsigned char)obj->state==1) {
        if(ctx->unk_10) {
            if(cam_is_trigger_ready(ctx->unk_10)) {
                char *bank=g_aranos_launch_poses+ctx->unk_0C*128;
                qcopy_nc(g_hero.motion.pos,bank+0x30);
                qcopy_nc(g_hero.motion.rot,bank+0x70);
                obj->state=3;
                moby_set_flag_bit(obj,1);
            }
        }
    }
    if((unsigned char)obj->state==3) {
        if(ctx->unk_04==0.0f) PlayMobySound(0,0,obj);
        obj->rot[1]+=-0.017453294f;
        euler_rotation_basis(obj->rot_rows,obj->rot);
        ctx->unk_04+=1.0f;
        if(ctx->unk_04>135.0f) { PlayMobySound(1,0,obj); obj->state=2; }
    }
    if((unsigned char)obj->state!=4) return;
    if(g_game_l00_mode) return;
    if(flag_set_first_pending(obj)) {
        PlayMobySound(1,0,obj);
        qcopy(&second,g_hero.motion.pos);
        euler_to_matrix(&g_hero,g_hero.motion.rot);
        vec_scale_to_length(&first,&g_hero,-2.5f);
        FastVecAdd(&first,&second,&first);
        hero_reset_position_and_direction_pal(&first,g_hero.motion.rot,0,1);
        hero_start_target_state(&second,1,g_hero.motion.rot[2]);
    }
    StepAngleTowardTarget(&obj->rot[1],0,ctx->unk_18,0.031415932f);
    if(FastDiffRots(obj->rot[1],ctx->unk_18)<0.001f) obj->state=2;
}
