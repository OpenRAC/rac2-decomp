#include "common.h"

/* text_format_number_with_separators_pal, the PAL copy of text_format_number_with_separators: the same C, with the thousands separator
   chosen by the language byte g_pal_region_mode ('.' for 3, 4 and 5, ' ' for 2, ',' elsewhere). */
extern int sprintf(char *, char *, ...);
extern unsigned char g_pal_region_mode MACRO_ADDR;
extern char g_str_millions_format_a[];
extern char g_str_millions_format_b[];
extern char g_str_number_millions_format[];
extern char g_str_thousands_format_a[];
extern char g_str_thousands_format_b[];
extern char g_str_number_thousands_format[];
extern char g_str_number_plain_format[];

void text_format_number_with_separators_pal(char *dst, int value)
{
    if (value > 999999) {
        if (g_pal_region_mode == 3 || g_pal_region_mode == 5 || g_pal_region_mode == 4)
            sprintf(dst, g_str_millions_format_a, value / 1000000, (value / 1000) % 1000, value % 1000);
        else if (g_pal_region_mode == 2)
            sprintf(dst, g_str_millions_format_b, value / 1000000, (value / 1000) % 1000, value % 1000);
        else
            sprintf(dst, g_str_number_millions_format, value / 1000000, (value / 1000) % 1000, value % 1000);
    } else if (value >= 1000) {
        if (g_pal_region_mode == 3 || g_pal_region_mode == 5 || g_pal_region_mode == 4)
            sprintf(dst, g_str_thousands_format_a, value / 1000, value % 1000);
        else if (g_pal_region_mode == 2)
            sprintf(dst, g_str_thousands_format_b, value / 1000, value % 1000);
        else
            sprintf(dst, g_str_number_thousands_format, value / 1000, value % 1000);
    } else
        sprintf(dst, g_str_number_plain_format, value);
}
