#include "common.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/particles.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WupashMobyTickVars {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ void *effect_link;
} WupashMobyTickVars;


/* The moby's death timer: it ticks the stored time down and, once it reaches zero,
   fires the object's effect and takes the moby down, which it reports. */
int moby_tick_death_timer(Moby *objectMoby, int flag)
{
    ColorFade *effectLink;
    float *timerPtr;
    Impact *frameInfo;
    WupashMobyTickVars *vars;
    int ret = 0;

    frameInfo = moby_get_hit(objectMoby, 0x230000, 0);
    objectMoby->hit_slot = MOBY_NO_HIT;
    vars = objectMoby->pvars;
    effectLink = vars->effect_link;
    timerPtr = vars->unk_00;
    if (effectLink != 0) {
        gfx_update_color_fade(objectMoby, effectLink);
    }
    if (frameInfo != 0) {
        if (effectLink != 0) {
            effectLink->color[0] = 0xFF;
            gfx_start_color_fade(objectMoby, effectLink);
        }
        *timerPtr = *timerPtr - frameInfo->damage;
        if (objectMoby->oclass != MOBY_CLASS_JOBA_SLIDING_DOOR_2) {
            snd_play_from_class_bank(2, 0, objectMoby, 0x957);
        }
        if (*timerPtr <= 0.0f) {
            *timerPtr = 0.0f;
            part_spawn_shockwave_burst(objectMoby->position, 0, 0x32, 0x1E, 0x1E, 0x1E, 0x28, 1, 1, 0, 0, 0.5f);
            space_drop_random_bonus(objectMoby, 1, 0x19);
            if (moby_is_in_use(objectMoby)) {
                moby_release_from_group(objectMoby);
            }
            if (flag == 0) {
                moby_reset_action_state(objectMoby);
            }
            ret = 1;
        }
    }
    return ret;
}
