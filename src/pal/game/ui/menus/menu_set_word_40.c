#include "common.h"
#include "structs/ui_pal.h"

extern int label_get_width(void *);

extern long long func_0027C878_2(int);

extern void FontPrintScaled(float, float, float, int, int, int, int, int);





extern void g_assert_fail(char *assertion, int line, char *file);

extern char g_str_pool_cell_file[];

extern char g_str_pool_init_message[];


extern char D_L00_001ADDD8_1[];

extern char g_str_pool_alloc_message[];

extern void D_00115E38_1(char *a0, int a1, char *a2);

extern int text_measure_width_first_set(char *, int);

extern char *func_00115AC0_1(void *, int, int);

extern void func_00337E98_1(void *, int, int, float, float);

extern int text_measure_width_small(unsigned char *text, int length); /* text width */

/* Text box laid out by func_00337C10/func_00337E30: text at +0xA8, its line table at +0x1D8. */

extern int sprintf(char *, char *, ...); /* formats into a buffer */
extern char g_str_framed_box_fmt_single_spaced[], g_str_framed_box_fmt_double_spaced[], g_str_framed_box_fmt_single_plain[], g_str_framed_box_fmt_double_plain[];
extern char g_str_framed_box_fmt_single_short[], g_str_framed_box_fmt_double_short[], g_str_string_format[];
extern int g_screen_width[] __attribute__((sda)); /* screen size: [1] = height */
extern void text_draw_window_small(unsigned short *layout, unsigned long style, unsigned char *text, int length);
extern void text_draw_window_medium(unsigned short *layout, unsigned long style, unsigned char *text, int length);
extern void text_draw_window_large(unsigned short *layout, unsigned long style, unsigned char *text, int length);
extern void gfx_draw_rounded_box(int top, int bottom, int left, int right, int alpha, int color);
extern void text_box_draw_frame(char *, unsigned int, unsigned int, float, float, float, float);

/* Complete boot bodies from liolu PRs #72 and #75; refreshed in one combined batch. */
void menu_set_word_40_pal(UiBar *a0, s32 a1) { a0->max = a1; }

extern void *data_relocate_header_and_pack_rows(void *);

extern int g_selected_item_material __attribute__((sda));





extern void *sprite_construct(void *);

extern int *widget_get_colors(void *);
extern void widget_set_visible(void *, int);
extern void sprite_init(void *, void *, void *);
extern void sprite_set_image(void *, int, int);
extern void sprite_set_frame(void *, float);
extern void *memset(void *, int, unsigned int); /* memset */
extern char g_str_text_bracket_name[]; /* "aTxBrack" */
extern char g_str_text_top_name[]; /* "aTxTop" */
extern UiState *g_ui[] __attribute__((sda));



/* Partial view of the shared screen/render state (see src/game/gameplay/path_apply_move_step.c). */
typedef struct {
    char pad[0xB0];
    float fB0;
} ViewState;
extern ViewState g_view_params;
extern void UpdateViewContext(void);
extern int widget_get_id(void);
extern void gfx_draw_scaled_object_two_axes(int, float, float, unsigned int, float, float, float);

extern char *GetLocalizedString(int);

extern int sprintf(char *, char *, ...);