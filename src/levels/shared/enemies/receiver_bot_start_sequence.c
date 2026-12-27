#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "pvars/banner.h"
#include "structs/vector.h"
#include "vector_math.h"

/* Reports zero after handing the level's measured list to the shared test. */

extern void target_lock_on_update(void *, void *);
extern char g_receiver_flag_buffer[];

/* Only the tagged object starts the sequence; the answer is always false. */
s32 receiver_bot_start_sequence(Moby *moby) {
    if (moby->oclass == MOBY_CLASS_RECEIVER_BOT)
        target_lock_on_update(moby, g_receiver_flag_buffer);
    return 0;
}

/* Maps the class identifier this level tags an object with to its small integer. The unit is
   built with -frac2-keep-block-order (config/cflags.txt): the switch keeps its default last,
   behind the dispatch's `b`, as in retail. */
/* Gives each enemy kind a small number, or -1 for an unknown kind. */
s32 enemy_get_kind_index(Moby *moby) {
    s32 result;

    switch (moby->oclass) {
    case MOBY_CLASS_RECEIVER_BOT_2: result = 3; break;
    case MOBY_CLASS_RECEIVER_BOT: result = 10; break;
    default: result = -1; break;
    }
    return result;
}

/* Stores the measured halfword control for the one class that carries it, leaving
   the two silent classes alone and renewing the shared slot for anything else. */
extern void STUB_printf(void *);

extern u16 g_enemy_timer_reset_value __attribute__((sda));

extern u8 g_str_debug_stub[];

/* Resets the enemy's timer from a shared value for the first kind, and does nothing for two other kinds. */
void enemy_reset_timer_by_kind(Moby *moby) {
    ReceiverBotVars *state = moby->pvars;
    switch (moby->oclass) {
        case MOBY_CLASS_RECEIVER_BOT_2:
            state->state_timer = g_enemy_timer_reset_value;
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

/* part_emit_fade_burst lives in the sibling small-data unit (probe_place_at_height.c): its
   controls are read through $gp in ordinary flow. */

/* Updates the spinning angles of two groups of parts and works out the rotation values for each. */
void banner_swing_ribbons(Moby *moby) {
    BannerVars *vars = moby->pvars;
    s32 i, k;

    for (i = 0; i < 2; i++) {
        WobbleCurve *row = &vars->ribbons[i];

        for (k = 1; k >= 0; k--) {
            row->bend_angle[0][0] = FastAddRotations(row->bend_angle[0][0], row->bend_turn[0][0]);
            row->bend_angle[0][1] = FastAddRotations(row->bend_angle[0][1], row->bend_turn[0][1]);
            row->bend_angle[0][2] = FastAddRotations(row->bend_angle[0][2], row->bend_turn[0][2]);
            row->bend[0][0] = FastCos(row->bend_angle[0][0]) * row->bend_size[0][0];
            row->bend[0][1] = FastSin(row->bend_angle[0][1]) * row->bend_size[0][1];
            row->bend[0][2] = -FastSin(row->bend_angle[0][2]) * row->bend_size[0][2];
            row = (WobbleCurve *)row->end; /* the same fields for the other end */
        }
    }
}

/* Store the supplied unsigned 32-bit word at owner byte offset 0xB 8. */
void object_store_word(int owner, unsigned int value)
{
  *(unsigned int *)(owner + 0xb8) = value;
  return;
}
