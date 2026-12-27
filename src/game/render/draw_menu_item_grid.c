#include "common.h"
#include "structs/gs_packet.h"
#include "structs/menu.h"
#include "structs/weapon_row.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/ui.h"
extern void SetupGifPaging(int);

extern int g_grid_cell_width __attribute__((sda)), g_grid_cell_height __attribute__((sda)), g_grid_cell_gap __attribute__((sda));
extern int g_menu_panel_fill_color __attribute__((sda));
extern int g_play_frame_count;
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern unsigned char g_game_flag_table[];

extern MenuSystem g_menu_system;

/* Draws a grid of item icons with a pulsing frame on the highlighted one. */
int DrawMenuItemGrid(MenuGrid *grid)
{
    int probe[4];
    MenuGridCell *cell = grid->cells;
    int active = g_menu_system.current->focus == &grid->screen;
    int xStart, xStep, yStart, yStep;
    int width, height, areaWidth, areaHeight, gap;
    int index, column, x, state, bottom, right;
    int texture;
    unsigned long colour, pulse;
    WeaponRow *entry;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(0));
    SetupGifPaging(0);
    width = g_grid_cell_width;
    height = g_grid_cell_height;
    areaWidth = grid->screen.width << 4;
    areaHeight = grid->screen.height << 4;
    gap = g_grid_cell_gap;
    if (grid->cols >= 2) {
        xStart = grid->margin_x << 4;
        xStep = width + (areaWidth -
                (grid->margin_x << 5) - grid->cols * width) /
                (grid->cols - 1);
    } else {
        xStart = (areaWidth - width) >> 1;
        xStep = 0;
    }
    if (grid->flags & GRID_FIXED_ROWS) {
        yStep = height + gap;
        yStart = grid->margin_y << 4;
    } else if (grid->rows >= 2) {
        yStart = grid->margin_y << 4;
        yStep = height + (areaHeight -
                (grid->margin_y << 5) - grid->rows * height) /
                (grid->rows - 1);
    } else {
        yStep = 0;
        yStart = (areaHeight - height) >> 1;
    }
    index = 0;
    {
    int row, y;
    y = yStart;
    for (row = 0; row < grid->rows; row++) {
        x = xStart;
        for (column = 0; column < grid->cols; column++) {
            bottom = y + height;
            right = x + width;
            state = 0;
            if (cell->kind == 0 ? *(g_item_owned_flags + cell->item) : *(g_game_flag_table + cell->item)) {
                if ((unsigned short)cell->kind == 0) {
                    entry = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[cell->item]].is_weapon;
                    state = 0;
                    if (g_menu_system.equipped[entry->slot] == cell->item)
                        state = ((grid->flags ^ 1) & 1) << 2;
                    if (state == 0) {
                        int owned = 3;
                        if (!entry->level) owned = 0;
                        state = owned;
                    }
                    if (g_menu_system.head_is_locked && (grid->flags & GRID_OF_HEAD)) state = 2;
                    if (g_menu_system.clank_is_away && (grid->flags & GRID_NEEDS_CLANK)) state = 2;
                    if (help_find_record_marker_by_class((unsigned short)cell->icon))
                        menu_row_icon_draw(grid, cell, column, row, x >> 4, (y >> 4) + 36);
                }
                if (active && grid->selected_cell == index) {
                    pulse = (unsigned int)(((subtract_integer_with_clamp((g_play_frame_count & 63) - 32) + 64) * 0x10202) | 0x80000000);
                    colour = state == 4 ? (unsigned long)(int)0x80101010 : (unsigned long)g_menu_panel_fill_color;
                    AppendScreenRectPacket(x - 48, y - 48, right + 48, bottom + 48, pulse, 1);
                    AppendScreenRectPacket(x - 16, y - 16, right + 16, bottom + 16, colour, 1);
                }
                if (state == 4)
                    AppendScreenRectPacket(x - 64, y - 64, right + 64, bottom + 64, 0x80FFFFFFUL, 1);
                texture = GetIconFrame(g_weapon_table[g_item_slot_to_record[cell->item]].icon, cell->frame);
                hud_draw_sprite_subpixel_no_color(texture, x, y, width, height, 128);
                if (state == 2)
                    AppendScreenRectPacket(x - 64, y - 64, right + 64, bottom + 64, 0x60202020UL, 1);
            } else if (active && grid->selected_cell == index) {
                pulse = (unsigned int)(((subtract_integer_with_clamp((g_play_frame_count & 63) - 32) + 64) * 0x10202) | 0x80000000);
                colour = (unsigned long)g_menu_panel_fill_color;
                AppendScreenRectPacket(x - 48, y - 48, right + 48, bottom + 48, pulse, 1);
                AppendScreenRectPacket(x - 16, y - 16, right + 16, bottom + 16, colour, 1);
            }
            index++;
            cell++;
            x += xStep;
        }
        y += yStep;
    }
    }
    DoGifPaging();
    return 2;
}
