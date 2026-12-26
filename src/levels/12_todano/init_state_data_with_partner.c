#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct InitStateDataWithPartnerVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0xA];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x38];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ s32 animation;
    /* 0x9C */ u8 pad_9C[0x5C];
    /* 0xF8 */ f32 unk_F8;
    /* 0xFC */ u8 pad_FC[0x4];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x18];
    /* 0x12C */ f32 acceleration;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0x4];
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ u8 pad_13C[0x94];
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ f32 unk_1D4;
    /* 0x1D8 */ u8 pad_1D8[0x4];
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 pad_1E0[0x2];
    /* 0x1E2 */ u16 unk_1E2;
    /* 0x1E4 */ u16 unk_1E4;
    /* 0x1E6 */ u8 pad_1E6[0xCA];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 path_index;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ u8 pad_2C0[0x10];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 pad_2D4[0x4];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ u8 pad_2E0[0x10];
    /* 0x2F0 */ void *unk_2F0;
    /* 0x2F4 */ void *unk_2F4;
    /* 0x2F8 */ void *spawned;
    /* 0x2FC */ u8 pad_2FC[0x8];
    /* 0x304 */ s32 *unk_304;
    /* 0x308 */ u8 pad_308[0x8];
    /* 0x310 */ f32 unk_310;
} InitStateDataWithPartnerVars;

typedef struct { u8 bytes[16]; } InitBytes;
typedef struct { float data[12]; } InitBlock;
extern InitBytes g_guard_init_bytes;
extern u8 g_zero_l12_vec[] MACRO_ADDR;
extern void *g_path_zone_table[];
extern float g_guard_child_scale __attribute__((sda));
extern float g_guard_anim_rate_a __attribute__((sda)),g_guard_anim_rate_b __attribute__((sda)),g_guard_anim_rate_c __attribute__((sda)),g_guard_anim_rate_d __attribute__((sda)),g_guard_acceleration __attribute__((sda));
extern int FloatToInt(float),func_001163B0(void),math_random_int_range(int,int);
extern u8 *part_spawn_flying_fragment(void *,int,void *,void *,int,int,void *,void *,void *,float);
extern void moby_set_controller_speed_limits(u8 *,float,float,float,float);
extern float path_l01_compute_segment_lengths(u8 *);
extern int part_spawn_damage_debris(void *,void *,void *),enemy_select_path(void *,int,int);
extern void FastVecSub(void *,void *,void *), shared_counter_release(void *), moby_set_state(void *,int,int), guard_switch_animation(void *,int,int,int);
/* Sets up a creature moby on creation: its stats and animations, then it spawns a helper moby
   (moby class 4427) with two small child mobies attached to it. */
