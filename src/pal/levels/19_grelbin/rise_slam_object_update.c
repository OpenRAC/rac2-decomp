#include "common.h"
#include "pvars/rise_slam.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera_view.h"

/* func_PAL_L19_00427570, the PAL copy of func_L19_00421E80: the same behaviour, where the first
   countdown becomes ((x + 60) * 5 + 2) / 6 and its 60 becomes 50. The division's trap check keeps
   stores from crossing it, so the setup here runs in field order. */
/* The resident position is copied as a complete 16-byte vector elsewhere. */
extern CameraShake g_hero_l19_state_block;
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
        vars->velocity=0;
        vars->fall_acceleration=0.55f;
        vars->rise_speed=0.01f;
        vars->acceleration=0.05f;
        vars->timer=((vars->start_delay+60)*5+2)/6;
        vars->unk_20=50;
        vars->burst_amount=0;
        vars->rise_height=1.0f;
        vars->burst_kinds=3;
        vars->spread=105000.0f;
        vars->color_end=0x80803C14;
        vars->color_start=0x60400000;
        vars->last_kind=10;
        vars->burst_life=55;
        vars->unk_44=1;
        vars->unk_48=210000.0f;
        vars->unk_4C=0x80808080;
        vars->unk_50=0x40804040;
        vars->unk_54=0;
        vars->unk_58=40;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (IsPointInCuboid((&g_hero.motion),vars->cuboid_index)) moby_set_state(moby,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(moby)) PlayMobySound(0,0,(char *)moby);
        if (fast_dec_word_timer((int *)&vars->timer)) moby_set_state(moby,3,-1);
        vars->burst_amount+=(float)(60-vars->timer)*0.25f;
        break;
    case 3:
        if (moby->position[2]<vars->base_z) moby_set_state(moby,4,-1);
        vars->burst_amount+=1.5f;
        math_step_value_toward_target(&moby->position[2],&vars->velocity,
            vars->base_z-20.0f,vars->rise_speed,99999.0f,vars->fall_acceleration);
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            PlayMobySound(1,0,(char *)moby);
            g_hero_l19_state_block.shake=1.0f;
            g_hero_l19_state_block.shake_duration=20;
            g_hero_l19_state_block.shake_timer=0;
        }
        if (math_fabs((moby->position[2]-vars->base_z)+vars->rise_height)<0.03f)
            moby_set_state(moby,5,-1);
        math_step_value_toward_target(&moby->position[2],&vars->velocity,
            vars->base_z-vars->rise_height,99999.0f,vars->acceleration,vars->fall_acceleration);
        break;
    case 5:
        break;
    }
    part_spawn_dust_puffs(moby);
}
