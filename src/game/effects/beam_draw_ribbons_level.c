#include "common.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "structs/moby.h"

/* Scrolls the sky layer's texture offset (wrapping it by 8) and draws its two layers
   with the current colours, the planet-specific colour pair and light set for planet
   20 in mode 2; planet 1 in mode 2 takes its own light set as well. Its own -G8 unit:
   the sky globals are $gp scalars. */
typedef struct {
    char pad0[0x38];
    short tex;
} SkyVars;
extern int g_current_map_index;
extern int g_current_game_mode;
extern SkyVars g_beam_level_params_first;
extern SkyVars g_beam_level_params_second;
extern float g_ribbon_uv_scroll __attribute__((sda));
extern float g_ribbon_scroll_step __attribute__((sda));
extern int g_ribbon_top_alpha __attribute__((sda));
extern int g_ribbon_bottom_alpha __attribute__((sda));
extern int g_ribbon_halo_color __attribute__((sda));
extern int g_ribbon_bottom_color __attribute__((sda));
extern float g_ribbon_normal_scale __attribute__((sda));
extern float g_ribbon_core_width __attribute__((sda));
extern float g_ribbon_halo_width __attribute__((sda));
extern float g_ribbon_outer_normal_scale __attribute__((sda));
extern float g_ribbon_outer_core_width __attribute__((sda));
extern float g_ribbon_outer_halo_width __attribute__((sda));
extern char g_beam_ribbon_points[];
extern void beam_draw_ribbon_with_halo(void *, int, int, float, float, float, int);
extern void beam_draw_anchor_glow_level(Moby *);

/* Scrolls the beam ribbons' texture offset, wrapping it by 8, and draws both ribbons and the
   anchor glow. Levels 1 and 20 in game mode 2 use their own texture settings, and level 20 also
   its own colors. */
void beam_draw_ribbons_level(Moby *moby)
{
    SkyVars *vars = moby->pvars;
    float offset;
    int top_alpha;
    int bottom_alpha;
    int halo_color;
    int bottom_color;

    if (g_current_map_index == LEVEL_OOZLA && g_current_game_mode == GAME_MODE_CUTSCENE)
        vars = &g_beam_level_params_first;
    if (g_current_map_index == LEVEL_YEEDIL && g_current_game_mode == GAME_MODE_CUTSCENE)
        vars = &g_beam_level_params_second;
    offset = g_ribbon_uv_scroll - g_ribbon_scroll_step;
    g_ribbon_uv_scroll = offset;
    if (offset <= -8.0f)
        g_ribbon_uv_scroll = offset + 8.0f;
    top_alpha = g_ribbon_top_alpha << 24;
    bottom_alpha = g_ribbon_bottom_alpha << 24;
    halo_color = top_alpha | g_ribbon_halo_color;
    bottom_color = bottom_alpha | g_ribbon_bottom_color;
    if (g_current_map_index == LEVEL_YEEDIL && g_current_game_mode == GAME_MODE_CUTSCENE) {
        halo_color = top_alpha | 0xEFCD12;
        bottom_color = bottom_alpha | 0xEF3212;
    }
    beam_draw_ribbon_with_halo(g_beam_ribbon_points, halo_color, bottom_color, g_ribbon_normal_scale, g_ribbon_core_width, g_ribbon_halo_width, vars->tex);
    beam_draw_ribbon_with_halo(g_beam_ribbon_points + 0x140, halo_color, bottom_color, g_ribbon_outer_normal_scale, g_ribbon_outer_core_width, g_ribbon_outer_halo_width, vars->tex);
    beam_draw_anchor_glow_level(moby);
}
