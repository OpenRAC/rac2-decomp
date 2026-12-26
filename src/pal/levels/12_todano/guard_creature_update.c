#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TodanoGuardCreatureVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x58];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x74];
    /* 0x120 */ void *unk_120;
    /* 0x124 */ u8 pad_124[0xC];
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ u8 pad_134[0x8];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 pad_144[0xC];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 pad_164[0x18];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ u8 pad_188[0x10];
    /* 0x198 */ void *unk_198;
    /* 0x19C */ void *unk_19C;
    /* 0x1A0 */ u8 pad_1A0[0x1A0];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ u8 pad_350[0x14];
    /* 0x364 */ s16 unk_364;
    /* 0x366 */ u8 pad_366[0x2];
    /* 0x368 */ void *unk_368;
    /* 0x36C */ f32 range;
    /* 0x370 */ f32 unk_370;
    /* 0x374 */ u8 pad_374[0x4];
    /* 0x378 */ s32 unk_378;
} TodanoGuardCreatureVars;

extern u8 *g_moby_list_start __attribute__((sda));
extern u16 *g_moby_l12_group_lists[];
extern u16 g_slot_timer_reset_value __attribute__((sda));
extern u8 *g_tracked_object_ptr __attribute__((sda));
extern u8 *g_second_tracked_object __attribute__((sda));
extern int FloatToInt(float);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void squirrel_alert_group(void *);
extern int weapon_select_aim_target(void *,int,int,int,float,float);
extern int point_in_path_xy(void *,void *,int,float);
extern void value_set_and_smooth_pal(void *,void *,int,int,float);
extern u8 g_hero_prev_position[];
extern u8 *g_path_zone_table[];
extern float g_guard_zone_range __attribute__((sda));
extern u8 g_item_owned_flags[] __attribute__((sda));

/* Sets up the object's AI parameters on its first update, then refreshes its target state and
   clears it when the target leaves the object's zone. */
void guard_creature_update_pal(Moby *moby) {
    TodanoGuardCreatureVars *vars=moby->pvars;
    if(!moby->state) {
        moby->pclass->type=5;
        moby->flags|=MOBY_IS_TARGET;
        ((u8 *)vars)[0x48]=FloatToInt(15.0f);((u8 *)vars)[0x4A]=FloatToInt(6.0f);
        ((u8 *)vars)[0x29]=1;
        ((u8 *)vars)[0x70]=8; vars->unk_A8=3; ((u8 *)vars)[0x71]=11; ((u8 *)vars)[0x72]=11;
        ((u8 *)vars)[0x76]=13; ((u8 *)vars)[0x77]=14;
        vars->unk_7C=0.20000002f; vars->unk_80=0.10000001f;
        vars->unk_84=0.008f;
        vars->unk_88=0.012f; vars->unk_8C=0.006f;
        vars->unk_90=0.5f; vars->unk_94=0.5f; vars->unk_9C=0.4f;
        ((u8 *)vars)[0xCC]=7; ((u8 *)vars)[0xCD]=10; ((u8 *)vars)[0xCE]=7; ((u8 *)vars)[0xCF]=10; ((u8 *)vars)[0xD2]=8; ((u8 *)vars)[0xD3]=12;
        if(vars->range==0) vars->range=16;
        if(vars->unk_370==0) vars->unk_370=24;
        if(vars->unk_140) vars->unk_20=1;
        ((u8 *)vars)[0x28]=3;
        qcopy_nc(vars->unk_340,moby->position);
        vars->unk_198=(u8 *)vars+0x240;vars->unk_19C=(u8 *)vars+0x2C0;
        vars->unk_184=1;vars->unk_154=0.25f;vars->unk_150=0.5f;
        vars->unk_158=0.4f;vars->unk_15C=0.4f;
        vars->unk_160=0.78539824f;vars->unk_180=0.52359885f;
        vars->unk_17C=0.008f;
        if(vars->unk_378!=-1) moby_set_state(moby,14,5);
        else if(vars->unk_13C==-1) {
            moby_set_state(moby,1,0);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,0);
        } else {
            moby_set_state(moby,9,4);
            if(moby->next_seq!=14) anim_start_blended_pal(moby,14,0,0);
            moby->position[2]+=4;moby->collision=0;
            moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
        }
    }
    if(moby->in_view && fast_vec_dist(moby->position,g_hero_prev_position)<24) {moby_update_ground_check(moby);moby->shadow_range=22;}
    if(moby_apply_damage_to_object_pal(moby,(u8 *)vars+0x60,0)) squirrel_alert_group(moby);
    vars->unk_364=weapon_select_aim_target(moby,-1,0,0,vars->range,3);
    if(vars->unk_120) vars->unk_368=vars->unk_120; else vars->unk_368=g_hero.moby;
    if(vars->unk_364==1) {
        float range=g_guard_zone_range;
        if(vars->unk_130!=-1) {
            u8 *zone=g_path_zone_table[vars->unk_130];
            if(!point_in_path_xy(((u8 *)vars->unk_120)+0x10,zone+0x10,*(int *)zone,range)) vars->unk_364=0;
        }
    }
    value_set_and_smooth_pal(moby,(u8 *)vars+0x3C0,1,1,g_guard_zone_range);
}
