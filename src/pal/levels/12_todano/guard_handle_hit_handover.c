#include "common.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/text.h"
#include "game/animation.h"
#include "vector_math.h"
#include "globals/contact_push_entry.h"

#include "pvars/trooper.h"
#include "structs/moby.h"
typedef struct TodanoPartnerBlock { float x[12]; } TodanoPartnerBlock;
extern ContactPushEntry g_contact_l12_push_table[];
extern u8 g_hero_prev_position[];
extern void guard_init_state_with_partner_pal(u8 *);
extern void enemy_apply_stored_values_helper(u8 *);
extern void path_hand_state_to_nearest_pal(u8 *);
extern void guard_update_aim_point(u8 *);
extern int moby_apply_damage_to_object_pal(u8 *, void *, int);
extern int part_spawn_damage_debris_pal(u8 *, void *, void *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern int weapon_select_aim_target(u8 *, int, int, int, float, float);
extern u8 g_hero_l12_state_records[];
extern s32 g_moby_list_start __attribute__((sda));
extern s32 D_L12_001B2E9C_2;
extern u16 *g_moby_l12_group_lists[];
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_cheats MACRO_ADDR;
extern u32 g_object_state_flags_f, g_pad_held_flags;
extern u8 g_requirement_queue[];
extern s32 *g_path_zone_table[];
extern void anim_start_blended_pal(void *, s32, s32, s32);

/* Handles the guard being hurt (PAL). When it is hit or dies, it hands its helper objects over to its partner object and resets itself. */
void guard_handle_hit_handover_pal(Moby *moby) {
    TrooperVars *vars = moby->pvars;
    int old, result;
    if (!moby->behavior) guard_init_state_with_partner_pal(moby);
    if (moby->hit_slot == MOBY_NO_HIT) {
        Moby *partner=vars->torso;
        if (partner && partner->oclass==0x114B && partner->state!=254 && partner->state!=253) {
            int index;
            if (partner->hit_slot!=255) {
                ContactPushEntry *slots=g_contact_l12_push_table;
                index=partner->hit_slot;
                if (slots[index].object==partner) {
                    moby->hit_slot=index;
                    slots[moby->hit_slot].object=moby;
                }
            }
        }
    }
    old=moby->state;
    result=moby_apply_damage_to_object_pal(moby,&vars->reaction.fade.timer,0);
    if (result) {
        enemy_apply_stored_values_helper(moby);
        if (vars->torso) {
            if (result==4) {
                u8 *block_ptr; int i; int alive;
                moby->flags&=~MOBY_IS_TARGET;
                vars->torso->flags&=0xEFFF;
                vars->torso->parts_left|=0x300;
                vars->info.health=0;
                block_ptr=*(u8 **)(((u8 *)vars->torso)+0x68);
                *(TodanoPartnerBlock *)(block_ptr+0x20)=*(TodanoPartnerBlock *)&vars->info.health;
                part_spawn_damage_debris_pal(vars->torso,block_ptr+0x50,block_ptr+0x20);
                path_hand_state_to_nearest_pal(moby);
                SpawnExplosionEffects_pal(vars->torso,vars->reaction.velocity,0,0,0,4,0,0,2,1,9,1,-1,0,0,0,-1,0,0x810001);
                moby_destroy_linked(moby);
                if (old>=4 && !math_random_int_below(2)) {
                    if (moby->next_seq!=17) anim_start_blended_pal(moby,17,0,5);
                    vars->reaction.land_anim_time=vars->reaction.big_land_time;
                    vars->reaction.top_anim_time=vars->reaction.big_top_time;
                    *(s32 *)&vars->reaction.area_path=-1;
                    FastVecScale(vars->reaction.velocity,vars->reaction.velocity,0.05f);
                } else qzero(vars->reaction.velocity);
                alive=1;
                block_ptr=((u8 *)vars->arms);
                for(i=1;i>=0;i--,block_ptr+=4) {
                    if (*(u8 **)block_ptr) {
                        *(u16 *)(*(u8 **)block_ptr+0x34)&=0xFFFD;
                        *(u16 *)(*(u8 **)block_ptr+0x34)&=0xFFFE;
                        (*(u8 **)block_ptr)[0x31]=alive;
                        *(u8 **)block_ptr=0;
                    }
                }
            } else {
                u8 *block_ptr; Moby *other; int i;
                block_ptr=*(u8 **)(((u8 *)vars->torso)+0x68);
                *(TodanoPartnerBlock *)(block_ptr+0x20)=*(TodanoPartnerBlock *)&vars->info.health;
                part_spawn_damage_debris_pal(vars->torso,block_ptr+0x50,block_ptr+0x20);
                anim_start_blended_pal(vars->torso,moby->next_seq,0,2);
                vars->torso->anim_speed=moby->anim_speed;
                if (!(vars->torso->parts_left&0x80)) {
                    vars->is_blind=1;
                    if(moby->behavior!=9) moby_set_state(moby,13,8);
                }
                { u8 *partner=vars->torso;
                if(!(*(u16 *)(partner+0x7C)&0x10)) *(u16 *)(partner+0x7C)|=0x100; }
                { u8 *partner=vars->torso;
                if(!(*(u16 *)(partner+0x7C)&0x20)) *(u16 *)(partner+0x7C)|=0x200; }
                for(i=0;i<2;i++) {
                    block_ptr=((u8 *)vars->arms)+i*4;
                    other=*(u8 **)block_ptr;
                    if(other && !((vars->torso->parts_left>>(i+4))&1)) {
                        other->flags&=~MOBY_NO_UPDATE;
                        *(u8 **)block_ptr=0;
                    }
                }
            }
        }
    }
    if(moby->in_view && fast_vec_dist(moby->position,g_hero_prev_position)<24.0f) {
        moby_update_ground_check(moby); moby->shadow_range=22;
    }
    weapon_select_aim_target(moby,vars->area,0,0,0,0);
    guard_update_aim_point(moby);
}

extern f32 math_approach_target_with_direction_mode(void *,void *,int,float,float,float,float);
extern void guard_spray_flame_sprites_pal(u8 *);

/* Aims the guard's partner object and its two hand objects at the target, and shakes them randomly when the guard is stunned (PAL). */
void guard_aim_partner_hands_pal(Moby *moby) {
    TrooperVars *vars=moby->pvars; float vec[4]; int i;
    u8 *partner=vars->torso;
    if(partner && *(short *)(partner+0xAA)==0x114B && partner[0x20]!=254 && partner[0x20]!=253) {
        moby_copy_color(moby,partner);
        moby_transform_joint_to_world(moby,0,vars->torso->position);
        math_approach_target_with_direction_mode(((u8 *)vars->torso)+0xF8,&vars->torso_turn_velocity,0,vars->torso_yaw,*(f32 *)&vars->move.turn_accel,*(f32 *)&vars->move.turn_braking,vars->move.max_turn_speed);
        vars->torso->anim_speed=moby->anim_speed;
        if(moby->state>=1 && moby->state<=3) guard_spray_flame_sprites_pal(moby);
        if(vars->aim.found==1 && !vars->is_blind) {
            moby_transform_joint_to_world(vars->torso,4,vec);
            FastVecSub(vec,vars->aim.position,vec);
            *(f32 *)&vars->torso_turn.goal[1]=fast_subtract_rotations(-fast_arc_tan(vec_length_xy(vec),vec[2]),*(float *)(((u8 *)vars->torso)+0xF4));
            *(f32 *)&vars->torso_turn.goal[2]=fast_subtract_rotations(fast_arc_tan(vec[0],vec[1]),*(float *)(((u8 *)vars->torso)+0xF8));
        }
        joint_turn_update(vars->torso,&vars->torso_turn,3,0.028800001f,0.43200004f);
        if(!vars->is_blind && vars->torso->seq>=8 && vars->torso->seq<11) {
                for(i=0;i<2;i++) {
                    u8 *hand_vars=(u8 *)vars+i*0x80;
                    if((vars->torso->parts_left>>(i+4))&1) {
                        moby_transform_joint_to_world(vars->torso,i,vec);
                        FastVecSub(vec,vars->aim.position,vec);
                        *(float *)(hand_vars+0x384)=-fast_arc_tan(vec_length_xy(vec),vec[2]);
                        *(float *)(hand_vars+0x388)=fast_subtract_rotations(fast_arc_tan(vec[0],vec[1]),*(float *)(((u8 *)vars->torso)+0xF8));
                        if(i) { if(*(float *)(hand_vars+0x388)>0.087266475f) *(float *)(hand_vars+0x388)=0.087266475f; }
                        else { if(vars->arm_turns[0].goal[2]<-0.087266475f) vars->arm_turns[0].goal[2]=-0.087266475f; }
                    }
                }
        } else if(vars->is_blind) {
            u8 *hand_vars=vars;
            for(i=1;i>=0;i--,hand_vars+=0x80) {
                *(float *)(hand_vars+0x384)=math_random_float_range(-1.57079637f,1.57079637f)*0.5f;
                *(float *)(hand_vars+0x388)=math_random_float_range(-1.57079637f,1.57079637f)*0.5f;
            }
        }
        for(i=0;i<2;i++) joint_turn_update(vars->torso,((u8 *)vars->arm_turns)+i*0x80,i+7,0.028800001f,0.43200004f);
    }
}
