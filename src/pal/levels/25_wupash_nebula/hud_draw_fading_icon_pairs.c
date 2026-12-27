#include "common.h"
#include "hud_scale.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/moby.h"

typedef struct { u8 bytes[16]; } HudFadingIconBlock;

/* hud_draw_fading_icon_pairs_pal, the PAL copy of hud_draw_fading_icon_pairs: the same C. */

/* hud_draw_fading_icon_pairs_pal, this level's copy of DrawFadingHudIconPairs (DrawFadingHudIconPairs, in
   src/levels/10_hrugis_cloud/draw_fading_hud_icon_pairs.c): the same C, with this level's data, the timer at
   +0x30 and 1.1f for the last two pairs' scale. Two sprite pairs, the timed pair (faded in and out over its
   first and last ten frames, otherwise drawn in full with its icon and count), and two more pairs. */

extern u8 *g_mission_moby __attribute__((sda));
extern int g_hud_icon_pairs_initialized __attribute__((sda));
extern int g_mission_last_map_index __attribute__((sda));
/* The count shown beside the icon is the fourth word of this block. Read as an element, it stays a
   two-word load, which keeps it out of the timer test's delay slot as in retail. */
extern int g_current_map_index[] __attribute__((sda));
extern u8 *g_ui_l25;
extern int g_hud_icon_pair_x __attribute__((sda)), g_hud_icon_pair_x_second __attribute__((sda));
extern int g_hud_text_x_left __attribute__((sda)), g_hud_text_x_right __attribute__((sda));
extern int g_hud_icon_pair_y, g_hud_icon_pair_y_second, g_hud_text_y_left, g_hud_text_y_right;
extern float g_hud_scale_l25;
extern int g_hud_mode_l25;
extern HudFadingIconBlock g_hud_sprite_color;
extern char g_str_hud_map_index_format[] MACRO_ADDR;
/* (sprite, color, x, y, scale, alpha, angle) */
extern s32 sprintf(char *, const char *, ...);

/* The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale. */
static __inline__ s32 screen_coord(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_hud_scale_l25 + 0.5f;

    if (mode == 1)
        return (s32)(scaled + offset);
    return (s32)scaled;
}

HUD_LABEL_Y(g_hud_scale_l25, g_hud_mode_l25)

/* One sprite of a pair at (x, y): its y scaled for the display. */
#define HUD_SPRITE(id, color, x, y, scale, alpha, angle)                                       \
    {                                                                                          \
        sprite = image_table_find(D_L25_001A904C + 0x8710, id);                                   \
        gfx_draw_scaled_object_two_axes(sprite, color, (f32)(x),                                                 \
                      (f32)hud_label_y(sprite, (f32)(y)), scale, alpha, angle); \
    }

/* Draws the HUD icon pairs: the first, the timed pair (faded in and out over its first and last ten frames), and two more. */
void hud_draw_fading_icon_pairs_pal(s32 first, s32 second, s32 third, s32 fourth)
{
    u8 *state = ((Moby *)g_mission_moby)->pvars;
    f32 fade;
    void *sprite;
    char text[128];
    HudFadingIconBlock color;

    if (g_hud_icon_pairs_initialized == 0) {
        g_mission_last_map_index = g_current_map_index[3];
        g_hud_icon_pairs_initialized = 1;
    }
    if (g_ui_l25 == 0)
        return;
    if (first) {
        HUD_SPRITE(0xBD, 0x60442D00, g_hud_icon_pair_x, g_hud_icon_pair_y, -1.0f, 1.0f, 0.0f);
        HUD_SPRITE(0xBE, 0x55F0C070, g_hud_icon_pair_x, g_hud_icon_pair_y, -1.0f, 1.0f, 0.0f);
    }
    if (second && g_mission_last_map_index < g_current_map_index[3]) {
        if (fast_dec_word_timer(state + 0x30) == 0) {
            if (*(s32 *)(state + 0x30) >= 291) {
                fade = IntToFloat(250 - *(s32 *)(state + 0x30)) * 0.1f;
                if (fade > 1.0f)
                    fade = 1.0f;
                else if (fade < 0.0f)
                    fade = 0.0f;
                HUD_SPRITE(0xBF, 0x60442D00, g_hud_icon_pair_x_second, g_hud_icon_pair_y_second, fade, fade, 0.0f);
                HUD_SPRITE(0xC0, 0x55F0C070, g_hud_icon_pair_x_second, g_hud_icon_pair_y_second, fade, fade, 0.0f);
            } else if (*(s32 *)(state + 0x30) < 10) {
                fade = IntToFloat(*(s32 *)(state + 0x30)) * 0.1f;
                if (fade > 1.0f)
                    fade = 1.0f;
                else if (fade < 0.0f)
                    fade = 0.0f;
                HUD_SPRITE(0xBF, 0x60442D00, g_hud_icon_pair_x_second, g_hud_icon_pair_y_second, fade, fade, 0.0f);
                HUD_SPRITE(0xC0, 0x55F0C070, g_hud_icon_pair_x_second, g_hud_icon_pair_y_second, fade, fade, 0.0f);
            } else {
                s32 textX;

                HUD_SPRITE(0xBF, 0x60442D00, g_hud_icon_pair_x_second, g_hud_icon_pair_y_second, 1.0f, 1.0f, 0.0f);
                HUD_SPRITE(0xC0, 0x55F0C070, g_hud_icon_pair_x_second, g_hud_icon_pair_y_second, 1.0f, 1.0f, 0.0f);
                color = g_hud_sprite_color;
                hud_draw_sprite_gradient(GetIconFrame(0xEAA2, 3), g_hud_icon_pair_x_second - 51,
                              screen_coord(g_hud_mode_l25, (f32)(g_hud_icon_pair_y_second - 13), 1.0f), 28, 28, &color);
                sprintf(text, g_str_hud_map_index_format, g_current_map_index[3]);
                textX = g_hud_icon_pair_x_second + 5;
                text_draw_medium(textX, hud_label_y((void *)textX, (f32)(g_hud_icon_pair_y_second + 2)),
                              0x80808080, text, 128);
            }
        } else {
            g_mission_last_map_index = g_current_map_index[3];
            *(s32 *)(state + 0x30) = 250;
        }
    }
    if (third) {
        HUD_SPRITE(0xC1, 0x60442D00, g_hud_text_x_left, g_hud_text_y_left, 1.1f, 1.0f, 0.0f);
        HUD_SPRITE(0xC2, 0x55F0C070, g_hud_text_x_left, g_hud_text_y_left, 1.1f, 1.0f, 0.0f);
    }
    if (fourth) {
        HUD_SPRITE(0xC1, 0x60442D00, g_hud_text_x_right, g_hud_text_y_right, 1.1f, 1.0f, 0.0f);
        HUD_SPRITE(0xC2, 0x55F0C070, g_hud_text_x_right, g_hud_text_y_right, 1.1f, 1.0f, 0.0f);
    }
}
