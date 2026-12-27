#include "common.h"
#include "enums/text_id.h"
#include "structs/ui.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"





extern short g_screen_adjust_offsets[];


/* Updates the screen-adjust menu: moves the screen offset with the d-pad (within limits) and plays a sound when it changes. */
int progressive_scan_screen_update(UiToggleScreen *object, int mask)
{
    UiPromptBar *prompt = &object->prompts;
    short oldX;
    short oldY;
    int *anchor;

    prompt_bar_update(prompt);
    anchor = (int *)object->position;
    prompt_bar_set_position(prompt, *(float *)anchor, *(float *)(anchor + 1));
    if ((mask & 0x40) != 0 && object->selected == 0)
        snd_play_from_global_bank(4, 0, 0);
    if ((mask & 0xf000) != 0) {
        short *offsets = g_screen_adjust_offsets;
        oldX = offsets[180];
        oldY = offsets[181];
        if ((mask & 0x1000) != 0) {
            ((unsigned short *)offsets)[181] = ((unsigned short *)offsets)[181] - 1;
            if ((short)((unsigned short *)offsets)[181] < -32)
                offsets[181] = -32;
        }
        if ((mask & 0x4000) != 0) {
            unsigned short *offsets = (unsigned short *)g_screen_adjust_offsets;
            offsets[181] = offsets[181] + 1;
            if ((short)offsets[181] > 32)
                ((short *)offsets)[181] = 32;
        }
        if ((mask & 0x8000) != 0) {
            unsigned short *offsets = (unsigned short *)g_screen_adjust_offsets;
            offsets[180] = offsets[180] - 1;
            if ((short)offsets[180] < -40)
                ((short *)offsets)[180] = -40;
        }
        if ((mask & 0x2000) != 0) {
            unsigned short *offsets = (unsigned short *)g_screen_adjust_offsets;
            offsets[180] = offsets[180] + 1;
            if ((short)offsets[180] > 40)
                ((short *)offsets)[180] = 40;
        }
        {
            short *offsets = g_screen_adjust_offsets;
            if (oldX != offsets[180] || oldY != offsets[181])
                snd_play_from_global_bank(4, 0, 0);
        }
        gfx_reapply_display_layout();
    }
    return (mask >> 6) & 1;
}

/* Cleans up the button prompt bar inside the screen-adjust menu and gives the menu back. */
char *widescreen_screen_construct(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}


typedef struct { int ids[2]; } SolTextPair;
extern SolTextPair g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
/* Resident byte at 0x001A7BB1 is shared by all programs. */
extern int sprintf(char *, const char *, ...);

/* Draws the on/off option menu: its prompt bar and one line of text showing the current setting. */
void widescreen_screen_draw(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    prompt_bar_draw(&object->prompts);
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_16_9_WIDESCREEN);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x001A7BB1 != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, 0x80F0F0F0UL, buffer, -1);
}

/* Cleans up the button prompt bar inside the on/off option menu and gives the menu back. */
char *camera_screen_construct(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}
