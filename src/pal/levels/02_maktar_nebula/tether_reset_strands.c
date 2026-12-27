#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/tether.h"

/* tether_reset_strands_pal, the PAL copy of tether_reset_strands: the same C, where the timer takes
   PAL's 50 Hz scale and is stored after the two zero stores. It is a unit of its own: it needs
   the opt-in quadword-copy profile and its scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier,
   config/cflags.txt), which give retail's grouped `lq`/`sq` with register addresses and keep the
   instructions around the copy on their own side of it. */


extern int g_tether_strands_dirty __attribute__((sda));

extern int g_tether_reset_value __attribute__((sda));

extern float g_tether_strand_length __attribute__((sda));

extern int g_tether_l02_state_word;

extern int g_tether_state_flag;

extern float g_tether_strand_points[20][4];

extern int g_tether_strand_prev_heights[20];

extern float g_tether_strand_sideways[20][4];

extern int g_tether_strand_heights[20];

extern short g_tether_strand_ids[4];

extern short g_tether_strand_lengths[8] __attribute__((sda));

extern int g_tether_l02_height_phase __attribute__((sda));

extern int g_tether_lateral_phase __attribute__((sda));

extern int g_tether_l02_wave_phase_2 __attribute__((sda));


/* Resets the tether's strand points, heights and wave phases once when they are flagged dirty (PAL timing scale). */
void tether_reset_strands_pal(Moby *moby) {
    TetherVars *state;
    float strand_dir[4];
    float strand_step[4];
    int i;
    int j;
    short no_id;

    state = moby->pvars;
    if (g_tether_strands_dirty != 0) {
        g_tether_strands_dirty = 0;
        g_tether_state_flag = 0;
        g_tether_l02_state_word = PAL_FRAMES(g_tether_reset_value);
        FastVecSub(strand_dir, state->end, state->start);
        vec_scale_to_length(strand_step, strand_dir, g_tether_strand_length * 0.05f);
        vec_copy(g_tether_strand_points[0], state->start);
        for (i = 1; i < 20; i++) {
            FastVecAdd(g_tether_strand_points[i], g_tether_strand_points[i - 1], strand_step);
            g_tether_strand_prev_heights[i] = 0;
            vec_clear_128(g_tether_strand_sideways[i]);
            g_tether_strand_heights[i] = 0;
        }
        no_id = -1;
        for (j = 3; j >= 0; j--)
            g_tether_strand_ids[j] = no_id;
        g_tether_strand_lengths[0] = 8;
        g_tether_strand_lengths[4] = 4;
        g_tether_strand_lengths[1] = 4;
        g_tether_strand_lengths[2] = 8;
        g_tether_strand_lengths[5] = 2;
        g_tether_strand_lengths[6] = 4;
        g_tether_strand_lengths[3] = 4;
        g_tether_strand_lengths[7] = 2;
        g_tether_l02_height_phase = 0;
        g_tether_lateral_phase = 0;
        g_tether_l02_wave_phase_2 = 0;
    }
}