void InitStateDataWithPartner(Moby *creature) {
    InitStateDataWithPartnerVars *vars=creature->pvars;
    Moby *spawned;
    u8 *spawned_vars; InitBytes init_bytes=g_guard_init_bytes; float attach_pos[4]; int child_index,byte_index; u8 *parameters; float acceleration; int animation=9; float slow=0.004166666883975267f;
    creature->scale*=g_guard_child_scale;
    ((u8 *)vars)[0x60]=14;
    vars->animation=animation;
    ((u8 *)vars)[0x61]=18;
    ((u8 *)vars)[0x62]=17;
    ((u8 *)vars)[0x66]=20;
    ((u8 *)vars)[0x67]=255;
    vars->unk_6C=0.36666667461395264f;
    vars->unk_70=0.11666667461395264f;
    vars->unk_74=slow;
    vars->unk_78=0.008333333767950535f;
    vars->unk_7C=slow;
    vars->unk_8C=0.4f;
    ((u8 *)vars)[0xBC]=5;
    ((u8 *)vars)[0xBD]=animation;
    ((u8 *)vars)[0xBE]=4;
    ((u8 *)vars)[0xBF]=7;
    ((u8 *)vars)[0xC2]=10;
    ((u8 *)vars)[0xC3]=17;
    vars->unk_90=vars->unk_310;
    vars->unk_F8=0.45f;
    ((u8 *)vars)[0x28]=3;
    vars->spawned=0;
    vars->unk_2F0=0;
    vars->unk_2F4=0;
    vars->unk_80=0.7f;
    vars->unk_84=0.7f;
    vars->unk_30=1.7f;
    ((u8 *)vars)[0x2A]=2;
    ((u8 *)vars)[0x2E]=1;
    ((u8 *)vars)[0x4D]=0;
    ((u8 *)vars)[0x2F]=8;
    ((u8 *)vars)[0x48]=FloatToInt(25.0f);((u8 *)vars)[0x4A]=FloatToInt(16.0f);
    { float value_a,value_b,value_c,value_d;
    acceleration=g_guard_acceleration*0.00027777778450399637f;
    ((u8 *)vars)[0x1E8]=12;((u8 *)vars)[0x1E9]=11;
    value_b=g_guard_anim_rate_b*0.01666666753590107f;value_c=g_guard_anim_rate_c*0.000004848137454391923f;
    value_d=g_guard_anim_rate_d*0.0002908882452175021f;value_a=g_guard_anim_rate_a*0.00027777778450399637f;
    vars->unk_100=0.7f;vars->unk_104=0.5f;vars->unk_108=0.5f;vars->unk_10C=0.5f;
    vars->unk_110=0.7853982448577881f;vars->unk_130=0.349065899848938f;
    vars->acceleration=acceleration;
    moby_set_controller_speed_limits(creature,value_a,value_b,value_c,value_d); }
    vars->unk_138|=0x80;vars->unk_1DC=0;vars->unk_1D4=3.0f;
    vars->unk_1E4=0;vars->unk_1E2=0;vars->unk_1D0=0;
    if(vars->unk_2BC!=-1)path_l01_compute_segment_lengths(g_path_zone_table[vars->unk_2BC]);
    if(vars->path_index!=-1)path_l01_compute_segment_lengths(g_path_zone_table[vars->path_index]);
    if(vars->unk_2B8!=-1)path_l01_compute_segment_lengths(g_path_zone_table[vars->unk_2B8]);
    spawned=CreateMoby(0x114B /* moby class 4427 */);
    if(spawned) {
        vars->spawned=spawned;spawned->draw_dist=(u16)creature->draw_dist;spawned->update_dist=creature->update_dist;
        spawned->light=creature->light;spawned->glow_color=creature->glow_color;spawned->in_view=1;
        spawned->scale*=g_guard_child_scale;
        moby_transform_joint_to_world(creature,0,spawned->position);qcopy(spawned->rot,creature->rot);
        spawned_vars=spawned->pvars;*(InitBlock *)(spawned_vars+0x20)=*(InitBlock *)&vars->unk_20;
        *(float *)(spawned_vars+0x20)=vars->unk_20;*(u16 *)(spawned_vars+0x24)=(u16)vars->unk_24;spawned_vars[0x28]=((u8 *)vars)[0x28];
        *(float *)(spawned_vars+0x30)=0.7f;spawned_vars[0x2F]=4;spawned_vars[0x2A]=2;spawned_vars[0x4A]=3;spawned_vars[0x4D]=1;*(u8 **)(spawned_vars+0x70)=creature;
        for(child_index=0;child_index<2;child_index++) {
            Moby *child;
            moby_transform_joint_to_world(vars->spawned,child_index,attach_pos);FastVecSub(attach_pos,attach_pos,((u8 *)vars->spawned)+0x10);
            child=part_spawn_flying_fragment(vars->spawned,0xD66,attach_pos,g_zero_l12_vec,0,0,g_zero_l12_vec,g_zero_l12_vec,g_zero_l12_vec,0);
            if(child && child->oclass==0xD66 && child->state!=MOBY_FREE && child->state!=MOBY_DELETED) {
                child->draw_dist=(u16)creature->draw_dist;*(u8 **)((u8 *)vars+0x2F0+child_index*4)=child;child->flags|=MOBY_NO_UPDATE;
            }
        }
        parameters=spawned_vars+0x50;
        for(byte_index=0;byte_index<10;byte_index++)parameters[byte_index]=init_bytes.bytes[byte_index];
        switch(func_001163B0()%3) {
        case 0:parameters[4]=FloatToInt((2.0f/ vars->unk_24)*255.0f);parameters[8]=FloatToInt((1.0f/ vars->unk_24)*255.0f);break;
        case 1:parameters[5]=FloatToInt((2.0f/ vars->unk_24)*255.0f);parameters[9]=FloatToInt((1.0f/ vars->unk_24)*255.0f);break;
        case 2:parameters[7]=FloatToInt((2.0f/ vars->unk_24)*255.0f);break;
        }
        part_spawn_damage_debris(vars->spawned,spawned_vars+0x50,spawned_vars+0x20);{ u8 *partner=vars->spawned;*(u16 *)(partner+0x7C)&=0xFCFF; }
    }
    if(((u8 *)vars)[0x302] && !(((u8 *)vars)[0x302]&2))((u8 *)vars)[0x302]=1;
    enemy_select_path(creature,vars->path_index,-1);shared_counter_release(creature);*vars->unk_304=0;
    if(vars->unk_2B0!=-1) {
        vars->unk_2DC=vars->unk_2B0;vars->unk_138|=4;moby_set_state(creature,1,1);
        guard_switch_animation(creature,13,0,math_random_int_range(10,20));
        vars->unk_2D8=vars->unk_2D0;
    } else {
        int state;moby_set_state(creature,5,1);state=func_001163B0()&1;
        guard_switch_animation(creature,state,0,math_random_int_range(10,20));
        vars->unk_2D8=vars->unk_2D0;
    }
}
