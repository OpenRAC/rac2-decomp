#include "common.h"
#include "structs/ui.h"

extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void sprite_init(void *, void *, void *);
extern void label_init(void *, void *, void *);
extern void icon_init(void *, void *, void *);
extern void label_set_alignment(void *, int);
extern void label_set_text(void *, int);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern void widget_set_scale(void *, float, float, float, float);
extern void icon_set(void *, int, int);
extern char *GetLocalizedString(int);
extern int map_screen_update_layout(char *, int);
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_widget_desc_fourth[];
extern char g_menu_hud_desc_title[], g_menu_hud_desc_body[], g_menu_hud_desc_label[], g_map_screen_derived_desc_left[], g_map_screen_derived_desc_right[];
extern UiState *g_ui;

/* Constructor of an on-screen map object: stores the owner, allocates the 16-byte anchor (255, 207)
   at +0x1C8, then names and tints three sprites ("0", "1", "2" at +0x0, +0x4C, +0x98), three more
   named "3" (+0xE4, +0x130, +0x17C), three texts (Title +0x1D8, Exit +0x268, Sel +0x220) and two
   map sprites (MapSpr +0x2B0, MapPlanetSpr +0x2EC), sets their strings and places them with
   func_0033B540. The three sprite loops keep their own counters (i, j, k): sharing one counter
   keeps the loop-invariant high half of the "3" name out of a register. */
void map_screen_init(UiMapScreen *self, UiPool *owner)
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
    (self->position)[0] = 255.0f;
    (self->position)[1] = 207.0f;
    sprite_init(&self->back, g_menu_widget_desc_first, owner);
    sprite_init(&self->inner, g_menu_widget_desc_second, owner);
    sprite_init(&self->frame, g_menu_widget_desc_third, owner);
    for (i = 0; i < 3; i++)
        sprite_init(&self->marks[i], g_menu_widget_desc_fourth, owner);
    label_init(&self->title, g_menu_hud_desc_title, owner);
    label_init(&self->right_hint, g_menu_hud_desc_body, owner);
    label_init(&self->left_hint, g_menu_hud_desc_label, owner);
    label_set_alignment(&self->right_hint, 0);
    label_set_alignment(&self->left_hint, 0);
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
    widget_set_scale(&self->map, 302.0f, 194.0f, 0.0f, 0.0f);
    widget_set_scale(&self->arrow, 32.0f, 32.0f, 0.0f, 0.0f);
    self->unk_1D0 = 0;
    label_set_text(&self->title, GetLocalizedString(0x2D60));
    label_set_text(&self->right_hint, GetLocalizedString(0x2D4F));
    label_set_text(&self->left_hint, GetLocalizedString(0x2D75));
    map_screen_update_layout(self, 0);
}

extern void widget_set_position(char *, float, float, float, float);
extern float *widget_get_position(char *);
extern float g_map_screen_offset_x_first __attribute__((sda));
extern float g_map_screen_offset_y_first;
extern float g_map_screen_offset_x_second;
extern float g_map_screen_offset_y_second;
extern float g_map_screen_offset_x_third;
extern float g_map_screen_offset_y_third;
extern float g_map_screen_offset_x_fourth __attribute__((sda));
extern float g_map_screen_offset_y_fourth;
extern float g_map_screen_offset_x_fifth __attribute__((sda));
extern float g_map_screen_offset_y_fifth;
extern float g_map_screen_offset_x_sixth __attribute__((sda));
extern float g_map_screen_offset_y_sixth;
extern float g_map_screen_offset_x_seventh __attribute__((sda));
extern float g_map_screen_offset_y_seventh;
extern char g_map_overlay_state[];

typedef struct { int first, second, third; float scale; } Entry;
extern Entry g_map_spot_table[];

/* Places the sprites of the object built by func_0033B170 around the anchor at +0x1C8 and returns
   0. While the word at D_001C4FA0 + 0x230 is below 0x15, the offset of the sprites at +0xE4 and
   +0x130 (horizontal, 5 at most per call) and of the one at +0x17C (vertical, 3 at most) is eased
   toward a cell of the 16-byte table D_00265140. g and g2 are two loads of the same base: the
   second branch rebuilds the address, as retail does. The second argument is not read. */
