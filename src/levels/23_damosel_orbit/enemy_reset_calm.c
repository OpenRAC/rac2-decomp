#include "common.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"

extern int g_enemy_effect_param __attribute__((sda));
extern void moby_play_anim_and_link(char *arg0, int arg1, int arg2, int arg3, int arg4, float arg5);
extern void func_367150(int);

/* Puts the enemy and its helper object back to their calm starting state and resets its health timer. */
void enemy_reset_calm(Moby *moby) {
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
        unsigned short d = g_enemy_effect_param;
        float f = (float)g_enemy_effect_param;

        vars->info.max_health = d;
        vars->info.health = f;
        vars->was_hit = 0;
        vars->reaction.big_hit = 150.0f / f;
        vars->reaction.small_hit = 40.0f / f;
    }
    if (vars->sound != none) {
        func_367150(vars->sound);
        vars->sound = none;
    }
}
