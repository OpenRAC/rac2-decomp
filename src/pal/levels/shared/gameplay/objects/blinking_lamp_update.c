#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"

#include "moby_classes.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BlinkingLampVars {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ u16 timer;
    /* 0x76 */ u8 pad_76[0x16];
    /* 0x8C */ u32 unk_8C;
} BlinkingLampVars;


/* Toggle the lamp and hand the new state to the colour routine. */
void blinking_lamp_update_pal(Moby *moby) {
    BlinkingLampVars *vars = moby->pvars;

    if (moby->oclass != MOBY_CLASS_LAMP_CONTROLLER)
        return;
    if (FastDecTimer(&vars->timer) != 0) {
        vars->timer = 0x2A;
        vars->unk_8C = (vars->unk_8C == 0);
    }
    moby->glow_color = FastTweenColor(moby->glow_color,
        vars->unk_8C != 0 ? 0x50787878 : 0x50141414, PAL_SPEED(0.15f));
}
