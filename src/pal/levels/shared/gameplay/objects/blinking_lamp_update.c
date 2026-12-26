#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BlinkingLampVars {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ u16 timer;
    /* 0x76 */ u8 pad_76[0x16];
    /* 0x8C */ u32 unk_8C;
} BlinkingLampVars;

extern int FastDecTimer(void *p);
extern int FastTweenColor(int a0, int a1, float f12);

/* Toggle the lamp and hand the new state to the colour routine. */
void blinking_lamp_update_pal(Moby *moby) {
    BlinkingLampVars *vars = moby->pvars;

    if (moby->oclass != 0x9B0)
        return;
    if (FastDecTimer((char *)vars + 0x74) != 0) {
        vars->timer = 0x2A;
        vars->unk_8C = (vars->unk_8C == 0);
    }
    moby->glow_color = FastTweenColor(moby->glow_color,
        vars->unk_8C != 0 ? 0x50787878 : 0x50141414, 0.18f);
}
