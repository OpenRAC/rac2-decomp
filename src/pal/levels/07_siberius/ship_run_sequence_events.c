#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/math.h"
#include "globals/hero_state_block.h"
#include "structs/camera.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/siberius_ship.h"
#include "structs/vector.h"
#include "pal_frames.h"


extern u8 g_ship_sequence_event_states[] __attribute__((sda));
extern int g_level_frame_count_l07[] __attribute__((sda));
extern VecQuad g_ship_sequence_start_pos __attribute__((sda));
extern VecQuad g_ship_sequence_start_rot MACRO_ADDR;
extern Moby *g_moby_pool_start_l07[] __attribute__((sda));
extern u8 *sibEntities SDATA(D_L07_001B22DC);
extern LevelPath *g_paths_l07[] NOT_SDA;
extern float g_black_fade_l07[] __attribute__((sda));
extern CameraSystem g_camera_l07;
extern float g_hero_reset_offset_z[] __attribute__((sda));
extern VecQuad g_hero_reset_position_l07 __attribute__((sda));
extern u8 *g_turret_target_moby_l07 MACRO_ADDR;
extern void moby_attach_to_parent(void *,void *,void *,void *);
extern void entity_set_state_five(void *);
extern void boss_start_move_tier(void *,void *,int);
extern u8 *boss_get_attack_mode(void *);
extern float math_approach_target_with_direction_mode(void *,float,void *,int,float,float,float);
extern void moby_steer_aim_yaw_pal(void *);
extern void level_load_chunk_pal(int,int);
extern void hero_reset_position_and_direction_pal(void *,void *,int,int);
extern void ship_start_second_phase_pal(void *,int);

