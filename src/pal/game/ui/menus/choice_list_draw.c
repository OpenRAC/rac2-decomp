#include "common.h"
#include "game/ui.h"
#include "game/moby.h"
/* choice_list_draw_pal, the PAL copy of choice_list_draw: the same C, where the menu fields move to 0x4A4, the rows are 88 bytes and the colour call is math_ping_pong_blend_values_pal. */

extern int math_ping_pong_blend_values_pal(int, int, int, int, int);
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
    int show_special;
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
    int extra[4];
} ListSlot;

extern int g_hud_mode;

/* label_y, the HUD label idiom (the shared definition in src/levels/15_gorn/gorn_hud_draw_sprites.c, its
   mode word the boot's g_hud_mode). Its tests do not change the result: flow deletes their stores
   and jump2 their jumps, but only after allocation and both scheduling passes, which see the block
   they end. Here it rounds the list row spacing. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
    void *copy;

    if (mode == active)
        scaled = scale;
    if (handle != 0)
        scaled = scale;
    copy = handle;
    if (copy != 0)
        scaled = half;
    return result;
}

/* Draws the list menu's background and its rows centered vertically on screen, highlighting the selected row. (PAL) */
void choice_list_draw_pal(char *rawMenu)
{
    int color = math_ping_pong_blend_values_pal(0x20FFFEED, 0x70FFFEED, 20, 0, 0);
    int startY, i, spacing, halfHeight, rowCount;
    float half, spacingF;
    ListMenu *menu = (ListMenu *)rawMenu;

    if (menu->enabled) {
        sprite_draw(rawMenu);
        sprite_draw(rawMenu + 0x130);
        sprite_draw(rawMenu + 0x4C);
        sprite_draw(rawMenu + 0x98);
        sprite_draw(rawMenu + 0xE4);
        rowCount = menu->count;
        half = (float)rowCount * 0.5f;
        spacing = label_y(rawMenu, g_list_menu_label_y, g_hud_scale[0], 0.5f, 1);
        spacingF = (float)spacing;
        halfHeight = g_screen_height[0] >> 1;
        startY = (int)((float)halfHeight - spacingF * half);
        for (i = 0; i < menu->count; i++) {
            ListRect *rect;
            char *slot;
            ListVtable *vtable;
            int rowColor;

            if (i == 7 && !menu->show_special)
                continue;
            rect = (ListRect *)((float *)widget_get_position(rawMenu + 0x17C));
            rect->x = g_centered_rows_rect_x_offset + menu->origin->x;
            rect->y = (g_centered_rows_rect_y_base[0] + (float)i * g_centered_rows_rect_y_step) + (float)startY;
            rowColor = i == menu->selected ? color : 0x55F0C070;
            *((int *)widget_get_colors(rawMenu + 0x1C8)) = rowColor;
            sprite_draw(rawMenu + 0x17C);
            rect = (ListRect *)((float *)widget_get_position(rawMenu + 0x1C8));
            rect->x = g_centered_rows_rect_x_offset + menu->origin->x;
            rect->y = (g_centered_rows_rect_y_base[0] + (float)i * g_centered_rows_rect_y_step) + (float)startY;
            sprite_draw(rawMenu + 0x1C8);
            slot = (char *)&((ListSlot *)(rawMenu + 0x218))[i];
            rect = (ListRect *)((float *)widget_get_position(slot));
            rect->x = g_centered_rows_alt_x_offset + menu->origin->x;
            rect->y = (g_centered_rows_alt_y_base[0] + (float)i * g_centered_rows_alt_y_step) + (float)startY;
            vtable = *(ListVtable **)((char *)rawMenu + i * 88 + 0x248);
            spacing = vtable->offset;
            vtable->call(slot + spacing);
        }
    }
}
