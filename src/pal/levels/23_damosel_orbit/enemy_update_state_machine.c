/* func_PAL_L23_003C2268, the PAL copy of func_L23_003BEA00: the same C, where rename func_L23_003BF9B0 becomes func_PAL_L23_003C3258; rename func_0032C700 becomes func_PAL_L00_003FB330; rename func_L23_003BFFC0 becomes func_PAL_L23_003C3868; rename func_L23_003C00D0 becomes func_PAL_L23_003C3978; rename func_L23_003C01F8 becomes func_PAL_L23_003C3AA0; rename func_L23_003C1B58 becomes func_PAL_L23_003C5480; rename func_L11_003404E0 becomes func_PAL_L11_00342558; rename func_L23_003C02C8 becomes func_PAL_L23_003C3B70; rename func_002AEB60 becomes func_PAL_002AF6C0; rename func_L23_003BFE90 becomes func_PAL_L23_003C3738; rename func_L23_003C16D8 becomes func_PAL_L23_003C4FC0; rename func_L23_003C1AE8 becomes func_PAL_L23_003C5410; .... */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselEnemy2Vars {
    /* 0x00 */ u8 pad_00[0x26];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0x10];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 pad_3C[0xD4];
    /* 0x110 */ s16 unk_110;
    /* 0x112 */ u8 pad_112[0x62];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u16 unk_178;
    /* 0x17A */ u8 pad_17A[0x46];
    /* 0x1C0 */ f32 unk_1C0[4];
    /* 0x1D0 */ u8 pad_1D0[0x80];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 pad_254[0x1C];
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ u8 pad_274[0x8];
    /* 0x27C */ f32 distance;
    /* 0x280 */ u8 pad_280[0x20];
    /* 0x2A0 */ void *unk_2A0;
    /* 0x2A4 */ s16 unk_2A4;
    /* 0x2A6 */ s16 unk_2A6;
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 pad_2AC[0x54];
    /* 0x300 */ f32 unk_300[4];
    /* 0x310 */ u8 pad_310[0x10];
    /* 0x320 */ void *unk_320;
    /* 0x324 */ s16 unk_324;
    /* 0x326 */ s16 unk_326;
    /* 0x328 */ void *unk_328;
    /* 0x32C */ void *unk_32C;
    /* 0x330 */ f32 start_pos[4];
    /* 0x340 */ f32 target_pos[4];
    /* 0x350 */ u8 pad_350[0x64];
    /* 0x3B4 */ s32 sound;
    /* 0x3B8 */ f32 unk_3B8;
    /* 0x3BC */ s16 unk_3BC;
    /* 0x3BE */ s16 unk_3BE;
} DamoselEnemy2Vars;

/* func_PAL_L23_003C2268 is a unit of its own: it reads $gp (hence -g8) and has a switch.
   Two return types decide its bytes, and both are the callees' real ones:
   - func_PAL_L11_00342558 returns int: it leaves func_L02_00333480's status in v0, which that function
     sets on every path. A call's unused result still occupies v0 for a local set by the next insn,
     so the f110 test right after the call loads into v1 as retail does.
   - func_002A8F70 is void (002A7750-records.c): a result would change the post-reload ranking of
     its argument setup. */

