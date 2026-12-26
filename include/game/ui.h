#ifndef GAME_UI_H
#define GAME_UI_H

/* The HUD and the menus. See docs/game/ui.md. */

#include "common.h"

struct Moby;
struct UiBar;
struct UiChoiceList;
struct UiHelpLogScreen;
struct UiHudParts;
struct UiIcon;
struct UiKeyframes;
struct UiLabel;
struct UiListPage;
struct UiListScreen;
struct UiOptionList;
struct UiPlanetScreen;
struct UiPool;
struct UiPopup;
struct UiPromptBar;
struct UiQuickSelectScreen;
struct UiSmallListMenu;
struct UiTabScreen;
struct UiToggleScreen;
struct UiWidget;

extern void AppendSubpixelTexturedScreenQuad(float, float y, float w, float h, int u, int v, int uw, int vh,
    unsigned long rgba, unsigned long tex);
extern void *FindIntersectingGridPrimitive(void *, float);
extern int GetIconFrame(int key, int index);
extern void PatchMobyGifs(void);
extern int SampleSurfaceHeightMap(void *height, void *normal, float, float y, float z);
extern int UpdateFourOptionMenuInput(void *menu, int pressed);
extern void bar_draw(struct UiBar *bar);
extern int choice_list_update(struct UiChoiceList *m, int pad);
extern void gauge_popup_show(int mode, int first, int second, float amount);
extern int help_copy_record_at_depth(void *dst, int index, int depth);
extern int help_log_screen_update(struct UiHelpLogScreen *object, int flags);
extern void help_show_message_for_id(int help_id);
extern int help_store_id_in_slot_list(int help_id);
extern void help_unlock_entry(int help_id);
extern void *hud_alloc_mem(int, int, void *, int);
extern int hud_close_element_by_key(int key);
extern void hud_draw_object_markers(void);
extern void hud_draw_sprite(int texture, int, int y, int width, int height, int alpha);
extern void hud_draw_sprite_gradient(int texture, int, int y, int width, int height, void *colors);
extern int hud_is_open_done(void);
extern void hud_meter_show(int value);
extern void hud_queue_hint_message(int key, int value);
extern int hud_set_slot_contents(int, int, void *, void *, void *, int, int);
extern void hud_start_overlay(int icon_id, int result_code, float fade);
extern void hud_update_record_handlers(void);
extern int hud_update_record_timers(int run_handlers);
extern void hud_update_subobject_primary(int hud);
extern void icon_draw(struct UiIcon *widget);
extern void icon_set(struct UiIcon *obj, int, int y);
extern int keyframes_set_running(struct UiKeyframes *fade, int new_value);
extern void keyframes_set_speed(struct UiKeyframes *fade, float speed);
extern void keyframes_start(struct UiKeyframes *fade, int direction);
extern void *label_construct(struct UiLabel *obj);
extern void label_init(void *, void *, void *);
extern void label_set_alignment(struct UiLabel *obj, unsigned int value);
extern void label_set_text(struct UiLabel *obj, unsigned int value);
extern int list_page_update(struct UiListPage *object, int flags);
extern int list_screen_layout(struct UiListScreen *screen, int);
extern void map_convert_world_to_map_position(float world_x, float world_y, void *out_map_x, void *out_map_y,
    int requested_map);
