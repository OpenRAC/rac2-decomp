#include "names.h"
/* func_PAL_L07_003EAC48, the PAL copy of func_L07_003E69B8: the same C, where the two values
   stored at +0x132 and +0x134 are read as ints and take the 50 Hz scale. */
#include "common.h"
#include "pvars/siberius_entity_actions.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern float coll_get_ground_distance_below(void *,void *,void *);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *);
extern char *moby_get_hit(void *,int,int);
extern int CollLine(void *,void *,int,void *,void *);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern int weapon_select_aim_target(void *,int,float,float,int,int);
extern void FastVecAdd(void *,void *,void *);
extern void func_L07_003EA2D8(void *,void *,int,int);
extern void func_L07_003EA498(void *,void *);
extern void entity_set_group_alert_b(void *);
extern void entity_spawn_death_effects_pal(void *);
extern float g_shooter_turn_rate __attribute__((sda));
extern int g_shooter_timer_init __attribute__((sda));
extern int g_shooter_timer_table[] __attribute__((sda));
extern int g_cutscene_l07_active_flag NOT_SDA;
extern char *g_shooter_path_table[] __attribute__((sda));
extern char g_hero_position_block[];

/* Initialize the entity, handle nearby collision targets, and update its animation. */
int shooter_entity_base_update_pal(Moby *moby)
{
    float from[4] __attribute__((aligned(16)));
    float to[4] __attribute__((aligned(16)));
    SiberiusEntityActionsVars *vars=moby->pvars;
    char *effect_slot;
    float turn;
    if (!moby->state) {
        vars->info.look_range=FloatToInt(15.0f);
        vars->info.look_height=FloatToInt(9.6f);
        qcopy(vars->target_offset,moby->position);
        if (math_random_int_below(2)) moby->flags|=0x8000;
        else moby->flags&=0x7FFF;
        vars->reaction.state=8;
        vars->reaction.behavior=3;
        vars->reaction.bounce=0.15f;
        vars->reaction.radius=1.0f;
        vars->reaction.height=1.0f;
        turn=g_shooter_turn_rate;
        turn*=0.017453294f;
        vars->reaction.min_height=moby->position[2]-3.0f;
        vars->move.clearance=0.3f;
        vars->move.radius=1.0f;
        vars->move.max_slope=3.1415927f;
        if (math_random_int_below(2)) turn=-turn;
        *(float *)((unsigned char *)vars + 0x12C)=turn;
        vars->move.weave_min_frames=((s32)(g_shooter_timer_init) * 5 + 2) / 6;
        vars->move.weave_max_frames=((s32)(g_shooter_timer_table[0]) * 5 + 2) / 6;
        vars->info.morph=1;
        func_L07_003EA2D8(moby,&vars->first_blade,0,2);
        if (moby->position[2]>*(float *)(((char *)&g_cutscene_l07_active_flag) + 0x28)) {
            vars->needed_cutscene=1;
            moby->update_dist=255;
        }
        moby->position[2]+=0.5f;
        coll_get_ground_distance_below(moby->position,moby,moby->position);
        if (vars->unk_2B0!=-1) {
            char *entry=g_shooter_path_table[0]+vars->unk_2B0*0x30;
            if (*(short *)(entry+0x30)) vars->move.area_path=**(int **)(entry+0x3C);
            else vars->move.area_path=-1;
        }
        if (!vars->unk_2BC) {
            moby->collision=0;
            moby->flags=(moby->flags|0x41)&0xEFFF;
            moby_set_state(moby,11,4);
            if (moby->next_seq) anim_start_blended_pal(moby,0,0,0);
        } else if (vars->watched_group==-1) {
            moby_set_state(moby,1,0);
            if (moby->next_seq!=2) anim_start_blended_pal(moby,2,0,0);
        } else {
            moby_set_state(moby,9,4);
            if (moby->next_seq) anim_start_blended_pal(moby,0,0,0);
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position,g_hero_position_block)<24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range=22;
    }
    effect_slot=moby_get_hit(moby,0x10000,0);
    if (effect_slot && *(char **)(effect_slot+0x20) && fast_vec_dist(*(char **)(effect_slot+0x20)+0x10,moby->position)<32.0f) {
        qcopy(from,*(char **)(effect_slot+0x20)+0x10);
        from[2]+=0.5f;
        qcopy(to,moby->position);
        to[2]+=0.5f;
        if (CollLine(from,to,2,moby,0)) moby->hit_slot=255;
    }
    if (moby_apply_damage_to_object_pal(moby,&vars->reaction.fade.timer,0)) {
        entity_set_group_alert_b(moby);
        if (vars->info.health<=0) {
            entity_spawn_death_effects_pal(moby);
            return 1;
        }
        if (g_cutscene_l07_active_flag) vars->reaction.min_height=0;
    }
    if (vars->info.morph==2) {
        if ((unsigned char *)&vars->first_blade)
            func_L07_003EA498(moby,&vars->first_blade);
        return 1;
    }
    *(int *)((unsigned char *)vars + 0x2D4)=weapon_select_aim_target(moby,vars->unk_2B0,vars->unk_2B4,0,0,0);
    if (g_cutscene_l07_active_flag) FastVecAdd(vars->aim.position,vars->aim.position,g_hero.motion.platform_carry);
    return 0;
}