typedef struct Moby_003BF9B0 Moby_003BF9B0;
typedef struct {
    u8 reserved_00[0x18]; u8 enabled,count,kind;
    u8 reserved_1b[0x65]; u8 payload[1];
} SDataCallDispatchContext;
extern int g_boss_part_age_counter,g_enemy_effect_param;
extern u8 *g_selected_moby;
extern float g_mothership_surface_radius,g_mothership_effect_radius,g_mothership_impact_param;
extern float g_boss_hit_point[4] __attribute__((aligned(16))) MACRO_ADDR;
extern float g_coll_line_hit_point_2[] __attribute__((aligned(16)));
extern float g_mothership_state_param_b;
extern float g_enemy_state_anim_blend __attribute__((sda));
extern int g_beam_level_limit __attribute__((sda));
extern float g_enemy_arrive_distance __attribute__((sda));
extern float g_enemy_timer_float_base __attribute__((sda));
extern float g_enemy_timer_float_alt __attribute__((sda));
extern float g_enemy_timer_float_idle __attribute__((sda));
extern float g_enemy_range __attribute__((sda));
extern float g_enemy_facing_limit __attribute__((sda));
extern float g_enemy_attack_time_limit __attribute__((sda));
extern float g_enemy_chase_time_limit __attribute__((sda));
extern float g_enemy_min_state_time __attribute__((sda));
extern float g_enemy_retreat_time_limit __attribute__((sda));
extern int g_enemy_high_health_threshold __attribute__((sda));
extern int g_enemy_low_health_threshold __attribute__((sda));
extern int g_enemy_flee_health_threshold __attribute__((sda));
extern void flying_enemy_init_and_update_pal(Moby_003BF9B0 *);
extern int boss_is_fight_state_four(void),boss_pick_random_ready_attack(void);
extern void moby_queue_hit_default_push(int,int,int,int,float);
extern void moby_queue_hit(int,int,int,int,int,float);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern u8 *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,float,float,int,int,int,void *);
extern void moby_clear_selected(char *),moby_stop_effects(char *);
extern void moby_reset_idle_clear_links(char *),enemy_reset_calm_pal(char *);
extern void enemy_relocate_near_hero_pal(char *),tether_update_glow_pal(char *);
extern void child_update_orientation_pal(char *),moby_tick_timers(char *);
extern void gfx_draw_pulsing_beam(void *);
extern void enemy_snap_to_ground_pal(char *,int);
extern void path_following_update_pal(u8 *);
extern float gravity_get_center_distance(char *);
extern void FastVecSub(void *,void *,void *);
extern float moby_measure_step_angle(char *,VecQuad *,char *);
extern float fast_vec_dist(void *,void *),FastVecLength(void *);
extern int IsPathClear(void *,void *,void *);
extern void mothership_project_point_onto_surface(char *,float);
extern unsigned long moby_dispatch_action_by_kind(void *,SDataCallDispatchContext *);
extern void snd_stop_voice(int);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float),FastVecScale(void *,void *,float);
extern int snd_play_from_class_bank(int,int,char *,int);
extern void stored_object_forward(int,int);
extern int flag_set_first_pending(u8 *),flag_set_second_pending(u8 *);
extern int snd_start_in_slot(int,int,int);
extern void moby_play_anim_and_link_pal(char *,int,int,int,int,float);
extern void hero_launch_hit_effect_pal(char *,float,int,int);
extern void moby_set_state(u8 *,s32,int);
extern void gfx_add_draw_callback_first(void (*)(void *),void *);
extern int moby_call_helper_with_blocks_pal(char *);
extern int CollLine(void *,void *,int,void *,void *);
extern float moby_get_anim_value(char *),math_random_float_range(float,float);
extern int math_is_value_within_step_pal(char *,float);
extern void *ribbon_trail_create(u8 *,u8 *,u8 *,u8,u8,float,float,float,float,short,short,int,int,int,int,int);
extern int actuator_play_pattern(unsigned int);

