#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/particles.h"
#include "game/text.h"

extern int *ui_use_cell(int, int);
extern void label_init_kr(void *, void *, void *);
extern void label_set_alignment(void *, int);
extern void label_set_text(void *, int);
extern int *widget_get_colors(void *);
extern void widget_set_scale(void *, float, float, float, float);
extern void icon_set(void *, int, int);
extern int map_screen_update_layout_kr(char *, int);
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_widget_desc_fourth[];
extern char g_menu_hud_desc_title[], g_menu_hud_desc_body[], g_menu_hud_desc_label[], g_map_screen_derived_desc_left[], g_map_screen_derived_desc_right[];
extern UiState *g_ui;

/* Constructor of an on-screen map object: stores the owner, allocates the 16-byte anchor (255, 207)
   at +0x1C8, then names and tints three sprites ("0", "1", "2" at +0x0, +0x4C, +0x98), three more
   named "3" (+0xE4, +0x130, +0x17C), three texts (Title +0x1D8, Exit +0x268, Sel +0x220) and two
   map sprites (MapSpr +0x2B0, MapPlanetSpr +0x2EC), sets their strings and places them with
   map_screen_update_layout_kr. The three sprite loops keep their own counters (i, j, k): sharing one counter
   keeps the loop-invariant high half of the "3" name out of a register. */
/* Shrinks the text of a label until it is not wider than max_width. */
static inline void label_set_fit(UiLabel *label, int max_width, float full_scale)
{
    label->fits = 1;
    label->max_width = max_width;
    label->full_scale = full_scale;
}

void map_screen_init_kr(UiMapScreen *self, UiPool *owner)
{
    int i, j, k;

    self->pool = owner;
    if (owner) {
        int *allocation = ui_use_cell(16, pool_alloc_cell(owner));
        self->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    self->enabled = 1;
    self->position[0] = 255.0f;
    self->position[1] = 207.0f;
    sprite_init(&self->back, g_menu_widget_desc_first, owner);
    sprite_init(&self->inner, g_menu_widget_desc_second, owner);
    sprite_init(&self->frame, g_menu_widget_desc_third, owner);
    for (i = 0; i < 3; i++)
        sprite_init(&self->marks[i], g_menu_widget_desc_fourth, owner);
    label_init_kr(&self->title, g_menu_hud_desc_title, owner);
    label_init_kr(&self->right_hint, g_menu_hud_desc_body, owner);
    label_init_kr(&self->left_hint, g_menu_hud_desc_label, owner);
    label_set_alignment(&self->right_hint, 0);
    label_set_alignment(&self->left_hint, 0);
    label_set_fit(&self->right_hint, 80, 0.8f);
    icon_init(&self->map, g_map_screen_derived_desc_left, owner);
    icon_init(&self->arrow, g_map_screen_derived_desc_right, owner);
    *widget_get_colors(&self->back) = 0x60442D00;
    *widget_get_colors(&self->inner) = 0x60241700;
    *widget_get_colors(&self->frame) = 0x55F0C070;
    for (j = 0; j < 3; j++)
        *widget_get_colors(&self->marks[j]) = 0x80FFDE8D;
    *widget_get_colors(&self->map) = 0x70A0C0C0;
    *widget_get_colors(&self->title) = 0x80F0F0F0;
    *widget_get_colors(&self->right_hint) = 0x80F0F0F0;
    *widget_get_colors(&self->left_hint) = 0x80F0F0F0;
    sprite_set_image(&self->back, g_ui->images, 0x87);
    sprite_set_image(&self->inner, g_ui->images, 0x88);
    sprite_set_image(&self->frame, g_ui->images, 0x89);
    for (k = 0; k < 3; k++)
        sprite_set_image(&self->marks[k], g_ui->images, 0x8A);
    widget_set_scale(&self->marks[1], 1.0f, -1.0f, 0.0f, 0.0f);
    icon_set(&self->map, 0xE99A, 10);
    widget_set_scale(&self->map, 240.0f, 194.0f, 0.0f, 0.0f);
    widget_set_scale(&self->arrow, 32.0f, 32.0f, 0.0f, 0.0f);
    self->unk_1D0 = 0;
    label_set_text(&self->title, GetLocalizedString(TEXT_GALACTIC_MAP));
    label_set_text(&self->right_hint, GetLocalizedString(TEXT_EXIT));
    label_set_text(&self->left_hint, GetLocalizedString(TEXT_SELECT));
    map_screen_update_layout_kr(self, 0);
}
