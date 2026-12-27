#include "common.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EnemyResetTimerByKindVars {
    /* 0x00 */ u8 pad_00[0x392];
    /* 0x392 */ u16 unk_392;
} EnemyResetTimerByKindVars;

/* enemy_reset_timer_by_kind_pal, the PAL copy of enemy_reset_timer_by_kind: the same C, with the halfword control
   scaled to 50 Hz. */
extern void STUB_printf(void *);

extern int g_enemy_timer_reset_value __attribute__((sda));

extern u8 g_str_debug_stub[];

/* Resets the enemy timer for its kind: the first kind gets the timer reset value, the others do nothing (PAL: 50 Hz scale). */
void enemy_reset_timer_by_kind_pal(Moby *moby) {
    EnemyResetTimerByKindVars *state = moby->pvars;
    switch (moby->oclass) {
        case MOBY_CLASS_RECEIVER_BOT_2: /* moby class 3776 */
            state->unk_392 = PAL_FRAMES(g_enemy_timer_reset_value);
            break;
        case 0xED4 /* moby class 3796 */:
            break;
        case MOBY_CLASS_RECEIVER_BOT:
            break;
        default:
            STUB_printf(g_str_debug_stub);
            break;
    }
}