/* Runs the enemy's state machine: updates its distance to the hero, then handles its states (idle, charge, beam attack, retreat). (PAL) */
void enemy_update_state_machine_pal(Moby *moby)
{
    float difference[4] __attribute__((aligned(16))),point[4] __attribute__((aligned(16))),local[4] __attribute__((aligned(16)));
    DamoselEnemy2Vars *vars=moby->pvars;
    int facing,selected,index,mask;
    unsigned long flags;
    float distance,range;
    flying_enemy_init_and_update_pal((Moby_003BF9B0 *)moby);
    if (g_boss_part_age_counter>200) return;
    if (boss_is_fight_state_four())
        moby_queue_hit_default_push((int)moby,(int)moby,0x10000,(int)moby->position,(float)g_enemy_effect_param);
    selected=g_selected_moby==moby;
    facing=0;
    vars->unk_326=0;
    if (selected && (unsigned int)(moby->state-9)>2)
        moby_clear_selected((char *)moby);
    if (moby->state!=13) {
        vars->unk_270=gravity_get_center_distance(moby->position);
        FastVecSub(difference,(&g_hero.motion),moby->position);
        if (moby_measure_step_angle((char *)moby,(VecQuad *)difference,0)<=0.7853982f) facing=1;
        distance=fast_vec_dist((&g_hero.motion),moby->position);
        range=g_enemy_range;
        vars->distance=distance;
        vars->unk_324=0;
        if (distance<range)
            vars->unk_324=IsPathClear(moby,moby->position,(&g_hero.motion));
        qcopy(vars->unk_300, moby->position);
        mothership_project_point_onto_surface(vars->unk_300,0.0f);
    }
    if (moby->behavior==3) {
        flags=moby_dispatch_action_by_kind(moby,(SDataCallDispatchContext *)((char *)vars+0x140));
        if (vars->sound!=-1) {
            snd_stop_voice(vars->sound); vars->sound=-1;
        }
        if (moby->next_seq==8 && FastVecLength((char *)vars+0x1C0)>0.0f) {
            if (vars->unk_270<g_mothership_surface_radius) mothership_project_point_onto_surface(moby->position,0.0f);
            *(VecQuad *)local=0; local[2]=vars->unk_174;
            *(VecQuad *)point=*(VecQuad *)local;
            matrix_mul_vec3(point,point,moby->rot_rows);
            FastVecAdd(point,point,moby->position);
            vec_scale_to_length(difference,vars->unk_1C0,4.0f);
            FastVecAdd(point,point,difference);
            coll_sweep_from_object(moby,point,0x90000,0,1,0,5.0f,100.0f,0.0f);
        }
        if ((vars->unk_178&1) && vars->unk_2A4==0) {
            snd_play_from_class_bank(5,0,(char *)moby,0x7E5);
            SpawnExplosion_pal(((char *)vars->unk_2A0)+0x10,1,35,20,20,20,45,1,2.5f,20.0f,1,0,0,0);
            vars->unk_2A4=1;
            if (vars->unk_38==(char *)g_hero.moby) {
                qcopy(difference, moby->position);
                mothership_project_point_onto_surface((char *)difference,0.0f);
                index=boss_pick_random_ready_attack();
                if (index!=-1) stored_object_forward((int)(&g_hero.motion),index);
            }
            qcopy(moby->position, (&g_hero.motion));
            mothership_project_point_onto_surface(moby->position,(-g_mothership_surface_radius)*2.0f);
        }
        if ((flags & 1UL) == 1UL) moby_reset_idle_clear_links((char *)moby);
        else if (flag_set_first_pending(moby) && moby->next_seq==8) {
            snd_start_in_slot(31,0,0);
            moby_play_anim_and_link_pal((char *)moby,8,0,3,2,1.0f);
            vars->unk_26=21; vars->unk_2A6=0;
            SpawnExplosion_pal(((char *)vars->unk_2A0)+0x10,0,10,15,15,15,15,0,1.0f,20.0f,0,0,0,0);
        } else if ((flags & 2UL) == 2UL) moby_set_state(moby,5,0);
    }
    switch (moby->state) {
    case 5:
        if (flag_set_second_pending(moby)) {
            moby_play_anim_and_link_pal((char *)moby,3,0,3,3,1.0f);
            if (vars->sound!=-1) { snd_stop_voice(vars->sound); vars->sound=-1; }
        }
        if (moby->state_time>7) moby_set_state(moby,7,1);
        else if (moby->state_time>=9) {
            mask=0;
            if (moby->next_seq!=3) mask|=1;
            if (((u8 *)((char *)vars->unk_2A0))[0x43]!=3) mask|=2;
            if (mask) moby_play_anim_and_link_pal((char *)moby,3,0,17,mask,1.0f);
            moby_call_helper_with_blocks_pal((char *)moby);
        }
        break;
    case 1:
        if (flag_set_second_pending(moby)) enemy_reset_calm_pal((char *)moby);
        else if (moby->state_time>=5) moby_set_state(moby,3,0);
        break;
    case 2:
        moby->collision=0;
        if (flag_set_second_pending(moby)) {
            enemy_reset_calm_pal((char *)moby);
            moby_play_anim_and_link_pal((char *)moby,9,0,0,1,1.0f);
            moby_play_anim_and_link_pal((char *)moby,1,0,0,2,1.0f);
            enemy_snap_to_ground_pal((char *)moby,1);
            vars->unk_3BC=1; vars->unk_3B8=(float)g_beam_level_limit;
        }
        gfx_add_draw_callback_first(gfx_draw_pulsing_beam,moby);
        break;
    case 6:
        enemy_relocate_near_hero_pal((char *)moby); break;
    case 3:
        if (flag_set_second_pending(moby) && moby->next_seq!=1)
            moby_play_anim_and_link_pal((char *)moby,1,0,3,3,1.0f);
        moby_call_helper_with_blocks_pal((char *)moby);
        if (vars->unk_110) {
            moby_set_state(moby,5,0);
            moby_play_anim_and_link_pal((char *)moby,3,0,8,3,1.0f);
        } else {
            FastVecScale(point,moby->rot_rows[2],-3.0f);
            FastVecAdd(point,point,moby->position);
            FastVecScale(difference,moby->rot_rows[2],0.2f);
            FastVecAdd(difference,difference,moby->position);
            if (CollLine(difference,point,18,0,0) && fast_vec_dist(g_coll_line_hit_point_2,moby->position)<4.0f)
                moby_set_state(moby,4,0);
        }
        break;
    case 4:
        if (flag_set_second_pending(moby) && moby->next_seq!=2)
            moby_play_anim_and_link_pal((char *)moby,2,0,5,3,1.0f);
        else if ((moby->anim_flags&MOBY_ANIM_ENDED) || moby_get_anim_value((char *)moby)>12.0f) {
            moby_set_state(moby,5,0);
            moby_play_anim_and_link_pal((char *)moby,3,0,17,3,1.0f);
        }
        moby_call_helper_with_blocks_pal((char *)moby);
        break;
    case 7:
        if (flag_set_second_pending(moby)) {
            vars->unk_250=167;
            vars->unk_2A8=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
            vars->unk_320=(char *)(&g_hero.motion);
        }
        if (!moby->in_view) vars->unk_2A8=g_enemy_timer_float_idle;
        else if (vars->unk_2A8==g_enemy_timer_float_idle)
            vars->unk_2A8=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
        if (vars->unk_250==0) moby_set_state(moby,5,0);
        else if (vars->unk_324 && facing && vars->distance<g_enemy_facing_limit)
            moby_set_state(moby,8,2);
        else path_following_update_pal(moby);
        break;
    case 8:
        if (flag_set_first_pending(moby)) vars->unk_2A8=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
        if (((u8 *)((char *)vars->unk_2A0))[0x43]!=4) {
            moby_play_anim_and_link_pal((char *)moby,4,0,8,2,1.0f);
            *(float *)((u8 *)(vars->unk_2A0) + 0x48)=g_mothership_state_param_b;
        }
        if (!vars->unk_324 || vars->distance>g_enemy_attack_time_limit) {
            moby_set_state(moby,5,0); vars->unk_250=0;
        } else if (vars->distance>g_enemy_chase_time_limit ||
                   ((unsigned int)(moby->next_seq-5)<2 && vars->distance>g_enemy_chase_time_limit-2.0f)) {
            vars->unk_320=(char *)(&g_hero.motion); path_following_update_pal(moby);
        } else {
            moby_play_anim_and_link_pal((char *)moby,3,0,8,1,1.0f); moby_call_helper_with_blocks_pal((char *)moby);
        }
        if (math_is_value_within_step_pal(vars->unk_2A0,28.0f)) hero_launch_hit_effect_pal((char *)moby,g_mothership_effect_radius+g_mothership_effect_radius,(int)g_hero.motion.body_center,0);
        else if (math_is_value_within_step_pal(vars->unk_2A0,14.0f)) hero_launch_hit_effect_pal((char *)moby,g_mothership_effect_radius+g_mothership_effect_radius,(int)g_hero.motion.body_center,1);
        break;
    case 9:
        if (flag_set_first_pending(moby)) {
            moby_play_anim_and_link_pal((char *)moby,6,0,10,1,g_enemy_state_anim_blend);
            moby_play_anim_and_link_pal((char *)moby,8,0,10,2,4.0f);
            moby_stop_effects((char *)moby);
            vars->unk_328=ribbon_trail_create(vars->start_pos,moby,vars->target_pos,50,70,0.7f,0.85f,0.5f,1.2f,30,5,0x7F7F7F,0x7F7F7F,0,-1,0);
            vars->unk_32C=ribbon_trail_create(vars->start_pos,moby,vars->target_pos,50,70,1.9f,2.05f,0.5f,1.2f,10,2,0x3F00000,0x3F0000,0,-1,0);
            vars->unk_2A8=g_enemy_timer_float_alt;
            vars->sound=snd_play_from_class_bank(4,4,(char *)moby,0x7E5);
        }
        if (!vars->unk_324 || vars->distance>g_enemy_attack_time_limit) {
            moby_set_state(moby,5,0); vars->unk_250=0; break;
        }
        moby_transform_joint_to_world(vars->unk_2A0,1,vars->start_pos);
        moby_transform_joint_to_world(vars->unk_2A0,0,vars->target_pos);
        if ((int)moby->state_time>g_enemy_high_health_threshold) {
            vars->unk_320=(char *)(&g_hero.motion);
            if (vars->distance<g_enemy_min_state_time) moby_set_state(moby,10,2);
            path_following_update_pal(moby);
        }
        break;
    case 10:
        if (!vars->unk_324 || vars->distance>g_enemy_retreat_time_limit) { moby_set_state(moby,5,0); break; }
        moby_transform_joint_to_world(vars->unk_2A0,1,vars->start_pos);
        moby_transform_joint_to_world(vars->unk_2A0,0,vars->target_pos);
        if (flag_set_first_pending(moby)) {
            moby_stop_effects((char *)moby);
            vars->unk_328=ribbon_trail_create(vars->start_pos,moby,(u8 *)g_boss_hit_point,95,80,4.0f,4.25f,0.7f,1.3f,35,5,0x5F0000,0x5F2020,0,-1,0);
            vars->unk_32C=ribbon_trail_create(vars->target_pos,moby,(u8 *)g_boss_hit_point,95,80,4.0f,4.25f,0.7f,1.3f,35,5,0x5F0000,0x5F2020,0,-1,0);
            break;
        }
        if ((int)moby->state_time<=g_enemy_low_health_threshold) break;
        FastVecAdd(difference,vars->start_pos,vars->target_pos);
        FastVecScale(difference,difference,0.5f);
        if (fast_vec_dist(difference,g_boss_hit_point)<g_enemy_arrive_distance) {
            vec_scale_to_length(point,((char *)vars->unk_2A0)+0xE0,0.25f);
            FastVecAdd(point,point,((char *)vars->unk_2A0)+0xC0);
            FastVecScale(point,point,15.0f); point[3]=HIT_PUSH_MARK;
            moby_queue_hit((int)g_hero.moby,(int)moby,0x10007,(int)moby->position,(int)point,g_mothership_impact_param);
            actuator_play_pattern(43);
            SpawnExplosion_pal(g_boss_hit_point,1,10,10,10,10,45,0,1.2f,20.0f,0,1,0,0);
            vars->unk_3BE=1;
        }
        moby_set_state(moby,11,2);
        break;
    case 11:
        if (flag_set_first_pending(moby)) {
            if (vars->sound!=-1) { snd_stop_voice(vars->sound); vars->sound=-1; }
        } else if ((int)moby->state_time>(((int)(g_enemy_flee_health_threshold) * 5 + 2) / 6)) { moby_clear_selected((char *)moby); moby_set_state(moby,5,0); } else {
            if ((int)moby->state_time>=(((int)(g_enemy_flee_health_threshold-5) * 5 + 2) / 6) && vars->unk_3BE) {
                snd_start_in_slot(29,0,0); vars->unk_3BE=0; actuator_play_pattern(43);
            }
        }
        break;
    case 12:
    case 13:
        break;
    }
    moby_tick_timers((char *)moby);
    if (moby->state!=13) { child_update_orientation_pal((char *)moby); tether_update_glow_pal((char *)moby); }
}
