#include "common.h"
#include "structs/ui_us2.h"


extern int map_screen_update_layout_us2(char *, int);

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

/* Places the sprites of the object built by map_screen_init around the anchor at +0x1C8 and returns
   0. While the word at g_map_overlay_state + 0x230 is below 0x15, the offset of the sprites at +0xE4 and
   +0x130 (horizontal, 5 at most per call) and of the one at +0x17C (vertical, 3 at most) is eased
   toward a cell of the 16-byte table g_map_spot_table. g and g2 are two loads of the same base: the
   second branch rebuilds the address, as retail does. The second argument is not read. */
int map_screen_update_layout_us2(char *self, int unused)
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
