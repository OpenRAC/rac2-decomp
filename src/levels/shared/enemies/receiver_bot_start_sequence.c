#include "common.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/vector.h"
#include "vector_math.h"


/* Reports zero after handing the level's measured list to the shared test. */

extern u8 g_receiver_flag_buffer[];
extern void target_lock_on_update(void *, void *);
extern char ref_L18_002571A0_00[];

/* Only the tagged object starts the sequence; the answer is always false. */
s32 receiver_bot_start_sequence(Moby *moby) {
    if (moby->oclass == MOBY_CLASS_RECEIVER_BOT)
        target_lock_on_update(moby, ref_L18_002571A0_00);
    return 0;
}

/* Maps the class identifier this level tags an object with to its small integer. The unit is
   built with -frac2-keep-block-order (config/cflags.txt): the switch keeps its default last,
   behind the dispatch's `b`, as in retail. */
/* Gives each enemy kind a small number, or -1 for an unknown kind. */
s32 enemy_get_kind_index(Moby *moby) {
    s32 result;

    switch (moby->oclass) {
    case 0xEC0 /* moby class 3776 */: result = 3; break;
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
        case 0xEC0 /* moby class 3776 */:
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


/* rotates the two 0xA0 blocks of the state's local frame into the shared matrices */


extern s32 g_frame_l18_counter;

extern u8 g_emitter_offset_vectors[];


/* Updates the spinning angles of two groups of parts and works out the rotation values for each. */
void spinning_part_update_angles(Moby *moby) {
    u8 *state = moby->pvars;
    s32 i;
    for (i = 0; i < 2; i++) {
        u8 *partBlock = state + i * 0xA0;
        s32 j;
        for (j = 1; j >= 0; j--) {
            *(f32 *)(partBlock + 0x40) = FastAddRotations(*(f32 *)(partBlock + 0x40), *(f32 *)(partBlock + 0x60));
            *(f32 *)(partBlock + 0x44) = FastAddRotations(*(f32 *)(partBlock + 0x44), *(f32 *)(partBlock + 0x64));
            *(f32 *)(partBlock + 0x48) = FastAddRotations(*(f32 *)(partBlock + 0x48), *(f32 *)(partBlock + 0x68));
            *(f32 *)(partBlock + 0x20) = FastCos(*(f32 *)(partBlock + 0x40)) * *(f32 *)(partBlock + 0x80);
            *(f32 *)(partBlock + 0x24) = FastSin(*(f32 *)(partBlock + 0x44)) * *(f32 *)(partBlock + 0x84);
            *(f32 *)(partBlock + 0x28) = -FastSin(*(f32 *)(partBlock + 0x48)) * *(f32 *)(partBlock + 0x88);
            partBlock += 0x10;
        }
    }
}

/* Store the supplied unsigned 32-bit word at owner byte offset 0xB 8. */
void object_store_word(int owner, unsigned int value)
{
  *(unsigned int *)(owner + 0xb8) = value;
  return;
}
