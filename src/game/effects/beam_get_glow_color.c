#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BeamDrawVars {
    /* 0x00 */ u8 pad_00[0x3E];
    /* 0x3E */ s16 unk_3E;
} BeamDrawVars;

extern int g_beam_glow_game_mode __attribute__((sda));
extern int g_beam_glow_color_yeedil __attribute__((sda));
extern int g_beam_glow_color_default __attribute__((sda));

extern int g_current_map_index;

/* Picks the beam's glow colour. Level 20 in mode 2 has its own colour, every other case uses the normal one. */
int beam_get_glow_color(void) {
    return g_current_map_index == 20 && g_beam_glow_game_mode == 2
        ? g_beam_glow_color_yeedil : g_beam_glow_color_default;
}

extern void DrawBeamAndArcTwoPassQuads(void *, int, int, int, float, float, float);
extern void beam_draw_anchor_glow(void *);

/* The globals below are read through $gp (small data) or absolutely, and each of
   them sits at another address in every program, so the names carry no level. */
extern float g_beam_ribbons_uv_scroll __attribute__((sda));
extern float g_beam_ribbons_scroll_step __attribute__((sda));
extern int g_beam_main_core_alpha __attribute__((sda));
extern int g_beam_main_halo_alpha __attribute__((sda));
extern float g_beam_main_normal_scale __attribute__((sda));
extern float g_beam_main_halo_width __attribute__((sda));
extern float g_beam_main_halo_extend __attribute__((sda));
extern int g_beam_outer_core_alpha __attribute__((sda));
extern int g_beam_outer_halo_alpha __attribute__((sda));
extern float g_beam_outer_normal_scale __attribute__((sda));
extern float g_beam_outer_halo_width __attribute__((sda));
extern float g_beam_outer_halo_extend __attribute__((sda));
extern char g_beam_main_ribbon_points[];
extern char g_beam_branch_points[];
extern short g_beam_branch_alpha_0;
extern short g_beam_branch_alpha_1;
extern short g_beam_branch_alpha_2;
extern short g_beam_branch_alpha_3;

/* Draws the beam: scrolls its texture, draws its two main ribbons and four small ones, then the glow at its end. */
void beam_draw_ribbons(Moby *object) {
    BeamDrawVars *unit = object->pvars;
    float value = g_beam_ribbons_uv_scroll - g_beam_ribbons_scroll_step;

    g_beam_ribbons_uv_scroll = value;
    if (value <= -8.0f) {
        g_beam_ribbons_uv_scroll = value + 8.0f;
    }
    {
        char *first = g_beam_main_ribbon_points;

        DrawBeamAndArcTwoPassQuads(first, g_beam_main_core_alpha, g_beam_main_halo_alpha,
            unit->unk_3E, g_beam_main_normal_scale,
            g_beam_main_halo_width, g_beam_main_halo_extend);
        DrawBeamAndArcTwoPassQuads(first + 0x140, g_beam_outer_core_alpha, g_beam_outer_halo_alpha,
            unit->unk_3E, g_beam_outer_normal_scale,
            g_beam_outer_halo_width, g_beam_outer_halo_extend);
    }
    {
        char *second = g_beam_branch_points;

        DrawBeamAndArcTwoPassQuads(second, g_beam_branch_alpha_0, g_beam_branch_alpha_0, 5,
            g_beam_outer_normal_scale, g_beam_outer_halo_width, 0.2f);
        DrawBeamAndArcTwoPassQuads(second + 0x50, g_beam_branch_alpha_1, g_beam_branch_alpha_1, 5,
            g_beam_outer_normal_scale, g_beam_outer_halo_width, 0.2f);
        DrawBeamAndArcTwoPassQuads(second + 0xA0, g_beam_branch_alpha_2, g_beam_branch_alpha_2, 5,
            g_beam_outer_normal_scale, g_beam_outer_halo_width, 0.2f);
        DrawBeamAndArcTwoPassQuads(second + 0xF0, g_beam_branch_alpha_3, g_beam_branch_alpha_3, 5,
            g_beam_outer_normal_scale, g_beam_outer_halo_width, 0.2f);
    }
    beam_draw_anchor_glow(object);
}
