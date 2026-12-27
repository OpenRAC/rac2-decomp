#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/checkpoint.h"
#include "pvars/collectible_spot.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/hero.h"
#include "vector_math.h"

extern CheckpointState g_level_checkpoint_l11;

/* collectible_spot_update: per-frame update of a Joba moby tied to a save-data nibble.
   On its first frame it may call hero_reset_position_and_direction with a fixed position; within 32 units
   of the hero it keeps a snd_start_in_slot slot (level 11 only), otherwise frees it. When
   flag_is_third_pending_set is true, its level flag is set or its nibble is non-zero, it frees its
   eight child mobys, increments the 3-bit nibble (saturating at 7), releases the slot
   and removes itself.
   Built -O2 -G8 in its own unit. The child loop is a plain index loop over the state
   words, which gives the loop-invariant -1 $s4 and the state pointer $s3 as retail. */

extern u8 g_focus_lock_flag;
extern int g_current_map_index;
extern u8 g_moby_nibble_table[];
extern Moby *g_moby_pool_start_l11 __attribute__((sda));

/* Updates a collectible spot (moby class 4478): when it is taken it frees its child mobys, counts it in the save data and removes itself. */
void collectible_spot_update(Moby *moby) {
    float position[4];
    float rotation[4];
    CollectibleSpotVars *childIds = moby->pvars;
    int count, slot;
    VoicePoolRow *record;
    u8 *counter;
    if (moby->state == 0) {
        if (g_focus_lock_flag) {
            u16 id = (u16)moby->uid;
            int bits;
            if (g_level_checkpoint_l11.mobys.gone[(short)id] == 0) {
                bits = g_moby_nibble_table[((short)id >> 1) + g_current_map_index * 0x400];
                if ((u16)moby->uid & 1) bits = (bits >> 4) & 7;
                else bits &= 7;
                if (bits == 0 && moby_is_in_selected_zone(moby->position)) {
                    state_set_flag_one();
                    position[0] = 363.18f;
                    position[1] = 680.68f;
                    position[2] = 155.73f;
                    rotation[2] = DEG_PER_SEC(8100);
                    rotation[0] = 0;
                    rotation[1] = 0;
                    hero_reset_position_and_direction(position, rotation, 0, 1);
                }
            }
        }
        moby->state = 1;
    }
    if (vec_distance_xy(moby->position, g_hero.motion.pos) < 32.0f) {
        if (g_current_map_index == LEVEL_JOBA) {
            record = VOICE_ROW(childIds->slot);
            if ((int)record->voice.moby != (int)g_hero.moby || record->voice.state == VOICE_FREE)
                childIds->slot = snd_start_in_slot(27, 6, (int)g_hero.moby);
        }
    } else {
        slot = childIds->slot;
        if (slot != -1) {
            record = VOICE_ROW(slot);
            if ((int)record->voice.moby == (int)g_hero.moby && record->voice.state) snd_stop_voice(slot);
        }
        childIds->slot = -1;
    }
    if (!flag_is_third_pending_set(moby)) {
        u16 id = (u16)moby->uid;
        int bits;
        if (!g_level_checkpoint_l11.mobys.gone[(short)id]) {
            bits = g_moby_nibble_table[((short)id >> 1) + g_current_map_index * 0x400];
            if (!(((u16)moby->uid & 1)
                ? ((bits >> 4) & 7) != 0
                : (bits & 7) != 0)) {
                return;
            }
        }
    }
    for (count = 0; count < 8; count++) {
        if (((int *)childIds)[count] != -1) DeleteMoby(&g_moby_pool_start_l11[((int *)childIds)[count]]);
    }
    {
        int counter_id = (u16)moby->uid;
        if (counter_id & 1) {
            counter = &g_moby_nibble_table[((short)counter_id >> 1) + g_current_map_index * 0x400];
            if (((*counter >> 4) & 7) != 7) *counter += 16;
        } else {
            counter = &g_moby_nibble_table[((short)counter_id >> 1) + g_current_map_index * 0x400];
            if ((*counter & 7) != 7) ++*counter;
        }
    }
    {
        int final_slot = childIds->slot;
        if (final_slot != -1) {
            record = VOICE_ROW(final_slot);
            if ((int)record->voice.moby == (int)g_hero.moby && record->voice.state) snd_stop_voice(final_slot);
        }
        childIds->slot = -1;
        DeleteMoby(moby);
    }
}
