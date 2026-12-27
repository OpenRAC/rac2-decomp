#include "common.h"
#include "globals/scene_playback_state.h"
#include "vector_math.h"
#include "game/render.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "globals/intro_frame_table.h"

extern int g_current_map_index;

extern IntroFrameTable g_intro_frame_table;

extern float g_white_fade_l02;

extern ScenePlaybackState g_scene_playback_state_l02;

/* `sda` with a size of at most 8: the argument is the one-instruction `$gp` address, as retail has it. */
extern char g_intro_overlay_quad[8] __attribute__((sda));

/* The callback level_update_moby_list_effects queues while the game state is 2. It reads the frame counter at +0x34
   of g_scene_playback_state_l02 (read afresh in every test, as retail does) and
   - for frames 0x10B-0x114, sets g_white_fade_l02 to that frame's entry of the ten-float table;
   - picks the overlay ids and the alpha for the frame's window: 1-0x136 id 0x46, cross-fading into id 0x47
     (alpha = (frame - 0x10E) / 40 * 127 of the new one, the rest for the old one) from frame 0x10F on;
     0x137-0x17C id 0x47; 0x17D-0x18F id 0x49 with a random extra in 0-2; 0x191-0x1B4 id 0x48, fading out
     (alpha 127 - (frame - 0x1A1) / 15 * 127, at least 0) after frame 0x1A1;
   - draws the ids (the second one with the complementary alpha) through DrawQuadWithRotatedUVs with the colour
     (alpha << 24) | 0x808080.
   The window limits sit in variables: retail compares them through registers (`slt` with the limit in
   a2/a3) and keeps every test of the ladder separate, where constants would fold into range tests.
   The unit is built with -g: the line label that then precedes the first div.s (the scheduler moves the
   next line's `li` above it) makes the assembler pad it with the two nops retail has, and the second
   div.s, which has no label in front of it, stays unpadded. */
/* During the intro cutscene, shows the timed picture overlays and fades them into each other. */
void cutscene_draw_intro_overlays(void *unused) {
    IntroFrameTable frame_table;
    int table_index, fade_frame, alpha, overlay_id, fade_out_id, extra;
    float fade_fraction;

    if (g_current_map_index == LEVEL_MAKTAR_NEBULA) {
        int first_end = 0x136, second_end = 0x17C, third_end = 0x190;

        frame_table = g_intro_frame_table;
        if (g_scene_playback_state_l02.frame >= 0x10B) {
            if (g_scene_playback_state_l02.frame < 0x115) {
                table_index = g_scene_playback_state_l02.frame - 0x10B;
                if (table_index < 10)
                    g_white_fade_l02 = frame_table.values[table_index];
            }
        }
        overlay_id = -1;
        fade_out_id = -1;
        alpha = 0x80;
        extra = 0;
        if (g_scene_playback_state_l02.frame > 0 && g_scene_playback_state_l02.frame <= first_end) {
            fade_frame = g_scene_playback_state_l02.frame - 0x10E;
            overlay_id = 0x46;
            if (fade_frame > 0) {
                overlay_id = 0x47;
                fade_fraction = IntToFloat(fade_frame);
                fade_fraction = fade_fraction / IntToFloat(0x28);
                fade_out_id = 0x46;
                alpha = FloatToInt(fade_fraction * 127.0f);
            }
        } else if (g_scene_playback_state_l02.frame > first_end && g_scene_playback_state_l02.frame <= second_end) {
            overlay_id = 0x47;
        } else if (g_scene_playback_state_l02.frame > second_end && g_scene_playback_state_l02.frame < third_end) {
            extra = math_random_int_range(0, 3);
            overlay_id = 0x49;
        } else if (g_scene_playback_state_l02.frame > third_end && g_scene_playback_state_l02.frame < 0x1B5) {
            fade_frame = g_scene_playback_state_l02.frame - 0x1A1;
            overlay_id = 0x48;
            if (fade_frame > 0) {
                fade_fraction = IntToFloat(fade_frame);
                fade_fraction = fade_fraction / IntToFloat(0xF);
                alpha = 0x7F - FloatToInt(fade_fraction * 127.0f);
            }
            if (alpha < 0)
                alpha = 0;
        }
        if (overlay_id != -1) {
            if (fade_out_id == -1 || overlay_id == fade_out_id) {
                DrawQuadWithRotatedUVs(g_intro_overlay_quad, overlay_id, 0, (alpha << 24) | 0x808080, extra);
            } else {
                DrawQuadWithRotatedUVs(g_intro_overlay_quad, overlay_id, 0, (alpha << 24) | 0x808080, extra);
                DrawQuadWithRotatedUVs(g_intro_overlay_quad, fade_out_id, 0, ((0x7F - alpha) << 24) | 0x808080, extra);
            }
        }
    }
}
