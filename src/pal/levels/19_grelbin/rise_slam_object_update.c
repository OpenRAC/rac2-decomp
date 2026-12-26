#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RiseSlamVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 acceleration;
    /* 0x1C */ s32 timer;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u32 unk_34;
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u32 unk_4C;
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
} RiseSlamVars;

/* func_PAL_L19_00427570, the PAL copy of func_L19_00421E80: the same behaviour, where the first
   countdown becomes ((x + 60) * 5 + 2) / 6 and its 60 becomes 50. The division's trap check keeps
   stores from crossing it, so the setup here runs in field order. */
/* The resident position is copied as a complete 16-byte vector elsewhere. */
typedef struct { u8 prefix[0x160]; float strength; u8 unknown164[4]; int ticks,mode; } CameraShakeView;
extern CameraShakeView g_hero_l19_state_block;
extern void moby_set_state(u8 *,u8,int);
extern int IsPointInCuboid(void *,int);
extern int flag_set_first_pending(u8 *);
extern int PlayMobySound(int,int,char *);
extern int fast_dec_word_timer(int *);
extern float math_step_value_toward_target(float *,float *,float,float,float,float);
extern float math_fabs(float);
extern void part_spawn_dust_puffs(void *);

/* Trigger the rise, wait and fall cycle while maintaining the attached effects. */
void rise_slam_object_update_pal(Moby *moby)
{
    RiseSlamVars *vars=moby->pvars;
    switch(moby->state) {
    case 0:
        vars->unk_0C=0;
        vars->unk_10=0.55f;
        vars->unk_14=0.01f;
        vars->acceleration=0.05f;
        vars->timer=((vars->unk_5C+60)*5+2)/6;
        vars->unk_20=50;
        vars->unk_24=0;
        vars->unk_28=1.0f;
        vars->unk_2C=3;
        vars->unk_30=105000.0f;
        vars->unk_34=0x80803C14;
        vars->unk_38=0x60400000;
        vars->unk_3C=10;
        vars->unk_40=55;
        vars->unk_44=1;
        vars->unk_48=210000.0f;
        vars->unk_4C=0x80808080;
        vars->unk_50=0x40804040;
        vars->unk_54=0;
        vars->unk_58=40;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (IsPointInCuboid((&g_hero.motion),*(int *)vars)) moby_set_state(moby,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(moby)) PlayMobySound(0,0,(char *)moby);
        if (fast_dec_word_timer((int *)&vars->timer)) moby_set_state(moby,3,-1);
        vars->unk_24+=(float)(60-vars->timer)*0.25f;
        break;
    case 3:
        if (moby->position[2]<vars->unk_08) moby_set_state(moby,4,-1);
        vars->unk_24+=1.5f;
        math_step_value_toward_target(&moby->position[2],&vars->unk_0C,
            vars->unk_08-20.0f,vars->unk_14,99999.0f,vars->unk_10);
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            PlayMobySound(1,0,(char *)moby);
            g_hero_l19_state_block.strength=1.0f;
            g_hero_l19_state_block.ticks=20;
            g_hero_l19_state_block.mode=0;
        }
        if (math_fabs((moby->position[2]-vars->unk_08)+vars->unk_28)<0.03f)
            moby_set_state(moby,5,-1);
        math_step_value_toward_target(&moby->position[2],&vars->unk_0C,
            vars->unk_08-vars->unk_28,99999.0f,vars->acceleration,vars->unk_10);
        break;
    case 5:
        break;
    }
    part_spawn_dust_puffs(moby);
}
