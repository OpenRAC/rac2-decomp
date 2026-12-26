#include "common.h"
#include "structs/menu.h"
#include "enums/item_id.h"

/* Adapted from the public RAC1 pause-menu grid renderer (GPL-3.0). */

extern void bar_set_max(unsigned char *, int);
extern void bar_set_value(char *, int);
extern int *widget_get_colors(void *);
extern void widget_set_visible(void *, int);
extern int widget_is_visible(void *);
extern void widget_set_position(void *, float, float, float, float);
extern void icon_set(void *, int, int);
extern int icon_get_id(void *);
extern void label_set_text(int, unsigned int);
extern void bar_set_fill_colors(void *, int, int);
extern void shop_choose_item_colors(int, unsigned int *, unsigned int *, unsigned int *);
extern char *GetLocalizedString(int);
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern unsigned char g_item_slot_to_record[];
extern unsigned char g_game_flag_table[];
typedef struct {
    int exists, unknown4, textId;
    char pad0C[48];
    unsigned short icon;
    char pad3E[46];
    int maxExperience;
    char pad70[112];
} GridWeapon;
extern GridWeapon g_weapon_table[];
extern MenuSystem g_menu_system;
extern int g_help_entry_state[];
extern int g_grid_labels[4], g_grid_offset[2];

typedef struct { int value[4]; } GridLabels;
typedef struct { int x, y; } GridOffset;

typedef struct {
    unsigned short icon;
    short frame, type, item, unused;
} GridCell;
typedef struct {
    GridCell *cells;
    int columns, rows, selectedColumn, selectedRow;
    float *iconStep, *iconOrigin, *cellStep, *cellOrigin, *labelOrigin;
    void *background, *cellBackground, *selection, *meter;
    int equippedSet;
    void *sprite;
    int unknown40;
    void *label;
    float *origin;
    int selectedItem;
    int *hidden;
    int showSelection, highlightEquipped;
} Grid;

#define POSITION(node, step, base, col, row) \
    func_00335E38(node, ((step)[0] * (float)(col) + (base)[0]) + grid->origin[0], \
                        ((step)[1] * (float)(row) + (base)[1]) + grid->origin[1], 0.0f, 0.0f)
typedef struct {
    int reserved[2];
    short adjustment, pad;
    void (*draw)(void *);
} GridVTable;
#define DRAW(node) { \
    char *drawObject = (char *)(node); \
    GridVTable *vtable = *(GridVTable **)(drawObject + 0x30); \
    drawObject += vtable->adjustment; \
    vtable->draw(drawObject); \
}
#define WEAPON(item) (&D_00239BA0[D_00139568[item]])
#define WEAPON_AT(item) ((GridWeapon *)((char *)D_00239BA0 + D_00139568[item] * size))

