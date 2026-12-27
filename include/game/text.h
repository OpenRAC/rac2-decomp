#ifndef GAME_TEXT_H
#define GAME_TEXT_H

/* Fonts, texts and subtitles. */

#include "common.h"

struct UiBar;
struct UiLabel;
struct UiPool;
struct UiWidget;
struct UiMissionScreen;
struct UiPopup;
struct UiTextBox;

extern void FontPrintWindow(void *window, u64 color, void *string, int max_chars, u64 font_texture, void *glyphs);
extern void FontSetWindow(void *window, int y_min, int y_max, int x_min, int x_max, int x_anchor, int y_start,
    int line_height, int flags);
extern void *GetLocalizedString(int string_id);
extern void SetBackgroundColor(int red, int green, int blue);
extern void bar_set_back_color(struct UiBar *label, int alignment);
extern void bar_set_height(struct UiWidget *widget, int y);
extern void bar_set_max(struct UiBar *meter, int max_value);
extern void bar_set_unk_38(struct UiBar *widget, int value);
extern void bar_set_value(struct UiBar *meter, int amount);
extern void font_queue_vu_state(void);
extern void *image_table_find(void *table, int id);
extern void label_draw(struct UiLabel *label);
extern void level_clear_object_records(void);
extern void *level_get_object_list(void);
extern void level_store_pair_with_increment(int first, int second);
extern int measure_text_width(void *text, int length, void *glyphs);
extern void *pool_alloc_cell(struct UiPool *pool);
extern void pool_free_cell(int, int);
extern int strcmp(void *, void *);
extern void *strcpy(void *, void *);
extern int strlen(void *);
extern void subtitle_clear_state(void);
extern int subtitle_request_voice_line(int key, int selection);
extern int text_draw_centered_large(int, int y, u64 style, void *text, int length);
extern int text_draw_centered_medium(int, int y, u64 style, void *text, int length);
extern int text_draw_centered_small(int, int y, u64 style, void *text, int length);
extern void text_draw_coloured(int, int y, unsigned long colour, void *text, int length);
extern void text_draw_line(int, int y, u64 color, void *text, int character_limit, u64 texture, void *metrics);
extern void text_draw_medium(int, int y, u64 style, void *text, int length);
extern void text_draw_right_aligned_medium(int, int y, u64 style, void *text, int length);
extern void text_draw_right_aligned_small(int, int y, u64 style, void *text, int length);
extern void text_draw_small(int, int y, u64 style, void *text, int length);
extern void text_draw_window_large(void *layout, u64 style, void *text, int length);
extern void text_draw_window_medium(void *layout, u64 style, void *text, int length);
extern void text_draw_window_small(void *layout, u64 style, void *text, int length);
extern void *text_format_location_name(void *buf, int kind);
extern void text_format_number_with_separators(void *dst, int value);
extern int text_measure_width_medium(void *text, int length);
extern void text_print_localized_formatted(int, int, int);
extern int text_print_wrapped_default(int, int y, int width, int height, unsigned long long color, void *text,
    int count);
extern int text_sum_subtitle_lengths(void);
extern void ComputeRegionThresholdRatio(u32 *pixels, int index);
extern void FontPrintCenterScaled(int x, int y, u64 color, u8 *text, int length, float scale);
extern void InitSlotFlagsFromEquipment(void);
extern void LayoutTextBoxLines(struct UiTextBox *box, int unused, int duration, float x, float y);
extern void clear_large_picture(int useAlt);
extern int game_lookup_table_value_by_key(int key);
extern void gfx_query_display_buffer(void);
extern void gfx_run_screen_effect_setup(void);
extern void gfx_setup_screen_copy_draw_state(int width, int height, int use_saved, float scale);
extern void gfx_update_display_mode_from_screen_type(void);
extern float hero_get_clamped_stat(void);
extern int hero_get_state_value_c(void);
extern void image_table_relocate(char *table);
extern void level_set_object_state_field(int objectId, int value);
extern void *mission_screen_construct(struct UiMissionScreen *screen);
extern void msg_box_init_localized(struct UiTextBox *object, int text_id, int value, int count);
extern void pool_init_cells(struct UiPool *pool, unsigned int cellSize, int memory, int capacity);
extern char *popup_construct(struct UiPopup *screen);
extern int save_test_flag_bit_2(int key, int bit);
extern void shop_clear_preview(void);
extern void shop_mark_bought_special_items_owned(void);
extern void slot_add_value_clamped(int index, int step);
extern void slot_subtract_value_clamped(int index, int step);
extern void stub_no_op(void);
extern void text_box_draw_frame(char *obj, unsigned int alpha, unsigned int color, float top, float bottom,
    float left, float right);
extern void text_clear_font_queue_buffer(void);
extern void text_draw_fading_line(int item, float progress);
extern void text_draw_framed_box(struct UiTextBox *object, short *box, int style, char *text, int mode, int center,
    int length, int single, char *first, char *second, int third);
extern void text_draw_scrolling_help(void);
extern int text_measure_width_large(unsigned char *text, int count);
extern int text_measure_width_small(unsigned char *text, int count);
extern void text_panel_draw(struct UiTextBox *panel);
extern void *text_panel_shutdown(struct UiTextBox *panel);
extern void text_panel_update_fade(struct UiTextBox *object);
extern void ui_nop_d(struct UiTextBox *object);
extern void *ui_return_self(void *self);

#endif /* GAME_TEXT_H */