extern int map_screen_update_layout(void *self, int);
extern void mem_fill_scratch_area(void);
extern void mem_restore_scratch_area(void);
extern void mem_save_scratch_area(void);
extern void menu_clear_counter(void);
extern int menu_count_chain_entries_after_head(int index);
extern void menu_draw_scroll_arrows_and_frame(void);
extern void menu_draw_text_highlight_frame(int, int);
extern int menu_get_counter(void);
extern int menu_get_mode(void);
extern int menu_get_setting_value(void);
extern void menu_init_panel_layout(void *panel);
extern int menu_list_active_entries(void *ids, void *mask, void *values, int names);
extern void menu_restore_saved_screen_image(int from_end);
extern void *menu_return_object_unchanged(struct UiHudParts *object);
extern int menu_seek_chain_entry(int slot, int n);
extern int menu_send_request(int, void *);
extern void menu_set_pause_scale_inverse(float value);
extern void menu_set_size_limits(int first, int second);
extern void menu_set_state_word_three(void);
extern void menu_start_action(int args);
extern void *menu_stream_chunk_claim_free(int mode);
extern int menu_stream_chunk_get_size(int key);
extern void menu_stream_chunk_table_init(int);
extern int menu_update_entry_states(void);
extern void mpeg_set_debug_value(int value);
extern void mpeg_start_decoder_dma(void);
extern int option_list_get_selected(void *menu);
extern void option_list_init(struct UiOptionList *menu, struct UiPool *items);
extern void option_list_set_position(struct UiOptionList *menu, float pos_x, float pos_y);
extern void option_list_set_row_places(struct UiOptionList *menu, int first, int second);
extern void option_list_set_rows(void *menu, void *entries);
extern void *option_list_update(struct UiOptionList *menu, int buttons);
extern int planet_screen_update(struct UiPlanetScreen *object, int flags);
extern void popup_set_row(struct UiPopup *popup, int row);
extern int progressive_scan_screen_update(struct UiToggleScreen *object, int mask);
extern int prompt_bar_construct(void *);
extern void prompt_bar_draw(struct UiPromptBar *object);
extern void prompt_bar_init(struct UiPromptBar *object, struct UiPool *owner, void *list);
extern void prompt_bar_set_position(void *position, float, float y);
extern void prompt_bar_set_spacing(struct UiPromptBar *bar, float spacing);
extern void prompt_bar_set_text_offsets(struct UiPromptBar *bar, float text_aX, float text_aY, float text_bX,
    float text_bY, float text_cX, float text_cY);
extern void prompt_bar_set_texts(struct UiPromptBar *object, unsigned int text_a, unsigned int text_b,
    unsigned int text_c);
extern void prompt_bar_set_texts_enabled(void *bar, int enabled);
extern void prompt_bar_update(struct UiPromptBar *object);
extern int quick_select_screen_update(struct UiQuickSelectScreen *self, int buttons);
extern void resident_msg_box_init_localized(int first, int second, int third);
extern void resident_msg_box_init_short_alt(int first, int second);
extern void shop_choose_item_colors(int item, void *first, void *second, void *value);
extern int shop_get_entry_for_state(int check);
extern void shop_set_message_text(void *text);
extern void shop_trigger_current_state_effect(void *, void *);
extern int small_list_menu_get_selected(void *object);
extern int small_list_menu_set_selected(struct UiSmallListMenu *object, int);
extern void *tab_screen_get_selected_entry(struct UiTabScreen *self);
extern void *tab_screen_get_selected_value(struct UiTabScreen *self);
extern void tab_screen_set_tables(struct UiTabScreen *self, int first, int second, int third);
extern void tab_screen_switch_tab(struct UiTabScreen *self, int idx);
extern void *tv_screen_find_nearest(float, float y, float z);
extern void *ui_use_cell(int, int);
extern void update_moby_animation_state(struct Moby *moby);
extern int widescreen_screen_update(struct UiToggleScreen *object, int mask);
extern void *widget_construct(void *widget);
extern void widget_destroy(struct UiWidget *widget, int flags);
extern void *widget_get_colors(struct UiWidget *widget);
extern void *widget_get_position(struct UiWidget *widget);
extern void *widget_get_scale(struct UiWidget *widget);
extern void widget_set_position(struct UiWidget *widget, float, float y, float z, float w);
extern void widget_set_scale(struct UiWidget *widget, float, float y, float z, float w);
extern void widget_set_visible(struct UiWidget *widget, int is_visible);

#endif /* GAME_UI_H */
