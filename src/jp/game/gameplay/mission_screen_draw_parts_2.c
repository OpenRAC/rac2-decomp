#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/map_overlay.h"
#include "structs/vector.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"

extern Vec2f g_list_screen_title_pos, g_list_screen_list_pos, g_list_screen_prev_pos, g_list_screen_next_pos;
extern Vec2f g_list_screen_scale __attribute__((sda));
/* Two views of one object: retail reads .x through $gp and .y through its absolute macro form. */
extern Vec2f D_001ADD00_gp __asm__("D_001ADD00__gp") __attribute__((section(".sdata")));
extern MapOverlay g_map_overlay_state;
extern int g_menu_text_id_table[];
extern char g_circle_menu_icon_data[];

int list_screen_layout_jp(UiListScreen *screen, int unused)
{
    Vec2f picture0_offset, picture2_offset, picture3_offset, picture1_offset;
    Vec2f title, list, prev, next;
    MapOverlay *overlay;
    int index;

    memset(&picture0_offset, 0, 8);
    memset(&picture2_offset, 0, 8);
    memset(&picture3_offset, 0, 8);
    memset(&picture1_offset, 0, 8);
    title = g_list_screen_title_pos;
    list = g_list_screen_list_pos;
    prev = g_list_screen_prev_pos;
    next = g_list_screen_next_pos;
    widget_set_scale(&screen->labels[1], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[2], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[3], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[4], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[5], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[6], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_position(screen->sprites, picture0_offset.x + screen->position[0],
                  picture0_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[1], picture1_offset.x + screen->position[0],
                  picture1_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[2], picture2_offset.x + screen->position[0],
                  picture2_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[3], picture3_offset.x + screen->position[0],
                  picture3_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(screen->labels, title.x + screen->position[0],
                  title.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[1], list.x + screen->position[0],
                  list.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[2], list.x + screen->position[0],
                  list.y + screen->position[1] + 18.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[3], list.x + screen->position[0],
                  list.y + screen->position[1] + 36.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[4], list.x + screen->position[0],
                  list.y + screen->position[1] + 54.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[5], list.x + screen->position[0],
                  list.y + screen->position[1] + 72.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[6], list.x + 8.0f + screen->position[0],
                  list.y + screen->position[1] + 90.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[7], prev.x + screen->position[0],
                  prev.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[8], next.x + screen->position[0],
                  next.y + screen->position[1], 0.0f, 0.0f);
    overlay = &g_map_overlay_state;
    text_format_location_name(screen->text, overlay->level);
    index = g_menu_text_id_table[overlay->level * 2 + 1];
    if (index >= 0)
        label_set_text(&screen->labels[8], (int)GetLocalizedString(index));
    else
        label_set_text(&screen->labels[8], (int)g_circle_menu_icon_data);
    return 0;
}
