#include "common.h"
#include "structs/ui.h"

typedef struct { float x, y; } MenuListPosition;
typedef struct { unsigned int values[4]; } MenuColourQuad;
typedef struct { int x0, x1, y0, y1; } MenuClipRectangle;


extern const int g_menu_list_visible_rows_limit __attribute__((sda));
extern int snd_play_from_global_bank(int, int, void *);

/* Moves the menu list cursor up or down when the player presses the direction buttons, scrolls smoothly, and works out which entries are on screen. */
int item_list_update(UiItemList *self, int flags)
{
    int row;
    int offset;
    int selection;
    self->backward++;
    switch (self->first_visible) {
    case 0:
        if ((flags & 0x1000) && self->selected > 0) {
            snd_play_from_global_bank(3, 0, 0);
            self->last_visible = 1;
            self->first_visible = 1;
        } else if ((flags & 0x4000) && self->selected < self->count - 1) {
            snd_play_from_global_bank(3, 0, 0);
            self->last_visible = 0;
            self->first_visible = 1;
        }
        break;
    case 1:
        self->frames = 0;
        self->first_visible = 2;
        /* Fall through to advance the first scroll step. */
    case 2:
        if (!self->last_visible) offset = self->frames - 4;
        else offset = self->frames + 4;
        self->frames = offset;
        if ((float)offset >= self->row_height || (float)offset <= -self->row_height) {
            if (!self->last_visible) selection = ++self->selected;
            else selection = --self->selected;
            self->selected = selection;
            if (selection < 0) self->selected = 0;
            if (self->selected > self->count - 1) self->selected = self->count - 1;
            self->first_visible = flags ? self->first_visible : 0;
            self->first_visible = self->selected == 0 || self->selected == self->count - 1 ? 0 : self->first_visible;
            self->frames = 0;
        }
        break;
    }
    row = self->selected;
    self->state = 0;
    if (row > 0) {
        if (0 > -g_menu_list_visible_rows_limit) do {
            row--;
            self->state--;
        } while (row > 0 && self->state > -g_menu_list_visible_rows_limit);
    }
    row = self->selected;
    self->scroll_offset = 0;
    if (row < self->count - 1) {
        while (row < self->count - 1 && self->scroll_offset < g_menu_list_visible_rows_limit) {
            row++;
            self->scroll_offset++;
        }
    }
    return 0;
}

extern void item_list_draw_fade(MenuListPosition **);
extern int item_list_get_alpha(char *, float, float, float, float, int);
extern unsigned char g_item_slot_to_record[], g_weapon_table[];
extern MenuColourQuad g_menu_list_normal_colour, g_menu_list_alternate_colour;
extern float g_menu_list_highlight_float __attribute__((sda));
extern int g_menu_list_highlight_int __attribute__((sda));
extern int g_menu_list_initialized __attribute__((sda));
extern MenuClipRectangle g_menu_clip_rect MACRO_ADDR;
extern MenuClipRectangle menuClipGP SDATA(D_001B23B0);
extern int g_screen_width MACRO_ADDR, g_screen_height MACRO_ADDR;
extern int screenWidthGP SDATA(D_001A7340);
extern void gfx_set_scissor_clamped(int, int, int, int);
extern int GetIconFrame(int, int);
extern void hud_draw_sprite_gradient(int, int, int, int, int, int *);

/* Draws the visible entries of a menu list with their icons, fading them out toward the top and bottom edges. */
void item_list_draw(UiItemList *object)
{
    float high, low, current;
    int index, top_alpha, bottom_alpha, texture;
    MenuColourQuad normal, alternate;
    char *colours;
    MenuClipRectangle clip;
    unsigned char *entry;
    item_list_draw_fade(&object->position);
    low = ((MenuListPosition *)object->position)->y + object->row_height * -4.0f;
    high = ((MenuListPosition *)object->position)->y + object->icon_size * 0.5f;
    for (index = object->state;
            index <= object->scroll_offset && object->count; index++) {
        normal = g_menu_list_normal_colour;
        alternate = g_menu_list_alternate_colour;
        entry = g_weapon_table + g_item_slot_to_record[object->ids[object->selected + index]] * 224;
        colours = (char *)&normal;
        if (*(int *)entry && entry[4]) colours = (char *)&alternate;
        current = (float)index;
        top_alpha = item_list_get_alpha((char *)object, low,
                ((MenuListPosition *)object->position)->y + object->row_height * current + (float)object->frames,
                high, g_menu_list_highlight_float, g_menu_list_highlight_int);
        bottom_alpha = item_list_get_alpha((char *)object, low,
                ((MenuListPosition *)object->position)->y + object->row_height * current + object->icon_size + (float)object->frames,
                high, g_menu_list_highlight_float, g_menu_list_highlight_int);
        *(unsigned int *)(colours + 0) = (*(unsigned int *)(colours + 0) & 0xFFFFFF) | ((unsigned int)top_alpha << 24);
        *(unsigned int *)(colours + 4) = (*(unsigned int *)(colours + 4) & 0xFFFFFF) | ((unsigned int)top_alpha << 24);
        *(unsigned int *)(colours + 8) = (*(unsigned int *)(colours + 8) & 0xFFFFFF) | ((unsigned int)bottom_alpha << 24);
        *(unsigned int *)(colours + 0xC) = (*(unsigned int *)(colours + 0xC) & 0xFFFFFF) | ((unsigned int)bottom_alpha << 24);
        if (g_menu_list_initialized == 0) {
            clip.y0 = 63;
            clip.y1 = 340;
            clip.x1 = screenWidthGP - 1;
            clip.x0 = 0;
            g_menu_list_initialized = 1;
            menuClipGP = clip;
        }
        gfx_set_scissor_clamped(g_menu_clip_rect.x0, g_menu_clip_rect.x1, g_menu_clip_rect.y0, g_menu_clip_rect.y1);
        entry = g_weapon_table + g_item_slot_to_record[object->ids[object->selected + index]] * 224;
        texture = GetIconFrame(*(unsigned short *)(entry + 0x3C), 0);
        hud_draw_sprite_gradient(texture, (int)((MenuListPosition *)object->position)->x,
                (int)(((MenuListPosition *)object->position)->y + object->row_height * current + (float)object->frames),
                (int)object->icon_size, (int)object->icon_size, (int *)colours);
        gfx_set_scissor_clamped(0, g_screen_width - 1, 0, g_screen_height - 1);
    }
}
