#ifndef GAME_UI_H
#define GAME_UI_H

/* The HUD and the menus. See docs/game/ui.md. */

#include "common.h"

struct Moby;
struct UiIcon;
struct UiKeyframes;
struct UiLabel;
struct UiOptionList;
struct UiPool;
struct UiPromptBar;
struct UiWidget;

extern int GetIconFrame(int key, int index);
extern void PatchMobyGifs(void);
extern void gauge_popup_show(int mode, int first, int second, float amount);
extern int help_copy_record_at_depth(void *dst, int index, int depth);
extern void help_unlock_entry(int help_id);
extern int hud_close_element_by_key(int key);
extern void hud_draw_sprite(int texture, int, int y, int width, int height, int alpha);
extern void hud_draw_sprite_gradient(int texture, int, int y, int width, int height, void *colors);
extern void hud_queue_hint_message(int key, int value);
extern int hud_set_slot_contents(int, int, void *, void *, void *, int, int);
extern void hud_start_overlay(int icon_id, int result_code, float fade);
extern void icon_draw(struct UiIcon *widget);
extern void icon_set(struct UiIcon *obj, int, int y);
extern void keyframes_start(struct UiKeyframes *fade, int direction);
extern void *label_construct(struct UiLabel *obj);
extern void label_init(void *, void *, void *);
extern void label_set_alignment(struct UiLabel *obj, unsigned int value);
extern void map_convert_world_to_map_position(float world_x, float world_y, void *out_map_x, void *out_map_y,
    int requested_map);
extern void menu_clear_counter(void);
extern void menu_draw_scroll_arrows_and_frame(void);
extern void menu_draw_text_highlight_frame(int, int);
extern int menu_get_counter(void);
extern int menu_get_mode(void);
extern void menu_init_panel_layout(void *panel);
extern int menu_list_active_entries(void *ids, void *mask, void *values, int names);
extern void menu_restore_saved_screen_image(int from_end);
extern int menu_seek_chain_entry(int slot, int n);
extern int menu_send_request(int, void *);
extern void menu_start_action(int args);
extern int menu_update_entry_states(void);
extern int option_list_get_selected(void *menu);
extern void option_list_init(struct UiOptionList *menu, struct UiPool *items);
extern void option_list_set_position(struct UiOptionList *menu, float pos_x, float pos_y);
extern void *option_list_update(struct UiOptionList *menu, int buttons);
extern int prompt_bar_construct(void *);
extern void prompt_bar_draw(struct UiPromptBar *object);
extern void prompt_bar_init(struct UiPromptBar *object, struct UiPool *owner, void *list);
extern void prompt_bar_set_position(void *position, float, float y);
extern void prompt_bar_set_spacing(struct UiPromptBar *bar, float spacing);
extern void prompt_bar_set_text_offsets(struct UiPromptBar *bar, float text_aX, float text_aY, float text_bX,
    float text_bY, float text_cX, float text_cY);
extern void prompt_bar_set_texts(struct UiPromptBar *object, unsigned int text_a, unsigned int text_b,
    unsigned int text_c);
extern void prompt_bar_update(struct UiPromptBar *object);
extern void resident_msg_box_init_localized(int first, int second, int third);
extern void shop_choose_item_colors(int item, void *first, void *second, void *value);
extern void shop_set_message_text(void *text);
extern void shop_trigger_current_state_effect(void *, void *);
extern void *ui_use_cell(int, int);
extern void update_moby_animation_state(struct Moby *moby);
extern void *widget_get_colors(struct UiWidget *widget);
extern void *widget_get_position(struct UiWidget *widget);
extern void *widget_get_scale(struct UiWidget *widget);
extern void widget_set_position(struct UiWidget *widget, float, float y, float z, float w);
extern void widget_set_scale(struct UiWidget *widget, float, float y, float z, float w);
extern void widget_set_visible(struct UiWidget *widget, int is_visible);

#endif /* GAME_UI_H */
