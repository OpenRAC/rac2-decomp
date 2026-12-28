#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/movie.h"
#include "globals/scene_played_bits.h"
#include "globals/scene_playback_state.h"
#include "structs/class_model.h"

extern int PlayBonusReelWithGameLoop_jp(int unused);
extern int mpeg_play_movie_by_id_jp(unsigned int id);

/* The state word this function reads and the word it writes back live in the
   program's own memory, so they carry no level address. */
extern int g_scene_sequence_id __attribute__((sda));
extern int g_scene_sequence_end_state;

extern ScenePlayedBits g_scene_played_bits;
extern char g_scene_music_state[];

/* Acts on the state the program names: raises the flag bits that belong to
   that state in the resident state block, then has the two state machines
   take it (each one stops the rest when it answers that it is busy). The
   selector's pending byte is cleared on the way in and set on the way out,
   and the program is told the selection ended in state 6. */
void scene_start_sequence_for_state_jp(void)
{
    int stateId = g_scene_sequence_id;

    g_scene_music_state[7] = 0;

    if (stateId == 0xA9) {
        g_scene_played_bits.unk_000 |= 2;
        g_scene_played_bits.unk_0A8 |= 0x600;
        if (!PlayBonusReelWithGameLoop_jp(0xA9)) {
            if (!mpeg_play_movie_by_id_jp(1)) {
                PlayBonusReelWithGameLoop_jp(0xAA);
            }
        }
    } else if (stateId == 0x17) {
        mpeg_play_movie_by_id_jp(0x17);
    } else if (stateId == 0xAB) {
        g_scene_played_bits.unk_0A8 |= 0x800;
        g_scene_played_bits.unk_018 = (g_scene_played_bits.unk_018 & 0xFEFFFFFF) | 0x1000000;
        g_scene_played_bits.fac |= 0x1000;
        if (!PlayBonusReelWithGameLoop_jp(0xAB)) {
            if (!mpeg_play_movie_by_id_jp(0x18)) {
                PlayBonusReelWithGameLoop_jp(0xAC);
            }
        }
    } else if (stateId == 0xAD) {
        g_scene_played_bits.unk_018 = (g_scene_played_bits.unk_018 & 0xFDFFFFFF) | 0x2000000;
        g_scene_played_bits.fac |= 0x6000;
        if (!PlayBonusReelWithGameLoop_jp(0xAD)) {
            if (!mpeg_play_movie_by_id_jp(0x19)) {
                PlayBonusReelWithGameLoop_jp(0xAE);
            }
        }
    } else if (stateId == 0x1A) {
        mpeg_play_movie_by_id_jp(0x1A);
    } else if (stateId == 0x1B) {
        mpeg_play_movie_by_id_jp(0x1B);
    } else if (stateId == 0xAF) {
        g_scene_played_bits.fac |= 0x8000;
        g_scene_played_bits.unk_01C = (g_scene_played_bits.unk_01C & 0xEFFFFFFF) | 0x10000000;
        g_scene_played_bits.unk_0B0 = (g_scene_played_bits.unk_0B0 & 0xFFFEFFFF) | 0x10000;
        if (!PlayBonusReelWithGameLoop_jp(0xAF)) {
            if (!mpeg_play_movie_by_id_jp(0x1C)) {
                PlayBonusReelWithGameLoop_jp(0xB0);
            }
        }
    }
    g_scene_music_state[7] = 1;
    { int six = 6; g_scene_sequence_end_state = six; }
}
