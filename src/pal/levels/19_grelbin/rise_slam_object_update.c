#include "names.h"
/* func_PAL_L19_00427570, the PAL copy of func_L19_00421E80: the same behaviour, where the first
   countdown becomes ((x + 60) * 5 + 2) / 6 and its 60 becomes 50. The division's trap check keeps
   stores from crossing it, so the setup here runs in field order. */
typedef unsigned char u8;
/* The resident position is copied as a complete 16-byte vector elsewhere. */
extern float g_hero_position[4];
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
void rise_slam_object_update_pal(u8 *moby)
{
    char *vars=*(char **)(moby+0x68);
    switch(moby[0x20]) {
    case 0:
        *(int *)(vars+0x0C)=0;
        *(float *)(vars+0x10)=0.55f;
        *(float *)(vars+0x14)=0.01f;
        *(float *)(vars+0x18)=0.05f;
        *(int *)(vars+0x1C)=((*(int *)(vars+0x5C)+60)*5+2)/6;
        *(int *)(vars+0x20)=50;
        *(int *)(vars+0x24)=0;
        *(float *)(vars+0x28)=1.0f;
        *(int *)(vars+0x2C)=3;
        *(float *)(vars+0x30)=105000.0f;
        *(unsigned int *)(vars+0x34)=0x80803C14;
        *(unsigned int *)(vars+0x38)=0x60400000;
        *(int *)(vars+0x3C)=10;
        *(int *)(vars+0x40)=55;
        *(int *)(vars+0x44)=1;
        *(float *)(vars+0x48)=210000.0f;
        *(unsigned int *)(vars+0x4C)=0x80808080;
        *(unsigned int *)(vars+0x50)=0x40804040;
        *(int *)(vars+0x54)=0;
        *(int *)(vars+0x58)=40;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (IsPointInCuboid(g_hero_position,*(int *)vars)) moby_set_state(moby,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(moby)) PlayMobySound(0,0,(char *)moby);
        if (fast_dec_word_timer((int *)(vars+0x1C))) moby_set_state(moby,3,-1);
        *(float *)(vars+0x24)+=(float)(60-*(int *)(vars+0x1C))*0.25f;
        break;
    case 3:
        if (*(float *)(moby+0x18)<*(float *)(vars+8)) moby_set_state(moby,4,-1);
        *(float *)(vars+0x24)+=1.5f;
        math_step_value_toward_target((float *)(moby+0x18),(float *)(vars+0x0C),
            *(float *)(vars+8)-20.0f,*(float *)(vars+0x14),99999.0f,*(float *)(vars+0x10));
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            PlayMobySound(1,0,(char *)moby);
            g_hero_l19_state_block.strength=1.0f;
            g_hero_l19_state_block.ticks=20;
            g_hero_l19_state_block.mode=0;
        }
        if (math_fabs((*(float *)(moby+0x18)-*(float *)(vars+8))+*(float *)(vars+0x28))<0.03f)
            moby_set_state(moby,5,-1);
        math_step_value_toward_target((float *)(moby+0x18),(float *)(vars+0x0C),
            *(float *)(vars+8)-*(float *)(vars+0x28),99999.0f,*(float *)(vars+0x18),*(float *)(vars+0x10));
        break;
    case 5:
        break;
    }
    part_spawn_dust_puffs(moby);
}
