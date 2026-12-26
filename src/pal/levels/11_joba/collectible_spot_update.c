#include "common.h"
#include "pvars/collectible_spot.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* func_PAL_L11_004791F0, the PAL copy of func_L11_00472E10: the same C, where func_L00_002B9D60
   becomes func_PAL_L00_002B9CD8. */

extern u8 g_focus_lock_flag;
extern int g_current_map_index;
extern u8 g_moby_nibble_table[];
typedef struct { u8 prefix[0x464]; u8 flags[1]; } LevelFlags;
extern LevelFlags g_level_flags;
extern SoundVoices g_sound_state;
extern u8 *g_moby_l11_table __attribute__((sda));
extern int moby_is_in_selected_zone(void *);
extern void state_set_flag_one(void);
extern void hero_reset_position_and_direction_pal(float *, float *, int, int);
extern float vec_distance_xy(void *, void *);
extern int snd_start_in_slot(int, int, int);
extern void snd_stop_voice(int);
extern int flag_is_third_pending_set(u8 *);
extern void DeleteMoby(void *);

/* Updates a collectible spot (moby class 4478): when it is taken it frees its child mobys, counts it in the save data and removes itself (PAL: 50 Hz timings). */
void collectible_spot_update_pal(Moby *moby) {
    float position[4];
    float rotation[4];
    CollectibleSpotVars *vars = moby->pvars;
    int count, slot;
    VoicePoolRow *record;
    u8 *counter;
    if (moby->state == 0) {
        if (g_focus_lock_flag) {
            u16 id = (u16)moby->uid;
            int bits;
            if (g_level_flags.flags[(short)id] == 0) {
                bits = g_moby_nibble_table[((short)id >> 1) + g_current_map_index * 0x400];
                if ((u16)moby->uid & 1) bits = (bits >> 4) & 7;
                else bits &= 7;
                if (bits == 0 && moby_is_in_selected_zone(moby->position)) {
                    state_set_flag_one();
                    position[0] = 363.18f;
                    position[1] = 680.68f;
                    position[2] = 155.73f;
                    rotation[2] = 2.3561947f;
                    rotation[0] = 0;
                    rotation[1] = 0;
                    hero_reset_position_and_direction_pal(position, rotation, 0, 1);
                }
            }
        }
        moby->state = 1;
    }
    if (vec_distance_xy(moby->position, g_hero.motion.pos) < 32.0f) {
        if (g_current_map_index == 11) {
            record = VOICE_ROW(vars->slot);
            if ((int)record->voice.moby != (int)g_hero.moby || record->voice.state == VOICE_FREE)
                vars->slot = snd_start_in_slot(27, 6, (int)g_hero.moby);
        }
    } else {
        slot = vars->slot;
        if (slot != -1) {
            record = VOICE_ROW(slot);
            if ((int)record->voice.moby == (int)g_hero.moby && record->voice.state) snd_stop_voice(slot);
        }
        vars->slot = -1;
    }
    if (!flag_is_third_pending_set(moby)) {
        u16 id = (u16)moby->uid;
        int bits;
        if (!g_level_flags.flags[(short)id]) {
            bits = g_moby_nibble_table[((short)id >> 1) + g_current_map_index * 0x400];
            if (!(((u16)moby->uid & 1)
                ? ((bits >> 4) & 7) != 0
                : (bits & 7) != 0)) {
                return;
            }
        }
    }
    for (count = 0; count < 8; count++) {
        if (((int *)vars)[count] != -1) DeleteMoby(g_moby_l11_table + ((int *)vars)[count] * 0x100);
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
        int final_slot = vars->slot;
        if (final_slot != -1) {
            record = VOICE_ROW(final_slot);
            if ((int)record->voice.moby == (int)g_hero.moby && record->voice.state) snd_stop_voice(final_slot);
        }
        vars->slot = -1;
        DeleteMoby(moby);
    }
}
