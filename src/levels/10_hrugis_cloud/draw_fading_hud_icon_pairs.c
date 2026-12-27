#include "common.h"
#include "hud_scale.h"
#include "structs/moby.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/render.h"

/* DrawFadingHudIconPairs: two sprite pairs, the timed pair (faded in and out over its first and last ten
   frames, otherwise drawn in full with its icon and count), and two more pairs. */

typedef struct { u8 bytes[16]; } FadingHudIconBlock;

extern Moby *g_hud_blink_moby __attribute__((sda));
extern int g_hud_first_draw_done __attribute__((sda));
extern int g_hud_last_map_value __attribute__((sda));
/* The count shown beside the icon is the fourth word of this block. Read as an element, it stays a
   two-word load, which keeps it out of the timer test's delay slot as in retail. */
extern int g_current_map_index[] __attribute__((sda));
extern u8 *g_ui_l10;
extern int g_hud_panel_first_x __attribute__((sda)), g_hud_icon_x __attribute__((sda));
extern int g_hud_panel_second_x __attribute__((sda)), g_hud_panel_third_x __attribute__((sda));
extern int g_hud_panel_first_y, g_hud_icon_y, g_hud_panel_second_y, g_hud_panel_third_y;
extern float g_hud_scale_l10;
extern int g_hud_mode_l10;
extern FadingHudIconBlock g_hud_color_block_active;
extern char g_str_hud_map_format[] MACRO_ADDR;
/* (sprite, color, x, y, scale, alpha, angle) */
extern s32 sprintf(char *, const char *, ...);

/* The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale. */
static __inline__ s32 screen_coord(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_hud_scale_l10 + 0.5f;

    if (mode == 1)
        return (s32)(scaled + offset);
    return (s32)scaled;
}

HUD_LABEL_Y(g_hud_scale_l10, g_hud_mode_l10)

/* One sprite of a pair at (x, y): its y scaled for the display. */
#define HUD_SPRITE(id, color, x, y, scale, alpha, angle)                                       \
    {                                                                                          \
        sprite = image_table_find(D_L10_001A904C + 0x8710, id);                                   \
        gfx_draw_scaled_object_two_axes(sprite, color, (f32)(x),                                                 \
                      (f32)hud_label_y(sprite, (f32)(y)), scale, alpha, angle); \
    }

/* Draws the HUD icon pairs (and the fading counter) used by the mission screens. */
void DrawFadingHudIconPairs(s32 first, s32 second, s32 third, s32 fourth)
{
    u8 *state = ((Moby *)(u8 *)g_hud_blink_moby)->pvars;
    f32 fade;
    void *sprite;
    char text[128];
    FadingHudIconBlock color;

    if (g_hud_first_draw_done == 0) {
        g_hud_last_map_value = g_current_map_index[3];
        g_hud_first_draw_done = 1;
    }
    if (g_ui_l10 == 0)
        return;
    if (first) {
        HUD_SPRITE(0xBD, 0x60442D00, g_hud_panel_first_x, g_hud_panel_first_y, -1.0f, 1.0f, 0.0f);
        HUD_SPRITE(0xBE, 0x55F0C070, g_hud_panel_first_x, g_hud_panel_first_y, -1.0f, 1.0f, 0.0f);
    }
    if (second && g_hud_last_map_value < g_current_map_index[3]) {
        if (fast_dec_word_timer(state + 0x4C) == 0) {
            if (*(s32 *)(state + 0x4C) >= 291) {
                fade = IntToFloat(300 - *(s32 *)(state + 0x4C)) * 0.1f;
                if (fade > 1.0f)
                    fade = 1.0f;
                else if (fade < 0.0f)
                    fade = 0.0f;
                HUD_SPRITE(0xBF, 0x60442D00, g_hud_icon_x, g_hud_icon_y, fade, fade, 0.0f);
                HUD_SPRITE(0xC0, 0x55F0C070, g_hud_icon_x, g_hud_icon_y, fade, fade, 0.0f);
            } else if (*(s32 *)(state + 0x4C) < 10) {
                fade = IntToFloat(*(s32 *)(state + 0x4C)) * 0.1f;
                if (fade > 1.0f)
                    fade = 1.0f;
                else if (fade < 0.0f)
                    fade = 0.0f;
                HUD_SPRITE(0xBF, 0x60442D00, g_hud_icon_x, g_hud_icon_y, fade, fade, 0.0f);
                HUD_SPRITE(0xC0, 0x55F0C070, g_hud_icon_x, g_hud_icon_y, fade, fade, 0.0f);
            } else {
                s32 textX;

                HUD_SPRITE(0xBF, 0x60442D00, g_hud_icon_x, g_hud_icon_y, 1.0f, 1.0f, 0.0f);
                HUD_SPRITE(0xC0, 0x55F0C070, g_hud_icon_x, g_hud_icon_y, 1.0f, 1.0f, 0.0f);
                color = g_hud_color_block_active;
                hud_draw_sprite_gradient(GetIconFrame(0xEAA2, 3), g_hud_icon_x - 51,
                              screen_coord(g_hud_mode_l10, (f32)(g_hud_icon_y - 13), 1.0f), 28, 28, &color);
                sprintf(text, g_str_hud_map_format, g_current_map_index[3]);
                textX = g_hud_icon_x + 5;
                text_draw_medium(textX, hud_label_y((void *)textX, (f32)(g_hud_icon_y + 2)),
                              0x80808080, text, 128);
            }
        } else {
            g_hud_last_map_value = g_current_map_index[3];
            *(s32 *)(state + 0x4C) = 300;
        }
    }
    if (third) {
        HUD_SPRITE(0xC1, 0x60442D00, g_hud_panel_second_x, g_hud_panel_second_y, 1.35f, 1.0f, 0.0f);
        HUD_SPRITE(0xC2, 0x55F0C070, g_hud_panel_second_x, g_hud_panel_second_y, 1.35f, 1.0f, 0.0f);
    }
    if (fourth) {
        HUD_SPRITE(0xC1, 0x60442D00, g_hud_panel_third_x, g_hud_panel_third_y, 1.35f, 1.0f, 0.0f);
        HUD_SPRITE(0xC2, 0x55F0C070, g_hud_panel_third_x, g_hud_panel_third_y, 1.35f, 1.0f, 0.0f);
    }
}