/* Runs the 16 scripted events of the Siberius ship sequence. Each event waits for its trigger, then moves from waiting to started to finished. */
void ship_run_sequence_events_pal(Moby *moby)
{
    Vec4 position, rotation;
    int i,j;
    SiberiusShipVars *vars=moby->pvars;
    SiberiusShipVars *part_vars;
    Moby *target;
    float *cursor;
    LevelPath *path;
    float remaining;
    for(i=0;i<16;i++) {
        if(g_ship_sequence_event_states[i]==2) continue;
        switch(i) {
        case 0:
            if(g_ship_sequence_event_states[i]==0) {
                if(moby_count_group_not_in_state(((SiberiusShipVars *)vars->ship_part->pvars)->groups[0],-1)==0) {
                    snd_play_from_class_bank(1,0,vars->ship_part,0x11d9);
                    g_ship_sequence_event_states[i]=1;
                } else if((g_level_frame_count_l07[0]&7)==(((int)vars->ship_part>>8)&7)) {
                    FastVecSub(&position,g_hero.motion.pos,vars->ship_part->position);
                    vec_transform_by_object_or_given(vars->ship_part,&position,&position,0);
                    if(position.f[0]<-14.0f) {
                        snd_play_from_class_bank(1,0,vars->ship_part,0x11d9);
                        g_ship_sequence_event_states[i]=1;
                    }
                }
            } else {
                part_vars=vars->ship_part->pvars;
                math_approach_target_with_direction_mode(&part_vars->hatch_angle_2,0.0f,&part_vars->hatch_velocity,0,PAL_ACCEL(DEG_PER_SEC(6)),PAL_ACCEL(DEG_PER_SEC(6)),PAL_SPEED(PER_SEC(DEG(360))));
                if(part_vars->hatch_angle_2<=0) g_ship_sequence_event_states[i]=2;
            }
            break;
        case 2:
            if(g_ship_sequence_event_states[i]==0 && (u8 *)g_hero.platform_moby==(void *)vars->target_F8) {
                u8 *rider_vars=g_hero.platform_moby->pvars;
                int idx;
                moby_switch_group(((SiberiusShipVars *)rider_vars)->groups[0],1);
                idx=((SiberiusShipVars *)rider_vars)->switch_moby;
                position.q=g_ship_sequence_start_pos;
                rotation.q=g_ship_sequence_start_rot;
                moby_attach_to_parent(&g_moby_pool_start_l07[0][idx],vars->target_F8,&position,&rotation);
                g_ship_sequence_event_states[i]=2;
            }
            break;
        case 1:
            if(g_ship_sequence_event_states[i]==0) {
                part_vars=vars->target_F8->pvars;
                if(moby_count_group_not_in_state(part_vars->groups[0],-1)<3) {
                    moby_switch(&g_moby_pool_start_l07[0][part_vars->switch_moby],1);
                    g_ship_sequence_event_states[i]=2;
                }
            }
            break;
        case 3:
            if(g_ship_sequence_event_states[i]==0) {
                part_vars=vars->target_F8->pvars;
                if(moby_count_group_not_in_state(part_vars->groups[1],-1)==0 && moby_count_group_not_in_state(part_vars->groups[2],-1)==0) {
                    entity_set_state_five(&g_moby_pool_start_l07[0][((SiberiusShipVars *)vars->target_F8->pvars)->switch_moby]);
                    boss_start_move_tier(&g_moby_pool_start_l07[0][vars->linked_moby],vars->target_F8,0);
                    g_ship_sequence_event_states[i]=2;
                } else if((g_level_frame_count_l07[0]&7)==(((int)(void *)vars->target_F8>>8)&7)) {
                    FastVecSub(&position,g_hero.motion.pos,vars->target_F8->position);
                    vec_transform_by_object_or_given(vars->target_F8,&position,&position,0);
                    if(position.f[0]<-12.0f) {
                        entity_set_state_five(sibEntities+(((SiberiusShipVars *)vars->target_F8->pvars)->switch_moby<<8));
                        boss_start_move_tier(&g_moby_pool_start_l07[0][vars->linked_moby],vars->target_F8,0);
                        g_ship_sequence_event_states[i]=2;
                    }
                }
            }
            break;
        case 4:
            if(g_ship_sequence_event_states[i]==0) {
                if(boss_get_attack_mode(&g_moby_pool_start_l07[0][vars->linked_moby])==1) {
                    g_ship_sequence_event_states[i]=1;
                    break;
                }
                if(g_ship_sequence_event_states[3]==2) moby_steer_aim_yaw_pal(moby);
            } else {
                SiberiusShipVars *motion=(SiberiusShipVars *)vars->ship_part->pvars;
                path=(int *)g_paths_l07[motion->pathid];
                cursor=motion->distance;
                for(j=0;j<3;j++,cursor++) {
                    *cursor-=motion->fly_height*0.1f;
                    if(*cursor<0) *cursor+=(float)path->count;
                }
                remaining=motion->distance[0]-motion->start;
                if(remaining<0) remaining+=(float)path->count;
                if(remaining<=32.5f) {
                    g_ship_sequence_event_states[i]=2;
                    g_ship_sequence_event_states[5]=1;
                    snd_play_from_class_bank(1,0,vars->target_F8,0x11d9);
                }
            }
            break;
        case 5:
            if(g_ship_sequence_event_states[i]!=0) {
                part_vars=((u8 *)((Moby *)vars->lift_moby)->pvars);
                math_approach_target_with_direction_mode(&part_vars->hatch_angle,0.0f,&part_vars->hatch_velocity,0,PAL_ACCEL(DEG_PER_SEC(6)),PAL_ACCEL(DEG_PER_SEC(6)),PAL_SPEED(PER_SEC(DEG(360))));
                if(part_vars->hatch_angle>=0) g_ship_sequence_event_states[i]=2;
            }
            break;
        case 6:
            if(g_ship_sequence_event_states[i]==0 && (u8 *)g_hero.ground_moby==vars->lift_moby && g_hero.grounded_frames) {
                moby_switch_group(((SiberiusShipVars *)(u8 *)((Moby *)vars->lift_moby)->pvars)->groups[0],1);
                g_ship_sequence_event_states[i]=2;
            }
            break;
        case 7:
            if(g_ship_sequence_event_states[i]==0) {
                part_vars=((u8 *)((Moby *)vars->lift_moby)->pvars);
                if(moby_count_group_not_in_state(part_vars->guard_group,-1)==0) {
                    part_vars->sound_id=snd_play_from_class_bank(2,4,vars->lift_moby,0x11d9);
                    g_ship_sequence_event_states[i]=2; part_vars->tilt_goal=6.0f;
                }
            }
            break;
        case 8:
            if(g_ship_sequence_event_states[i]==0) {
                part_vars=((u8 *)((Moby *)vars->lift_moby)->pvars);
                if(moby_count_group_not_in_state(part_vars->groups[1],-1)==0 && moby_count_group_not_in_state(part_vars->groups[2],-1)==0) {
                    g_ship_sequence_event_states[i]=1;
                    snd_play_from_class_bank(1,0,vars->lift_moby,0x11d9);
                } else if((g_level_frame_count_l07[0]&7)==(((int)vars->lift_moby>>8)&7)) {
                    FastVecSub(&position,g_hero.motion.pos,(vars->lift_moby)+0x10);
                    vec_transform_by_object_or_given(vars->lift_moby,&position,&position,0);
                    if(position.f[0]<-14.0f) {
                        g_ship_sequence_event_states[i]=1;
                        snd_play_from_class_bank(1,0,vars->lift_moby,0x11d9);
                    }
                }
            } else {
                part_vars=((u8 *)((Moby *)vars->lift_moby)->pvars);
                math_approach_target_with_direction_mode(&part_vars->hatch_angle_2,0.0f,&part_vars->hatch_velocity,0,PAL_ACCEL(DEG_PER_SEC(6)),PAL_ACCEL(DEG_PER_SEC(6)),PAL_SPEED(PER_SEC(DEG(360))));
                if(part_vars->hatch_angle_2<=0) g_ship_sequence_event_states[i]=2;
            }
            break;
        case 9:
            if(g_ship_sequence_event_states[i]==0 && g_hero.grounded_frames && (u8 *)g_hero.ground_moby==(void *)vars->target_100) {
                FastVecSub(&position,g_hero.ground_point,vars->target_100->position);
                vec_transform_by_object_or_given(vars->target_100,&position,&position,0);
                if(position.f[2]>5.8f) {
                    boss_start_move_tier(sibEntities+(vars->linked_moby<<8),vars->target_100,1);
                    g_ship_sequence_event_states[i]=2;
                }
            }
            break;
        case 10:
            if(g_ship_sequence_event_states[i]==0) {
                target=&g_moby_pool_start_l07[0][vars->linked_moby];
                if(boss_get_attack_mode(target)==2 && target->state_time>=PAL_FRAMES(121) && g_hero.state.control_mode!=HERO_MODE_DYING && g_hero.state.control_mode!=HERO_MODE_HURT) g_ship_sequence_event_states[i]=1;
                else if(g_ship_sequence_event_states[9]==2) moby_steer_aim_yaw_pal(moby);
            } else if(g_ship_sequence_event_states[i]==1) {
                timer_start_countdown(5,8.0f);
                if(g_black_fade_l07[0]>=1.0f && g_camera_l07.follow.black_fade_hold==1) {
                    g_camera_l07.follow.black_fade_hold=PAL_FRAMES(60);
                    g_ship_sequence_event_states[i]=2;
                    level_load_chunk_pal(0,0);
                    rotation.q=0; rotation.f[2]=g_hero_reset_offset_z[0]; position.q=(VecQuad)rotation.q;
                    hero_reset_position_and_direction_pal(&g_hero_reset_position_l07,&position,0,1);
                    level_capture_checkpoint_state(g_hero.motion.pos,g_hero.motion.rot);
                    cam_reset_entry(vars->camera);
                    {
                        Moby *child=vars->target_100;
                        int mode=vars->mode;
                        g_turret_target_moby_l07=0;
                        ship_start_second_phase_pal(child,mode);
                    }
                    mission_set_done(moby->mission);
                    moby_set_state(moby,2,-1);
                }
            }
            break;
        }
    }
}
