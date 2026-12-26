#include "include_asm.h"
#include "names.h"
extern int g_scene_sequence_id __attribute__((sda));
extern int g_scene_sequence_end_state;
typedef struct {
    unsigned int f00;
    unsigned char pad00[0x14];
    unsigned int f18;
    unsigned int f1c;
    unsigned char pad01[0x88];
    unsigned int fa8;
    unsigned int fac;
    unsigned int fb0;
} SelectionFlags;
extern SelectionFlags g_request_flag_table;
extern char g_scene_music_state[];
extern int PlayBonusReelWithGameLoop(int);
extern int mpeg_play_movie_by_id(int);

/* Acts on the state the program names: raises the flag bits that belong to
   that state in the resident state block, then has the two state machines
   take it (each one stops the rest when it answers that it is busy). The
   selector's pending byte is cleared on the way in and set on the way out,
   and the program is told the selection ended in state 6. */
void scene_start_sequence_for_state_pal(void)
{
    int sequence_id = g_scene_sequence_id;

    g_scene_music_state[7] = 0;

    if (sequence_id == 0xA9) {
        g_request_flag_table.f00 |= 2;
        g_request_flag_table.fa8 |= 0x600;
        if (!PlayBonusReelWithGameLoop(0xA9)) {
            if (!mpeg_play_movie_by_id(1)) {
                PlayBonusReelWithGameLoop(0xAA);
            }
        }
    } else if (sequence_id == 0x17) {
        mpeg_play_movie_by_id(0x17);
    } else if (sequence_id == 0xAB) {
        g_request_flag_table.fa8 |= 0x800;
        g_request_flag_table.f18 = (g_request_flag_table.f18 & 0xFEFFFFFF) | 0x1000000;
        g_request_flag_table.fac |= 0x1000;
        if (!PlayBonusReelWithGameLoop(0xAB)) {
            if (!mpeg_play_movie_by_id(0x18)) {
                PlayBonusReelWithGameLoop(0xAC);
            }
        }
    } else if (sequence_id == 0xAD) {
        g_request_flag_table.f18 = (g_request_flag_table.f18 & 0xFDFFFFFF) | 0x2000000;
        g_request_flag_table.fac |= 0x6000;
        if (!PlayBonusReelWithGameLoop(0xAD)) {
            if (!mpeg_play_movie_by_id(0x19)) {
                PlayBonusReelWithGameLoop(0xAE);
            }
        }
    } else if (sequence_id == 0x1A) {
        mpeg_play_movie_by_id(0x1A);
    } else if (sequence_id == 0x1B) {
        mpeg_play_movie_by_id(0x1B);
    } else if (sequence_id == 0xAF) {
        g_request_flag_table.fac |= 0x8000;
        g_request_flag_table.f1c = (g_request_flag_table.f1c & 0xEFFFFFFF) | 0x10000000;
        g_request_flag_table.fb0 = (g_request_flag_table.fb0 & 0xFFFEFFFF) | 0x10000;
        if (!PlayBonusReelWithGameLoop(0xAF)) {
            if (!mpeg_play_movie_by_id(0x1C)) {
                PlayBonusReelWithGameLoop(0xB0);
            }
        }
    }
    g_scene_music_state[7] = 1;
    { int six = 6; g_scene_sequence_end_state = six; }
}
