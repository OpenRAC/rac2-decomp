#include "common.h"
#include "structs/ui.h"

extern void Fe524d931_FUN_0033AE28(char *p);
extern void Fe524d931_FUN_0033B018(char *p, float x, float y);
extern int Fe524d931_FUN_002E5E58(int a, int b, int c);
extern void UpdateViewContext(void);
extern unsigned char g_display_mode_flag;

/* Updates the on/off option menu: when confirm is pressed it flips the setting and plays a sound. */
int widescreen_screen_update(UiToggleScreen *object, int mask)
{
    float *anchor;

    Fe524d931_FUN_0033AE28(&object->prompts);
    anchor = object->position;
    Fe524d931_FUN_0033B018(&object->prompts, anchor[0], anchor[1]);
    if ((mask & 0x40) != 0 && object->selected == 0) {
        g_display_mode_flag = g_display_mode_flag == 0;
        Fe524d931_FUN_002E5E58(4, 0, 0);
        UpdateViewContext();
    }
    return (mask >> 6) & 1;
}
