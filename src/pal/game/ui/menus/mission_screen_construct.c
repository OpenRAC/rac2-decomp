#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/map_overlay.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/usage_stat.h"

/* Initialises eight sub-objects at byte offsets 8, 84, 160, 236 (step 76) and 312, 384, 456, 528 (step 72) of the argument with two different helpers and returns the argument. */
void *mission_screen_construct_pal(UiMissionScreen *screen)
{
    sprite_construct(screen->sprites);
    sprite_construct(&screen->sprites[1]);
    sprite_construct(&screen->sprites[2]);
    sprite_construct(&screen->sprites[3]);
    label_construct(screen->labels);
    label_construct(&screen->labels[1]);
    label_construct(&screen->labels[2]);
    label_construct(&screen->labels[3]);
    return screen;
}

extern Vec2f g_mission_screen_first_text_offset;
extern Vec2f g_mission_screen_second_text_offset;
extern Vec2f g_mission_screen_third_text_offset;

extern int g_level_frame_count __attribute__((sda));
extern int g_selected_map_index;
extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern UsageStat g_progress_statistics[];

/* mission_screen_place_parts_pal, the PAL copy of mission_screen_place_parts: the same C, where the widgets from +0x180 sit 0x10 and 0x20 further on,
   the object at +0x258 is at +0x298, and the highest level time is scaled to 50 Hz before it is compared and kept. */
int mission_screen_place_parts_pal(UiMissionScreen *screen)
{
    Vec2f picture0_offset = {0.0f, 0.0f};
    Vec2f picture2_offset = {0.0f, 0.0f};
    Vec2f picture3_offset = {0.0f, 0.0f};
    Vec2f picture1_offset = {0.0f, 0.0f};
    Vec2f text0_offset = g_mission_screen_first_text_offset;
    Vec2f text1_offset = g_mission_screen_second_text_offset;
    Vec2f text2_offset = g_mission_screen_third_text_offset;

    widget_set_position(screen->sprites, picture0_offset.x + screen->position[0], picture0_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[1], picture1_offset.x + screen->position[0], picture1_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[2], picture2_offset.x + screen->position[0], picture2_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[3], picture3_offset.x + screen->position[0], picture3_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(screen->labels, text0_offset.x + screen->position[0], text0_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[1], text1_offset.x + screen->position[0], text1_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[2], text2_offset.x + screen->position[0], text2_offset.y + screen->position[1], 0.0f, 0.0f);
    text_format_location_name(screen->name, g_selected_map_index);
    if (g_level_frame_count >= 11) {
        if (g_progress_statistics[38].count < 0xffff) g_progress_statistics[38].count++;
    }
    if (PAL_FRAMES(g_frame_counter) > g_progress_statistics[38].last_time) g_progress_statistics[38].last_time = PAL_FRAMES(g_frame_counter);
    g_progress_statistics[38].level_mask = (g_progress_statistics[38].level_mask | (1 << g_current_map_index)) | 0x80000000;
    return 0;
}

extern void label_draw_pal(char *a);

/* early-returns when a 32-bit field is zero, otherwise calls one helper four times and another three times with fixed byte offsets off the argument pointer. */
void mission_screen_draw_parts_pal(UiMissionScreen *screen)
{
    if (screen->enabled == 0)
        return;
    sprite_draw(screen->sprites);
    sprite_draw(&screen->sprites[1]);
    sprite_draw(&screen->sprites[2]);
    sprite_draw(&screen->sprites[3]);
    label_draw_pal(screen->labels);
    label_draw_pal(&screen->labels[1]);
    label_draw_pal(&screen->labels[2]);
}

void popup_set_flag_on_pal(UiPopup *popup) {s32 flagValue=1;popup->flag=flagValue;}

void popup_set_box_value_pal(UiPopup *owner, int value)
{
    prompt_bar_set_texts_enabled(&owner->prompts, value);
}

/* Measured target: byte-identical across all 27 levels. */
void popup_set_row_pal(UiPopup *popup, s32 row) { popup->row = row; }

/* Calls a one-argument helper three times with three fixed small integers, passes the three results and a pointer plus 8 to a four-argument helper, calls a two-argument helper with the same address and 0.0f, then clears the word at offset 764. */
/* Sets the pop-up's three texts and resets its scale, then clears its flag. */
void popup_init_texts_hidden_pal(UiPopup *popup)
{
    int first = GetLocalizedString(TEXT_SAVE_GAME);
    int second = GetLocalizedString(TEXT_SELECT_FILE);

    prompt_bar_set_texts(&popup->prompts, first, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_spacing(&popup->prompts, 0.0f);
    popup->unk_2FC = 0;
}

extern char *sprite_construct_l00(char *object);
extern char *label_construct_l00(char *object);

/* calls two one-argument functions on a sequence of sub-objects of the argument (four at 8..236 stride 76, nine at 312..888 stride 72) and returns the argument */
char *list_screen_construct_pal(UiListScreen *object)
{
    sprite_construct_l00(object->sprites);
    sprite_construct_l00(&object->sprites[1]);
    sprite_construct_l00(&object->sprites[2]);
    sprite_construct_l00(&object->sprites[3]);
    label_construct_l00(object->labels);
    label_construct_l00(&object->labels[1]);
    label_construct_l00(&object->labels[2]);
    label_construct_l00(&object->labels[3]);
    label_construct_l00(&object->labels[4]);
    label_construct_l00(&object->labels[5]);
    label_construct_l00(&object->labels[6]);
    label_construct_l00(&object->labels[7]);
    label_construct_l00(&object->labels[8]);
    return object;
}

extern Vec2f g_list_screen_title_pos, g_list_screen_list_pos, g_list_screen_prev_pos, g_list_screen_next_pos;
extern Vec2f g_list_screen_scale __attribute__((sda));
extern Vec2f D_001ADD00_gp __asm__("D_001ADD00__gp") __attribute__((section(".sdata")));
extern MapOverlay g_map_overlay_state;
extern int g_menu_text_id_table[];
extern char g_circle_menu_icon_data[];

/* list_screen_layout_pal, the PAL copy of list_screen_layout: the same C, where the six list widgets from
   +0x190 sit 0x58 apart instead of 0x48, and the scale pair is read directly at each call instead
   of through a stack copy. Retail reads its x through $gp and its y absolute, so x uses the
   measured GP view of the same address. */
int list_screen_layout_pal(UiListScreen *screen, int unused)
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
        label_set_text(&screen->labels[8], GetLocalizedString(index));
    else
        label_set_text(&screen->labels[8], (int)g_circle_menu_icon_data);
    return 0;
}

/* Draws the list screen: panels, prompt-style effects and the nine text widgets, when active (PAL version). */
void list_screen_draw_pal(UiListScreen *object)
{
    UiListScreen *screen = object;

    if (screen->enabled == 0)
        return;
    sprite_draw(screen->sprites);
    sprite_draw(&screen->sprites[1]);
    VU1_addGSregister(66, 68);
    VU1_addGSregister(71, 11);
    DrawMapOverlay(0, 1);
    map_page_frame_draw(0);
    sprite_draw(&screen->sprites[2]);
    sprite_draw(&screen->sprites[3]);
    label_draw(screen->labels);
    label_draw(&screen->labels[1]);
    label_draw(&screen->labels[2]);
    label_draw(&screen->labels[3]);
    label_draw(&screen->labels[4]);
    label_draw(&screen->labels[5]);
    label_draw(&screen->labels[6]);
    label_draw(&screen->labels[7]);
    label_draw(&screen->labels[8]);
}
