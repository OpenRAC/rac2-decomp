#include "common.h"
#include "structs/path.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/text.h"
#include "game/animation.h"
#include "vector_math.h"
#include "moby_classes.h"
#include "structs/impact.h"

#include "pvars/trooper.h"
#include "structs/moby.h"

typedef struct TodanoPartnerBlock { float x[12]; } TodanoPartnerBlock;

typedef struct {
    /* 0x000 */ u8 pad_000[0x384];
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ f32 unk_388;
} GuardAimPartnerHandsJointVars;

extern Impact g_impact_queue_l12[];
extern CameraSystem g_camera_l12;
extern void InitStateDataWithPartner_pal(u8 *);
extern void enemy_apply_stored_values_helper(u8 *);
extern void path_hand_state_to_nearest_pal(u8 *);
extern void guard_update_aim_point(u8 *);
extern int moby_apply_damage_to_object_pal(u8 *, void *, int);
extern int part_spawn_damage_debris_pal(u8 *, void *, void *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern int weapon_select_aim_target(u8 *, int, int, int, float, float);
extern void anim_start_blended_pal(void *, s32, s32, s32);

/* Handles the guard being hurt (PAL). When it is hit or dies, it hands its helper objects over to its partner object and resets itself. */
void guard_handle_hit_handover_pal(Moby *moby) {
    TrooperVars *vars = moby->pvars;
    int old_state, hit_result;
    if (!moby->behavior) InitStateDataWithPartner_pal(moby);
    if (moby->hit_slot == MOBY_NO_HIT) {
        Moby *partner=vars->torso;
        if (partner && partner->oclass==MOBY_CLASS_TROOPER_TORSO && partner->state!=MOBY_FREE && partner->state!=MOBY_DELETED) {
            int index;
            if (partner->hit_slot!=255) {
                Impact *slots=g_impact_queue_l12;
                index=partner->hit_slot;
                if (slots[index].target==partner) {
                    moby->hit_slot=index;
                    slots[moby->hit_slot].target=moby;
                }
            }
        }
    }
    old_state=moby->state;
    hit_result=moby_apply_damage_to_object_pal(moby,&vars->reaction.fade.timer,0);
    if (hit_result) {
        enemy_apply_stored_values_helper(moby);
        if (vars->torso) {
            if (hit_result==4) {
                u8 *p; int i; int alive;
                moby->flags&=~MOBY_IS_TARGET;
                vars->torso->flags&=0xEFFF;
                vars->torso->parts_left|=0x300;
                vars->info.health=0;
                p=vars->torso->pvars;
                *(TodanoPartnerBlock *)(p+0x20)=*(TodanoPartnerBlock *)&vars->info.health;
                part_spawn_damage_debris_pal(vars->torso,p+0x50,p+0x20);
                path_hand_state_to_nearest_pal(moby);
                SpawnExplosionEffects_pal(vars->torso,vars->reaction.velocity,0,0,0,4,0,0,2,1,9,1,-1,0,0,0,-1,0,0x810001);
                moby_destroy_linked(moby);
                if (old_state>=4 && !math_random_int_below(2)) {
                    if (moby->next_seq!=17) anim_start_blended_pal(moby,17,0,5);
                    vars->reaction.land_anim_time=vars->reaction.big_land_time;
                    vars->reaction.top_anim_time=vars->reaction.big_top_time;
                    vars->reaction.area_path=-1;
                    FastVecScale(vars->reaction.velocity,vars->reaction.velocity,0.05f);
                } else qzero(vars->reaction.velocity);
                alive=1;
                p=((u8 *)vars->arms);
                for(i=1;i>=0;i--,p+=4) {
                    if (*(u8 **)p) {
                        *(u16 *)(*(u8 **)p+0x34)&=0xFFFD;
                        *(u16 *)(*(u8 **)p+0x34)&=0xFFFE;
                        (*(u8 **)p)[0x31]=alive;
                        *(u8 **)p=0;
                    }
                }
            } else {
                u8 *p; Moby *other; int i;
                p=vars->torso->pvars;
                *(TodanoPartnerBlock *)(p+0x20)=*(TodanoPartnerBlock *)&vars->info.health;
                part_spawn_damage_debris_pal(vars->torso,p+0x50,p+0x20);
                anim_start_blended_pal(vars->torso,moby->next_seq,0,2);
                vars->torso->anim_speed=moby->anim_speed;
                if (!(vars->torso->parts_left&0x80)) {
                    vars->is_blind=1;
                    if(moby->behavior!=TROOPER_IS_HIT) moby_set_state(moby,TROOPER_SHOOTS_WILDLY,TROOPER_IS_BLIND);
                }
                { Moby *partner=vars->torso;
                if(!(partner->parts_left&0x10)) partner->parts_left|=0x100; }
                { Moby *partner=vars->torso;
                if(!(partner->parts_left&0x20)) partner->parts_left|=0x200; }
                for(i=0;i<2;i++) {
                    p=((u8 *)vars->arms)+i*4;
                    other=*(u8 **)p;
                    if(other && !((vars->torso->parts_left>>(i+4))&1)) {
                        other->flags&=~MOBY_NO_UPDATE;
                        *(u8 **)p=0;
                    }
                }
            }
        }
    }
    if(moby->in_view && fast_vec_dist(moby->position,g_camera_l12.pos)<24.0f) {
        moby_update_ground_check(moby); moby->shadow_range=22;
    }
    weapon_select_aim_target(moby, vars->area, 0, 0, 0, 0);
    guard_update_aim_point(moby);
}

extern f32 math_approach_target_with_direction_mode(void *,void *,int,float,float,float,float);
extern void guard_spray_flame_sprites_l12_pal(u8 *);

/* Aims the guard's partner object and its two hand objects at the target, and shakes them randomly when the guard is stunned (PAL). */
void guard_aim_partner_hands_pal(Moby *moby) {
    TrooperVars *vars=moby->pvars; float vec[4]; int i;
    Moby *p=vars->torso;
    if(p && p->oclass==MOBY_CLASS_TROOPER_TORSO && p->state!=254 && p->state!=253) {
        moby_copy_color(moby,p);
        moby_transform_joint_to_world(moby,0,vars->torso->position);
        math_approach_target_with_direction_mode(((u8 *)vars->torso)+0xF8,&vars->torso_turn_velocity,0,vars->torso_yaw,vars->move.turn_accel,vars->move.turn_braking,vars->move.max_turn_speed);
        vars->torso->anim_speed=moby->anim_speed;
        if(moby->state>=1 && moby->state<=TROOPER_FOLLOWS_PATH) guard_spray_flame_sprites_l12_pal(moby);
        if(vars->aim.found==1 && !vars->is_blind) {
            moby_transform_joint_to_world(vars->torso,4,vec);
            FastVecSub(vec,vars->aim.position,vec);
            vars->torso_turn.goal[1]=fast_subtract_rotations(-fast_arc_tan(vec_length_xy(vec),vec[2]),vars->torso->rot[1]);
            vars->torso_turn.goal[2]=fast_subtract_rotations(fast_arc_tan(vec[0],vec[1]),vars->torso->rot[2]);
        }
        joint_turn_update(vars->torso,&vars->torso_turn,3,PAL_ACCEL(0.02f),PAL_ACCEL(0.3f));
        if(!vars->is_blind && vars->torso->seq>=8 && vars->torso->seq<11) {
                for(i=0;i<2;i++) {
                    u8 *joint_vars=(u8 *)vars+i*0x80;
                    if((vars->torso->parts_left>>(i+4))&1) {
                        moby_transform_joint_to_world(vars->torso,i,vec);
                        FastVecSub(vec,vars->aim.position,vec);
                        *(float *)(joint_vars+0x384)=-fast_arc_tan(vec_length_xy(vec),vec[2]);
                        *(float *)(joint_vars+0x388)=fast_subtract_rotations(fast_arc_tan(vec[0],vec[1]),vars->torso->rot[2]);
                        if(i) { if(*(float *)(joint_vars+0x388)>DEG(5)) *(float *)(joint_vars+0x388)=DEG(5); }
                        else { if(vars->arm_turns[0].goal[2]<-DEG(5)) vars->arm_turns[0].goal[2]=-DEG(5); }
                    }
                }
        } else if(vars->is_blind) {
            u8 *joint_vars=vars;
            for(i=1;i>=0;i--,joint_vars+=0x80) {
                ((GuardAimPartnerHandsJointVars *)joint_vars)->unk_384=math_random_float_range(-1.5707964f,1.5707964f)*0.5f;
                ((GuardAimPartnerHandsJointVars *)joint_vars)->unk_388=math_random_float_range(-1.5707964f,1.5707964f)*0.5f;
            }
        }
        for(i=0;i<2;i++) joint_turn_update(vars->torso,((u8 *)vars->arm_turns)+i*0x80,i+7,PAL_ACCEL(0.02f),PAL_ACCEL(0.3f));
    }
}
