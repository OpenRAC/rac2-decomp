#include "names.h"


extern int g_popup_text_first __attribute__((sda));

extern int g_popup_text_second __attribute__((sda));

extern int g_popup_text_third __attribute__((sda));

extern int ref_L00_002F0E20_03;

/* Stores four numbers into four global settings. */
void settings_store_four(int first, int second, int third, int fourth)
{
    g_popup_text_first = first;
    g_popup_text_second = second;
    g_popup_text_third = third;
    ref_L00_002F0E20_03 = fourth;
}
