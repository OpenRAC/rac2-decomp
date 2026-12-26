#ifndef GAME_TEXT_H
#define GAME_TEXT_H

/* Fonts, texts and subtitles. */

#include "common.h"

struct UiBar;
struct UiLabel;
struct UiPool;
struct UiWidget;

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

#endif /* GAME_TEXT_H */
