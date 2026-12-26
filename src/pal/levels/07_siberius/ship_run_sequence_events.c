#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/siberius_ship.h"
#include "structs/vector.h"
typedef struct {
    u8 pad0[0x90];
    int path;
    u8 pad94[0xe4-0x94];
    float start;
    float distance[3];
    u8 padf4[0x11c-0xf4];
    float speed;
} Motion;
extern u8 g_ship_sequence_event_states[] __attribute__((sda));
extern int g_frame_l07_counter[] __attribute__((sda));
extern VecQuad g_ship_checkpoint_states[2];
typedef struct {
    u8 pad0[0x270];
    int phase;
    u8 pad274[0x2d0-0x274];
    VecQuad position;
    u8 pad2e0[0x33c-0x2e0];
    u8 *riding;
    int ridingFlag;
} Player;
extern Player g_lift_state;
extern u8 *g_ship_rider_vars NOT_SDA;
extern VecQuad g_ship_sequence_start_pos __attribute__((sda));
extern VecQuad g_ship_sequence_start_rot MACRO_ADDR;
extern u8 *g_moby_l07_array[] __attribute__((sda));
extern u8 *sibEntities SDATA(D_L07_001B22DC);
extern int *g_path_l07_table[] NOT_SDA;
extern float g_ship_fade_amount[] __attribute__((sda));
extern Player g_hero_l07_state_block;
extern float g_hero_reset_offset_z[] __attribute__((sda));
extern VecQuad g_hero_l07_reset_position __attribute__((sda));
extern u8 *g_snowfall_target_moby MACRO_ADDR;
extern int moby_count_group_not_in_state(int,int);
extern int snd_play_from_class_bank(int,int,void *,int);
extern void FastVecSub(void *,void *,void *);
extern void vec_transform_by_object_or_given(void *,void *,void *,int);
extern void moby_set_group_enabled(int,int);
extern void moby_attach_to_parent(void *,void *,void *,void *);
extern void moby_set_flag_bit(void *,int);
extern void entity_set_state_five(void *);
extern void boss_start_move_tier(void *,void *,int);
extern u8 *boss_get_attack_mode(void *);
extern float math_approach_target_with_direction_mode(void *,float,void *,int,float,float,float);
extern void moby_steer_aim_yaw_pal(void *);
extern void timer_start_countdown(int,float);
extern void load_scene_chunk_pal(int,int);
extern void hero_reset_position_and_direction_pal(void *,void *,int,int);
extern void level_capture_checkpoint_state(void *,void *);
extern void cam_reset_entry(void *);
extern void ship_start_second_phase_pal(void *,int);
extern void moby_mark_table_entry_flagged(int);
extern void moby_set_state(void *,int,int);

