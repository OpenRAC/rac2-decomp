#include "include_asm.h"

#include "common.h"
#include "pvars/triggered_push.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern s32 ref_L00_003CF438_00(s32, s32);
extern void ref_L00_003CF438_01(s32, s32, void *);
extern f32 ref_L00_003CF438_02(f32);
extern f32 ref_L00_003CF438_03(f32);
extern void ref_L00_003CF438_04(void *, void *, void *);
extern void ref_L00_003CF438_05(void *);
typedef struct { f32 first; f32 second; s32 flag; s32 pad; } StackArgs;

/* Waits for a trigger, then pushes the object along its heading for about 100 frames and removes it (PAL: 50 Hz speed). */
void triggered_push_update_pal(Moby *object) {
    TriggeredPushVars *state  = object->pvars;
    f32 angle ;
    f32 pi ;
    f32 ratio ;
    StackArgs args;
    s32 count;
    if (*(volatile u8 *)&object->state == 0 && ref_L00_003CF438_00((s32)&g_hero.motion, state->cuboid) != 0) {
        *(volatile u8 *)&object->state = 1;
        state->push_count = 0;
        ref_L00_003CF438_01(0, 0, object);
    }
    if (*(volatile u8 *)&object->state == 1) {
        angle = *(volatile f32 *)&object->rot[2];
        pi = 3.141593f;
        ratio = 0.50000006f;
        args.first = ref_L00_003CF438_02(angle + pi) * ratio;
        args.second = ref_L00_003CF438_03(*(volatile f32 *)&object->rot[2] + pi) * ratio;
        args.flag = 0;
        ref_L00_003CF438_04(object->position, object->position, &args);
        count = state->push_count + 1;
        state->push_count = count;
        if (count >= 0x65) {
            ref_L00_003CF438_05(object);
        }
    }
}
