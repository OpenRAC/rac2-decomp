#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct NotakActorChoose2Vars {
    /* 0x00 */ u8 pad_00[0x200];
    /* 0x200 */ void *unk_200;
    /* 0x204 */ u8 pad_204[0x54];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0x4];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 pad_268[0x28];
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ u8 pad_294[0xA4];
    /* 0x338 */ f32 unk_338;
} NotakActorChoose2Vars;

typedef int TI128 __attribute__((mode(TI)));

extern int *g_path_list[];


extern int func_35A620(int);
extern int func_361930(char *, void *, int, int, void *, int, float);
extern int func_361728(char *, void *, float);
extern float func_32D7C0(void *, void *);
extern void func_36A798(char *, int, int, int, float, float);

/* Chooses where the actor should walk next and returns 0 if it has arrived, 1 if it must walk, or 2 if it is close. */
int actor_choose_path_goal(Moby *moby)
{
    NotakActorChoose2Vars *vars = moby->pvars;
    int *pathData;

    if (moby->state == 0 || func_35A620(7) == 0) {
        if (vars->unk_260 != -1) {
            char *goalPoint;

            if (moby->state < 3)
                pathData = g_path_list[vars->unk_260];
            else
                pathData = g_path_list[vars->unk_264];
            goalPoint = (char *)vars + 0x1C0;
            if (func_361930(moby, goalPoint, 0, 0, (char *)pathData + 0x10, *pathData, vars->unk_290) != 2) {
                if (func_32D7C0(moby->position, goalPoint) < 8.0f)
                    vars->unk_258 = 2;
                else
                    vars->unk_258 = 1;
            } else {
                *(TI128 *)goalPoint = *(TI128 *)&g_hero.motion;
                vars->unk_258 = 0;
            }
        } else {
            char *goalPoint = (char *)vars + 0x1C0;

            if (func_361728(moby, goalPoint, vars->unk_290) == 2) {
                *(TI128 *)goalPoint = *(TI128 *)&g_hero.motion;
                vars->unk_258 = 0;
            } else if (func_32D7C0(moby->position, goalPoint) < 8.0f) {
                vars->unk_258 = 2;
            } else {
                vars->unk_258 = 1;
            }
        }
    } else if (vars->unk_200 == g_hero.moby) {
        *(TI128 *)((char *)vars + 0x1C0) = *(TI128 *)&g_hero.motion;
    }
    func_36A798(moby, -1, 0, 0, vars->unk_338 * 20.0f, 10.0f);
    return vars->unk_258;
}
