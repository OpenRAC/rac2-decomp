#include "common.h"

extern int g_popup_text_first __attribute__((sda));

extern int g_popup_text_second __attribute__((sda));

extern int g_popup_text_third __attribute__((sda));

extern int g_message_panel_extra;

/* Stores four numbers into four global settings. */
void settings_store_four(int first, int second, int third, int fourth)
{
    g_popup_text_first = first;
    g_popup_text_second = second;
    g_popup_text_third = third;
    g_message_panel_extra = fourth;
}
