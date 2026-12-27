#include "common.h"
#include "hud_scale.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/moby.h"
#include "structs/ui.h"

/* choice_list_draw_us2, the v2.00 copy of choice_list_draw
   (src/game/gameplay/item_grid_build_descriptor_second_mode.c): the same C, where the menu's fields lie 0x70
   bytes further in and each label slot is 88 bytes, not 72. choice_list_draw draws the list menu's rows
   centred on the screen. Standalone declarations, the boot's addresses. */

extern float g_list_menu_label_y __attribute__((sda));
extern float g_hud_scale[] MACRO_ADDR;
extern int g_screen_height[] MACRO_ADDR;
extern float g_centered_rows_rect_x_offset __attribute__((sda));
extern float g_centered_rows_rect_y_base[] MACRO_ADDR;
extern float g_centered_rows_rect_y_step __attribute__((sda));
extern float g_centered_rows_alt_x_offset __attribute__((sda));
extern float g_centered_rows_alt_y_base[] MACRO_ADDR;
extern float g_centered_rows_alt_y_step __attribute__((sda));

typedef struct { float x, y, w, h; } ListRect;
typedef struct {
    char pad[0x4A4];
    ListRect *origin;
    int unknown438;
    int selected;
    int enabled;
    int count;
    int showSpecial;
} ListMenu;
typedef struct { short pad[4]; short offset; short pad2; void (*call)(char *); } ListVtable;
typedef struct {
    ListRect *position;
    ListRect *scale;
    void *parameter08;
    unsigned int *colors;
    float *visibility;
    char lifetime[0x1C];
    ListVtable *table;
    void *metrics;
    unsigned long style;
    char *text;
    int alignment;
    char reserved48[0x10];
} ListSlot;

extern int g_hud_mode;

HUD_SCALE_Y(g_hud_scale[0], g_hud_mode)

/* Draws the list menu's rows centred on the screen: the background pieces, then each row's highlight, label
   box and text, with the selected row brighter. (USA v2.00) */
void choice_list_draw_us2(UiChoiceList *rawMenu)
{
    int color = color_ping_pong(0x20FFFEED, 0x70FFFEED, 20, 0, 0);
    int startY, i, spacing, halfHeight, rowCount;
    float half, spacingF;
    ListMenu *menu = (ListMenu *)rawMenu;

    if (menu->enabled) {
        sprite_draw(rawMenu);
        sprite_draw(&rawMenu->border.base.position);
        sprite_draw(&rawMenu->frame.base.position);
        sprite_draw(&rawMenu->lines.base.position);
        sprite_draw(&rawMenu->highlight.base.position);
        rowCount = menu->count;
        half = (float)rowCount * 0.5f;
        spacingF = (float)hud_scale_y(g_list_menu_label_y);
        halfHeight = g_screen_height[0] >> 1;
        startY = (int)((float)halfHeight - spacingF * half);
        for (i = 0; i < menu->count; i++) {
            ListRect *rect;
            char *slot;
            ListVtable *vtable;
            int rowColor;

            if (i == 7 && !menu->showSpecial)
                continue;
            rect = (ListRect *)((float *)widget_get_position(&rawMenu->row_back.base.position));
            rect->x = g_centered_rows_rect_x_offset + menu->origin->x;
            rect->y = (g_centered_rows_rect_y_base[0] + (float)i * g_centered_rows_rect_y_step) + (float)startY;
            rowColor = i == menu->selected ? color : 0x55F0C070;
            *((int *)widget_get_colors(&rawMenu->row_frame.base.position)) = rowColor;
            sprite_draw(&rawMenu->row_back.base.position);
            rect = (ListRect *)((float *)widget_get_position(&rawMenu->row_frame.base.position));
            rect->x = g_centered_rows_rect_x_offset + menu->origin->x;
            rect->y = (g_centered_rows_rect_y_base[0] + (float)i * g_centered_rows_rect_y_step) + (float)startY;
            sprite_draw(&rawMenu->row_frame.base.position);
            slot = (char *)&((ListSlot *)(&rawMenu->labels[0].base.position))[i];
            rect = (ListRect *)((float *)widget_get_position(slot));
            rect->x = g_centered_rows_alt_x_offset + menu->origin->x;
            rect->y = (g_centered_rows_alt_y_base[0] + (float)i * g_centered_rows_alt_y_step) + (float)startY;
            vtable = *(ListVtable **)((char *)rawMenu + i * 88 + 0x248);
            spacing = vtable->offset;
            vtable->call(slot + spacing);
        }
    }
}
