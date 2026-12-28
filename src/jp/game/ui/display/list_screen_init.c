#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "game/particles.h"
#include "game/text.h"

extern int *ui_use_cell(int, int);
extern void label_init_jp(void *, void *, void *);
extern void label_set_alignment(void *, int);
extern int *widget_get_colors(void *);
extern void label_set_text(void *, int);
extern int list_screen_layout_jp(void *, int);
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_widget_desc_fourth[], g_menu_hud_label_desc[];
extern char g_list_screen_hud_desc_first[], g_list_screen_hud_desc_second[], g_list_screen_hud_desc_third[];
extern char g_list_screen_hud_desc_a[], g_list_screen_hud_desc_b[], g_list_screen_hud_desc_c[], g_list_screen_hud_desc_d[], g_list_screen_hud_desc_e[];
extern UiState *g_ui[] __attribute__((sda));
extern char g_list_screen_flag_bytes[8] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern int *widget_get_colors(void *);
extern int *ui_use_cell(int, int);
extern void label_init_jp(void *, void *, void *);
extern int *widget_get_colors(void *);

/* Binds the screen to its owner: allocates the 16-byte position block, initialises the four
   76-byte and nine 72-byte widgets by name ("0".."3", "title", "missions", ...), sets their
   colours, fonts and labels, marks the "  Exit" label with glyph 0x12 and lays them out.
   The block's four zero stores are written 1, 2, 3, 0 for retail's 0, 4, 8, C order. */
void list_screen_init_jp(UiListScreen *obj, UiPool *arg)
{
    obj->pool = arg;
    obj->enabled = 1;
    if (arg) {
        int *cell = ui_use_cell(16, pool_alloc_cell(arg));
        obj->position = cell;
        cell[1] = 0;
        cell[2] = 0;
        cell[3] = 0;
        cell[0] = 0;
    }
    obj->position[0] = 256.0f;
    obj->position[1] = 198.0f;
    sprite_init(obj->sprites, g_menu_widget_desc_first, arg);
    sprite_init(&obj->sprites[1], g_menu_widget_desc_second, arg);
    sprite_init(&obj->sprites[2], g_menu_widget_desc_third, arg);
    sprite_init(&obj->sprites[3], g_menu_widget_desc_fourth, arg);
    label_init_jp(obj->labels, g_menu_hud_label_desc, arg);
    label_init_jp(&obj->labels[1], g_list_screen_hud_desc_a, arg);
    label_init_jp(&obj->labels[2], g_list_screen_hud_desc_b, arg);
    label_init_jp(&obj->labels[3], g_list_screen_hud_desc_c, arg);
    label_init_jp(&obj->labels[4], g_list_screen_hud_desc_d, arg);
    label_init_jp(&obj->labels[5], g_list_screen_hud_desc_e, arg);
    label_init_jp(&obj->labels[6], g_list_screen_hud_desc_first, arg);
    label_init_jp(&obj->labels[7], g_list_screen_hud_desc_second, arg);
    label_init_jp(&obj->labels[8], g_list_screen_hud_desc_third, arg);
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
    label_set_text(obj->labels, GetLocalizedString(TEXT_MAP));
    label_set_text(&obj->labels[1], GetLocalizedString(TEXT_VIEW_MISSIONS));
    label_set_text(&obj->labels[2], GetLocalizedString(TEXT_PLAY_MOVIE));
    label_set_text(&obj->labels[3], GetLocalizedString(TEXT_PREVIOUS_MAP));
    label_set_text(&obj->labels[4], GetLocalizedString(TEXT_NEXT_MAP));
    label_set_text(&obj->labels[5], GetLocalizedString(TEXT_TRACK_ZOOM));
    label_set_text(&obj->labels[6], GetLocalizedString(TEXT_EXIT));
    label_set_text(&obj->labels[7], obj->text);
    list_screen_layout_jp(obj, 0);
}