/* Runs the 16 scripted events of the Siberius ship sequence. Each event waits for its trigger, then moves from waiting to started to finished. */
void ship_run_sequence_events_pal(Moby *moby)
{
    Vec4 position, rotation;
    int i,j;
    SiberiusShipVars *vars=moby->pvars;
    u8 *part_vars, *boss;
    float *cursor;
    int *path;
    float distance_left;
    for(i=0;i<16;i++) {
        if(g_ship_sequence_event_states[i]==2) continue;
        switch(i) {
        case 0:
            if(g_ship_sequence_event_states[i]==0) {
                if(moby_count_group_not_in_state(*(int *)((u8 *)*(u8 **)((u8 *)((u8 *)vars->unk_0F4) + 0x68) + 0x94),-1)==0) {
                    snd_play_from_class_bank(1,0,vars->unk_0F4,0x11d9);
                    g_ship_sequence_event_states[i]=1;
                } else if((g_frame_l07_counter[0]&7)==(((int)vars->unk_0F4>>8)&7)) {
                    FastVecSub(&position,g_ship_checkpoint_states,((u8 *)vars->unk_0F4)+0x10);
                    vec_transform_by_object_or_given(vars->unk_0F4,&position,&position,0);
                    if(position.f[0]<-14.0f) {
                        snd_play_from_class_bank(1,0,vars->unk_0F4,0x11d9);
                        g_ship_sequence_event_states[i]=1;
                    }
                }
            } else {
                part_vars=*(u8 **)((u8 *)((u8 *)vars->unk_0F4) + 0x68);
                math_approach_target_with_direction_mode(part_vars+0x114,0.0f,part_vars+0x118,0,0.0025132746f,0.0025132746f,0.12566373f);
                if(*(float *)((u8 *)part_vars + 0x114)<=0) g_ship_sequence_event_states[i]=2;
            }
            break;
        case 2:
            if(g_ship_sequence_event_states[i]==0 && g_ship_rider_vars==(void *)vars->target_F8) {
                u8 *rider_vars=*(u8 **)((u8 *)g_ship_rider_vars + 0x68);
                int moby_index;
                moby_set_group_enabled(*(int *)((u8 *)rider_vars + 0x94),1);
                moby_index=*(int *)((u8 *)rider_vars + 0xb8);
                position.q=g_ship_sequence_start_pos;
                rotation.q=g_ship_sequence_start_rot;
                moby_attach_to_parent(g_moby_l07_array[0]+(moby_index<<8),(void *)vars->target_F8,&position,&rotation);
                g_ship_sequence_event_states[i]=2;
            }
            break;
        case 1:
            if(g_ship_sequence_event_states[i]==0) {
                part_vars=*(u8 **)((u8 *)((u8 *)(void *)vars->target_F8) + 0x68);
                if(moby_count_group_not_in_state(*(int *)((u8 *)part_vars + 0x94),-1)<3) {
                    moby_set_flag_bit(g_moby_l07_array[0]+(*(int *)((u8 *)part_vars + 0xb8)<<8),1);
                    g_ship_sequence_event_states[i]=2;
                }
            }
            break;
        case 3:
            if(g_ship_sequence_event_states[i]==0) {
                part_vars=*(u8 **)((u8 *)((u8 *)(void *)vars->target_F8) + 0x68);
                if(moby_count_group_not_in_state(*(int *)((u8 *)part_vars + 0x98),-1)==0 && moby_count_group_not_in_state(*(int *)((u8 *)part_vars + 0x9c),-1)==0) {
                    entity_set_state_five(g_moby_l07_array[0]+(*(int *)((u8 *)*(u8 **)((u8 *)((u8 *)(void *)vars->target_F8) + 0x68) + 0xb8)<<8));
                    boss_start_move_tier(g_moby_l07_array[0]+(vars->unk_0C4<<8),(void *)vars->target_F8,0);
                    g_ship_sequence_event_states[i]=2;
                } else if((g_frame_l07_counter[0]&7)==(((int)(void *)vars->target_F8>>8)&7)) {
                    FastVecSub(&position,g_ship_checkpoint_states,((u8 *)(void *)vars->target_F8)+0x10);
                    vec_transform_by_object_or_given((void *)vars->target_F8,&position,&position,0);
                    if(position.f[0]<-12.0f) {
                        entity_set_state_five(sibEntities+(*(int *)((u8 *)*(u8 **)((u8 *)((u8 *)(void *)vars->target_F8) + 0x68) + 0xb8)<<8));
                        boss_start_move_tier(g_moby_l07_array[0]+(vars->unk_0C4<<8),(void *)vars->target_F8,0);
                        g_ship_sequence_event_states[i]=2;
                    }
                }
            }
            break;
        case 4:
            if(g_ship_sequence_event_states[i]==0) {
                if(boss_get_attack_mode(g_moby_l07_array[0]+(vars->unk_0C4<<8))==1) {
                    g_ship_sequence_event_states[i]=1;
                    break;
                }
                if(g_ship_sequence_event_states[3]==2) moby_steer_aim_yaw_pal(moby);
            } else {
                Motion *motion=(Motion *)*(u8 **)((u8 *)((u8 *)vars->unk_0F4) + 0x68);
                path=g_path_l07_table[motion->path];
                cursor=motion->distance;
                for(j=0;j<3;j++,cursor++) {
                    *cursor-=motion->speed*0.1f;
                    if(*cursor<0) *cursor+=(float)*path;
                }
                distance_left=motion->distance[0]-motion->start;
                if(distance_left<0) distance_left+=(float)*path;
                if(distance_left<=32.5f) {
                    g_ship_sequence_event_states[i]=2;
                    g_ship_sequence_event_states[5]=1;
                    snd_play_from_class_bank(1,0,(void *)vars->target_F8,0x11d9);
                }
            }
            break;
        case 5:
            if(g_ship_sequence_event_states[i]!=0) {
                part_vars=*(u8 **)((u8 *)((u8 *)vars->unk_0FC) + 0x68);
                math_approach_target_with_direction_mode(part_vars+0x110,0.0f,part_vars+0x118,0,0.0025132746f,0.0025132746f,0.12566373f);
                if(*(float *)((u8 *)part_vars + 0x110)>=0) g_ship_sequence_event_states[i]=2;
            }
            break;
        case 6:
            if(g_ship_sequence_event_states[i]==0 && g_lift_state.riding==vars->unk_0FC && g_lift_state.ridingFlag) {
                moby_set_group_enabled(*(int *)((u8 *)*(u8 **)((u8 *)((u8 *)vars->unk_0FC) + 0x68) + 0x94),1);
                g_ship_sequence_event_states[i]=2;
            }
            break;
        case 7:
            if(g_ship_sequence_event_states[i]==0) {
                part_vars=*(u8 **)((u8 *)((u8 *)vars->unk_0FC) + 0x68);
                if(moby_count_group_not_in_state(*(int *)((u8 *)part_vars + 0xa0),-1)==0) {
                    *(int *)((u8 *)part_vars + 0x16cc)=snd_play_from_class_bank(2,4,vars->unk_0FC,0x11d9);
                    g_ship_sequence_event_states[i]=2; *(float *)((u8 *)part_vars + 0x16c8)=6.0f;
                }
            }
            break;
        case 8:
            if(g_ship_sequence_event_states[i]==0) {
                part_vars=*(u8 **)((u8 *)((u8 *)vars->unk_0FC) + 0x68);
                if(moby_count_group_not_in_state(*(int *)((u8 *)part_vars + 0x98),-1)==0 && moby_count_group_not_in_state(*(int *)((u8 *)part_vars + 0x9c),-1)==0) {
                    g_ship_sequence_event_states[i]=1;
                    snd_play_from_class_bank(1,0,vars->unk_0FC,0x11d9);
                } else if((g_frame_l07_counter[0]&7)==(((int)vars->unk_0FC>>8)&7)) {
                    FastVecSub(&position,g_ship_checkpoint_states,((u8 *)vars->unk_0FC)+0x10);
                    vec_transform_by_object_or_given(vars->unk_0FC,&position,&position,0);
                    if(position.f[0]<-14.0f) {
                        g_ship_sequence_event_states[i]=1;
                        snd_play_from_class_bank(1,0,vars->unk_0FC,0x11d9);
                    }
                }
            } else {
                part_vars=*(u8 **)((u8 *)((u8 *)vars->unk_0FC) + 0x68);
                math_approach_target_with_direction_mode(part_vars+0x114,0.0f,part_vars+0x118,0,0.0025132746f,0.0025132746f,0.12566373f);
                if(*(float *)((u8 *)part_vars + 0x114)<=0) g_ship_sequence_event_states[i]=2;
            }
            break;
        case 9:
            if(g_ship_sequence_event_states[i]==0 && g_lift_state.ridingFlag && g_lift_state.riding==(void *)vars->target_100) {
                FastVecSub(&position,&g_lift_state.position,((u8 *)(void *)vars->target_100)+0x10);
                vec_transform_by_object_or_given((void *)vars->target_100,&position,&position,0);
                if(position.f[2]>5.8f) {
                    boss_start_move_tier(sibEntities+(vars->unk_0C4<<8),(void *)vars->target_100,1);
                    g_ship_sequence_event_states[i]=2;
                }
            }
            break;
        case 10:
            if(g_ship_sequence_event_states[i]==0) {
                boss=g_moby_l07_array[0]+(vars->unk_0C4<<8);
                if(boss_get_attack_mode(boss)==2 && *(u16 *)(boss+0x96)>=101 && g_hero.state.control_mode!=HERO_MODE_DYING && g_hero.state.control_mode!=HERO_MODE_HURT) g_ship_sequence_event_states[i]=1;
                else if(g_ship_sequence_event_states[9]==2) moby_steer_aim_yaw_pal(moby);
            } else if(g_ship_sequence_event_states[i]==1) {
                timer_start_countdown(5,8.0f);
                if(g_ship_fade_amount[0]>=1.0f && g_hero_l07_state_block.phase==1) {
                    g_hero_l07_state_block.phase=50;
                    g_ship_sequence_event_states[i]=2;
                    load_scene_chunk_pal(0,0);
                    rotation.q=0; rotation.f[2]=g_hero_reset_offset_z[0]; position.q=(VecQuad)rotation.q;
                    hero_reset_position_and_direction_pal(&g_hero_l07_reset_position,&position,0,1);
                    level_capture_checkpoint_state(g_ship_checkpoint_states,&g_ship_checkpoint_states[1]);
                    cam_reset_entry(vars->unk_0D8);
                    {
                        u8 *child=(void *)vars->target_100;
                        int mode=vars->mode;
                        g_snowfall_target_moby=0;
                        ship_start_second_phase_pal(child,mode);
                    }
                    moby_mark_table_entry_flagged(moby->mission);
                    moby_set_state(moby,2,-1);
                }
            }
            break;
        }
    }
}