/* Draws the grid of weapons and items on the pause menu, with icons, the current choice, its name and a progress bar for each weapon. */
void DrawItemGrid(Grid *grid)
{
    int row, col;
    int size = 0xE0;
    if (grid->background) *(int *)widget_get_colors(grid->background) = 0x30F0C070;
    widget_set_visible(grid->label, 0);
    for (row = 0; row < grid->rows; row++) {
        unsigned int grey = 0x80808080;
        unsigned int disabledColor = grey;
        for (col = 0; col < grid->columns; col++) {
            int index = row * grid->columns + col;
            int hide = 0;
            int i;
            if (grid->hidden) {
                for (i = 0; grid->hidden[i] >= 0 && i < 10; i++) {
                    if (index == grid->hidden[i]) { hide = 1; break; }
                }
            }
            if (hide) continue;
            if (grid->meter) widget_set_visible(grid->meter, 0);
            if (grid->background) *(int *)widget_get_colors(grid->background) = 0x30F0C070;
            widget_set_visible(grid->sprite, 0);
            if (grid->cellBackground) {
                POSITION(grid->cellBackground, grid->cellStep, grid->cellOrigin, col, row);
                DRAW(grid->cellBackground);
            }
            if (grid->cells[index].type == 2) {
                icon_set(grid->sprite, grid->cells[index].icon, grid->cells[index].frame);
                widget_set_visible(grid->sprite, 1);
                POSITION(grid->sprite, grid->iconStep, grid->iconOrigin, col, row);
            } else if (g_item_owned_flags[grid->cells[index].item] || grid->cells[index].item == 7 ||
                       (grid->cells[index].item == 55 &&
                        (g_game_flag_table[0x84] || g_game_flag_table[0x86] || g_game_flag_table[0x89]))) {
                POSITION(grid->sprite, grid->iconStep, grid->iconOrigin, col, row);
                widget_set_visible(grid->sprite, 1);
                *(int *)widget_get_colors(grid->sprite) = 0x60F0F0B0;
                if (grid->cells[index].icon == 0xEA85) {
                    icon_set(grid->sprite, 0xEA85, 0);
                } else {
                    int item = grid->cells[index].item;
                    if (item == 55) {
                        icon_set(grid->sprite, WEAPON_AT(item)->icon, 0);
                        if (!g_item_owned_flags[ITEM_HYPNOMATIC]) *(int *)widget_get_colors(grid->sprite) = disabledColor;
                    } else if (item == 7) {
                        int icon = 0xEA9A;
                        if (!g_item_owned_flags[ITEM_ARMOR_MAGNETIZER]) {
                            if (g_item_owned_flags[ITEM_QWARK_STATUETTE]) icon = WEAPON_AT(49)->icon;
                            else widget_set_visible(grid->sprite, 0);
                        }
                        icon_set(grid->sprite, icon, 0);
                    } else {
                        icon_set(grid->sprite, WEAPON_AT(item)->icon, 0);
                    }
                }
                if (grid->equippedSet != 2 &&
                    g_menu_system.equipped[grid->equippedSet] == grid->cells[index].item &&
                    grid->highlightEquipped && grid->background)
                    *(int *)widget_get_colors(grid->background) = 0x80FFDE8D;
                if (grid->cells[index].item && grid->cells[index].item == grid->selectedItem &&
                    widget_is_visible(grid->sprite)) {
                    int count;
                    label_set_text((int)grid->label, GetLocalizedString(WEAPON(grid->cells[index].item)->textId));
                    if (icon_get_id(grid->sprite) == WEAPON(49)->icon)
                        label_set_text((int)grid->label, GetLocalizedString(WEAPON(49)->textId));
                    if (icon_get_id(grid->sprite) == WEAPON(55)->icon && !g_item_owned_flags[ITEM_HYPNOMATIC]) {
                        count = !!g_game_flag_table[0x84] + !!g_game_flag_table[0x86] + !!g_game_flag_table[0x89];
                        if (count > 0) {
                            GridLabels labels = *(GridLabels *)g_grid_labels;
                            label_set_text((int)grid->label, GetLocalizedString(labels.value[count]));
                        }
                    }
                    widget_set_position(grid->label, grid->labelOrigin[0] + grid->origin[0],
                                 grid->labelOrigin[1] + grid->origin[1], 0.0f, 0.0f);
                    widget_set_visible(grid->label, 1);
                    DRAW(grid->label);
                }
                if (grid->meter && WEAPON(grid->cells[index].item)->exists) {
                    if (WEAPON(grid->cells[index].item)->icon == 0xEA7E) {
                        *(int *)widget_get_colors(grid->sprite) = disabledColor;
                    } else {
                        GridOffset offset = *(GridOffset *)g_grid_offset;
                        unsigned int a, b, color;
                        bar_set_max(grid->meter, WEAPON(grid->cells[index].item)->maxExperience);
                        bar_set_value(grid->meter, g_help_entry_state[grid->cells[index].item] >> 5);
                        widget_set_position(grid->meter,
                            ((grid->iconStep[0] * (float)col + grid->iconOrigin[0]) + (float)offset.x) + grid->origin[0],
                            ((grid->iconStep[1] * (float)row + grid->iconOrigin[1]) + (float)offset.y) + grid->origin[1], 0.0f, 0.0f);
                        widget_set_visible(grid->meter, 1);
                        a = 0; b = 0; color = 0;
                        shop_choose_item_colors(grid->cells[index].item, &a, &b, &color);
                        bar_set_fill_colors(grid->meter, a, b);
                        *(int *)widget_get_colors(grid->sprite) = color;
                        if (WEAPON(grid->cells[index].item)->maxExperience <= 0) {
                            bar_set_max(grid->meter, 100);
                            bar_set_value(grid->meter, 100);
                        }
                        DRAW(grid->meter);
                    }
                }
            }
            if (grid->background) POSITION(grid->background, grid->cellStep, grid->cellOrigin, col, row);
            DRAW(grid->sprite);
            if (grid->background) DRAW(grid->background);
        }
    }
    if (grid->showSelection) {
        widget_set_visible(grid->selection, 1);
        POSITION(grid->selection, grid->cellStep, grid->cellOrigin, grid->selectedColumn, grid->selectedRow);
    }
}
#undef POSITION
#undef DRAW
#undef WEAPON
#undef WEAPON_AT
