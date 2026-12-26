#include "common.h"
#include "structs/ui_us2.h"

extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void sprite_init(void *, void *, void *);
extern void label_init(void *, void *, void *);
extern void label_set_alignment(void *, int);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, int);
extern int list_screen_layout(void *, int);
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_widget_desc_fourth[], g_menu_hud_label_desc[];
extern char g_list_screen_hud_desc_first[], g_list_screen_hud_desc_second[], g_list_screen_hud_desc_third[];
extern char g_list_screen_hud_desc_a[], g_list_screen_hud_desc_b[], g_list_screen_hud_desc_c[], g_list_screen_hud_desc_d[], g_list_screen_hud_desc_e[];
extern UiState *g_ui[] __attribute__((sda));
extern char g_list_screen_flag_bytes[8] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern int *widget_get_colors(void *);
extern char *GetLocalizedString(int);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void sprite_init(void *, void *, void *);
extern void label_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);

/* Binds the screen to its owner: allocates the 16-byte position block, initialises the four
   76-byte and nine 72-byte widgets by name ("0".."3", "title", "missions", ...), sets their
   colours, fonts and labels, marks the "  Exit" label with glyph 0x12 and lays them out.
   The block's four zero stores are written 1, 2, 3, 0 for retail's 0, 4, 8, C order. */
void list_screen_init_us2(UiListScreen *obj, UiPool *arg)
{
    obj->pool = arg;
    obj->enabled = 1;
    if (arg) {
        int *p = ui_use_cell(16, pool_alloc_cell(arg));
        obj->position = p;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[0] = 0;
    }
    (obj->position)[0] = 256.0f;
    (obj->position)[1] = 198.0f;
    sprite_init(obj->sprites, g_menu_widget_desc_first, arg);
    sprite_init(&obj->sprites[1], g_menu_widget_desc_second, arg);
    sprite_init(&obj->sprites[2], g_menu_widget_desc_third, arg);
    sprite_init(&obj->sprites[3], g_menu_widget_desc_fourth, arg);
    label_init(obj->labels, g_menu_hud_label_desc, arg);
    label_init(&obj->labels[1], g_list_screen_hud_desc_a, arg);
    label_init(&obj->labels[2], g_list_screen_hud_desc_b, arg);
    label_init(&obj->labels[3], g_list_screen_hud_desc_c, arg);
    label_init(&obj->labels[4], g_list_screen_hud_desc_d, arg);
    label_init(&obj->labels[5], g_list_screen_hud_desc_e, arg);
    label_init(&obj->labels[6], g_list_screen_hud_desc_first, arg);
    label_init(&obj->labels[7], g_list_screen_hud_desc_second, arg);
    label_init(&obj->labels[8], g_list_screen_hud_desc_third, arg);
    label_set_alignment(&obj->labels[1], 0);
    label_set_alignment(&obj->labels[2], 0);
    label_set_alignment(&obj->labels[3], 0);
    label_set_alignment(&obj->labels[4], 0);
    label_set_alignment(&obj->labels[5], 0);
    label_set_alignment(&obj->labels[6], 0);
    label_set_alignment(&obj->labels[7], 0);
    label_set_alignment(&obj->labels[8], 2);
    *widget_get_colors(obj->sprites) = 0x60442D00;
    *widget_get_colors(&obj->sprites[1]) = 0x60241700;
    *widget_get_colors(&obj->sprites[2]) = 0x55F0C070;
    *widget_get_colors(&obj->sprites[3]) = 0x55F0C070;
    *widget_get_colors(obj->labels) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[1]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[2]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[3]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[4]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[5]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[6]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[7]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[8]) = 0x80F0F0F0;
    sprite_set_image(obj->sprites, g_ui[0]->images, 0x5F);
    sprite_set_image(&obj->sprites[1], g_ui[0]->images, 0x60);
    sprite_set_image(&obj->sprites[2], g_ui[0]->images, 0x61);
    sprite_set_image(&obj->sprites[3], g_ui[0]->images, 0x62);
    g_list_screen_flag_bytes[0] = 0x12;
    label_set_text(obj->labels, GetLocalizedString(0x2BFB));
    label_set_text(&obj->labels[1], GetLocalizedString(0x2BF3));
    label_set_text(&obj->labels[2], GetLocalizedString(0x3129));
    label_set_text(&obj->labels[3], GetLocalizedString(0x2BFF));
    label_set_text(&obj->labels[4], GetLocalizedString(0x2C00));
    label_set_text(&obj->labels[5], GetLocalizedString(0x2C01));
    label_set_text(&obj->labels[6], GetLocalizedString(0x2BE5));
    label_set_text(&obj->labels[7], obj->text);
    list_screen_layout(obj, 0);
}
