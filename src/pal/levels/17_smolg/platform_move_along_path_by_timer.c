#include "names.h"
/* func_PAL_L17_003CB570, the PAL copy of func_L17_003C7498: the same C, where the 60 Hz duration becomes (d * 300 + 2) / 6. */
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
/* Places a platform along its path from its timer: the timer sets how far along the path it is,
   eased with a cosine, and while the player stands on a linked object it holds the timer back. */
void platform_move_along_path_by_timer_pal(Moby *self, int *path, float duration) {
    SmolgPlatformMoveVars *data = self->pvars;
    float weight, part, phase;
    int index;
    float delta[4];
    if (data->unk_CC != -1 && data->unk_AC == 1 &&
        func_003221C8(&g_hero.motion, data->unk_CC) &&
        g_hero.motion.pos[2] <= self->position[2] + 0.05f &&
        func_002EF0B0(self->position, g_linked_moby_base + data->unk_CC * 128 + 0x30) <= g_platform_path_reach_dist) {
        data->phase -= 1.0f;
        goto done;
    }
    phase = (data->phase * 3.141593f) / ((duration * 300.0f + 2.0f) * 0.16666667f);
    weight = (1.0f - func_002EF4C8(phase)) * 0.5f;
    index = func_002F00C0(func_002F00B0(path[0] - 1) * weight);
    part = func_002F00B0(path[0] - 1) * weight - func_002F00B0(index);
    if (index == path[0] - 1) {
        qcopy(self->position, (char *)path + index * 16 + 0x10);
    } else {
        func_002EEEE8(delta, (char *)path + (index * 16 + 0x20), (char *)path + (index * 16 + 0x10));
        func_002EEF40(delta, delta, part);
        func_002EEEB8(self->position, delta, (char *)path + (index * 16 + 0x10));
    }
done:;
}
