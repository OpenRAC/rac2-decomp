#include "common.h"
#include "structs/ui_us2.h"

extern void Fe524d931_FUN_0033AE28(char *p);
extern void Fe524d931_FUN_0033B018(char *p, float x, float y);
extern int Fe524d931_FUN_002E5E58(int a, int b, int c);
extern void UpdateViewContext(void);
extern unsigned char g_display_mode_flag;

/* Handles input for the on/off option menu and flips the option on confirm. */
int widescreen_screen_update_us2(UiToggleScreen *object, int mask)
{
    float *v;

    Fe524d931_FUN_0033AE28(&object->prompts);
    v = object->position;
    Fe524d931_FUN_0033B018(&object->prompts, v[0], v[1]);
    if ((mask & 0x40) != 0 && object->selected == 0) {
        g_display_mode_flag = g_display_mode_flag == 0;
        Fe524d931_FUN_002E5E58(4, 0, 0);
        UpdateViewContext();
    }
    return (mask >> 6) & 1;
}
