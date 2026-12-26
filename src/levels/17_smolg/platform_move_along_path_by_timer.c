#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SmolgPlatformMoveVars {
    /* 0x00 */ u8 pad_00[0x9C];
    /* 0x9C */ f32 phase;
    /* 0xA0 */ u8 pad_A0[0xC];
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ u8 pad_B0[0x1C];
    /* 0xCC */ s32 unk_CC;
} SmolgPlatformMoveVars;

extern char *g_linked_moby_base;
extern float g_platform_path_reach_dist __attribute__((sda));
extern int func_003221C8(void *, int);
extern float func_002EF0B0(void *, void *);
extern float func_002EF4C8(float);
extern float func_002F00B0(int);
extern int func_002F00C0(float);
extern void func_002EEEE8(void *, void *, void *);
extern void func_002EEF40(void *, void *, float);
extern void func_002EEEB8(void *, void *, void *);
/* Puts a platform on its path at the spot that matches its travel timer, easing in and out. If
   the player is blocking it, the timer winds back by one frame instead. */
void platform_move_along_path_by_timer(Moby *moby, int *path, float duration) {
    SmolgPlatformMoveVars *vars = moby->pvars;
    float eased, fraction, phase;
    int index;
    float delta[4];
    if (vars->unk_CC != -1 && vars->unk_AC == 1 &&
        func_003221C8(&g_hero.motion, vars->unk_CC) &&
        g_hero.motion.pos[2] <= moby->position[2] + 0.05f &&
        func_002EF0B0(moby->position, g_linked_moby_base + vars->unk_CC * 128 + 0x30) <= g_platform_path_reach_dist) {
        vars->phase -= 1.0f;
        goto done;
    }
    phase = (vars->phase * 3.141593f) / (duration * 60.0f);
    eased = (1.0f - func_002EF4C8(phase)) * 0.5f;
    index = func_002F00C0(func_002F00B0(path[0] - 1) * eased);
    fraction = func_002F00B0(path[0] - 1) * eased - func_002F00B0(index);
    if (index == path[0] - 1) {
        qcopy(moby->position, (char *)path + index * 16 + 0x10);
    } else {
        func_002EEEE8(delta, (char *)path + (index * 16 + 0x20), (char *)path + (index * 16 + 0x10));
        func_002EEF40(delta, delta, fraction);
        func_002EEEB8(moby->position, delta, (char *)path + (index * 16 + 0x10));
    }
done:;
}