int map_screen_update_layout(char *self, int unused)
{
    float dx, dy;
    float *anchor;
    char *game;

    anchor = ((UiMapScreen *)self)->position;
    widget_set_position(self, anchor[0], anchor[1], 0.0f, 0.0f);
    anchor = ((UiMapScreen *)self)->position;
    widget_set_position(&((UiMapScreen *)self)->inner, anchor[0], anchor[1], 0.0f, 0.0f);
    anchor = ((UiMapScreen *)self)->position;
    widget_set_position(&((UiMapScreen *)self)->frame, anchor[0], anchor[1], 0.0f, 0.0f);
    dx = dy = 0.0f;
    game = g_map_overlay_state;
    if (*(int *)(game + 0x230) < 0x15) {
        float step;

        dx = widget_get_position(&((UiMapScreen *)self)->marks[0])[0] - (g_map_screen_offset_x_first + (((UiMapScreen *)self)->position)[0]);
        if (widget_get_position(&((UiMapScreen *)self)->marks[0])[0] == 0.0f) {
            dx = 56.0f;
        } else {
            step = (float)g_map_spot_table[*(int *)(game + 0x230)].first + g_map_spot_table[*(int *)(game + 0x230)].scale * 0.5f - dx;
            if (step > 5.0f)
                step = 5.0f;
            else if (step < -5.0f)
                step = -5.0f;
            dx += step;
        }
        dy = widget_get_position(&((UiMapScreen *)self)->marks[2])[1] - (g_map_screen_offset_y_third + (((UiMapScreen *)self)->position)[1]);
        if (widget_get_position(&((UiMapScreen *)self)->marks[2])[1] == 0.0f) {
            dy = -50.0f;
        } else {
            char *game2 = g_map_overlay_state;
            step = (float)g_map_spot_table[*(int *)(game2 + 0x230)].second + g_map_spot_table[*(int *)(game2 + 0x230)].scale * 0.5f - dy;
            if (step > 3.0f)
                step = 3.0f;
            else if (step < -3.0f)
                step = -3.0f;
            dy += step;
        }
    }
    anchor = ((UiMapScreen *)self)->position;
    widget_set_position(&((UiMapScreen *)self)->marks[0], g_map_screen_offset_x_first + anchor[0] + dx, g_map_screen_offset_y_first + anchor[1], 0.0f, 0.0f);
    anchor = ((UiMapScreen *)self)->position;
    widget_set_position(&((UiMapScreen *)self)->marks[1], g_map_screen_offset_x_second + anchor[0] + dx, g_map_screen_offset_y_second + anchor[1], 0.0f, 0.0f);
    widget_set_position(&((UiMapScreen *)self)->marks[2], g_map_screen_offset_x_third + (((UiMapScreen *)self)->position)[0], g_map_screen_offset_y_third + (((UiMapScreen *)self)->position)[1] + dy, 0.0f, 0.0f);
    anchor = ((UiMapScreen *)self)->position;
    widget_set_position(&((UiMapScreen *)self)->title, g_map_screen_offset_x_fourth + anchor[0], g_map_screen_offset_y_fourth + anchor[1], 0.0f, 0.0f);
    anchor = ((UiMapScreen *)self)->position;
    widget_set_position(&((UiMapScreen *)self)->left_hint, g_map_screen_offset_x_fifth + anchor[0], g_map_screen_offset_y_fifth + anchor[1], 0.0f, 0.0f);
    anchor = ((UiMapScreen *)self)->position;
    widget_set_position(&((UiMapScreen *)self)->right_hint, g_map_screen_offset_x_sixth + anchor[0], g_map_screen_offset_y_sixth + anchor[1], 0.0f, 0.0f);
    anchor = ((UiMapScreen *)self)->position;
    widget_set_position(&((UiMapScreen *)self)->map, g_map_screen_offset_x_seventh + anchor[0], g_map_screen_offset_y_seventh + anchor[1], 0.0f, 0.0f);
    return 0;
}
