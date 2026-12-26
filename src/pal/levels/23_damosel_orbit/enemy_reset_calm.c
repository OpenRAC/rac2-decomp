#include "common.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"

extern int g_enemy_effect_param __attribute__((sda));
extern void moby_play_anim_and_link(char *arg0, int arg1, int arg2, int arg3, int arg4, float arg5);
extern void func_367150(int);

/* Calms the enemy down: clears its attack flags, resets the linked part and its animation and stops its looping sound. (PAL) */
void enemy_reset_calm_pal(Moby *moby) {
    DamoselEnemy2Vars *vars = moby->pvars;
    int none = -1;

    vars->reaction.flags = 0;
    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    moby->collision = moby->pclass->collision;
    *(unsigned short *)(((char *)vars->target_moby) + 0x34) &= 0xFFBE;
    *(unsigned short *)(((char *)vars->target_moby) + 0x34) |= 0x1000;
    *(int *)(((char *)vars->target_moby) + 0x98) = *(int *)(*(char **)(((char *)vars->target_moby) + 0x24) + 0x10);
    vars->allow_mode = 0;
    vars->unk_25C = 0;
    vars->info.hit_timer = 2;
    vars->info.health = (float)vars->info.max_health;
    moby_play_anim_and_link(moby, 1, 0, 0, 3, 1.0f);
    {
        unsigned short param_int = g_enemy_effect_param;
        float param_float = (float)g_enemy_effect_param;

        vars->info.max_health = param_int;
        vars->info.health = param_float;
        vars->was_hit = 0;
        vars->reaction.big_hit = 150.0f / param_float;
        vars->reaction.small_hit = 40.0f / param_float;
    }
    if (vars->sound != none) {
        func_367150(vars->sound);
        vars->sound = none;
    }
}
