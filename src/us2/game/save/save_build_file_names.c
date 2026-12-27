#include "common.h"
#include "game/gameplay.h"
/* save_build_file_names_us2, the USA v2.00 copy of save_build_file_names: the same C, with one more region test. */

extern unsigned char g_save_name_source[];
extern unsigned char g_save_name_title[];
extern unsigned char g_save_name_header[];
extern unsigned char g_save_name_icon[];
extern unsigned char g_save_name_data[];
extern unsigned char g_save_name_format[];

void save_build_file_names_us2(unsigned char *source)
{
    int i;
    int region = source[0x12];
    if (region == 0x45)
        g_save_name_source[2] = region;
    else if (region == 0x50)
        g_save_name_source[2] = 0x49;
    else if (region == 0x4B)
        g_save_name_source[2] = region;
    for (i = 3; i < 7; i++)
        g_save_name_source[i] = source[i + 0xd];
    for (i = 8; i < 11; i++)
        g_save_name_source[i] = source[i + 0xd];
    for (i = 11; i < 13; i++)
        g_save_name_source[i] = source[i + 0xe];
    strncpy(g_save_name_title, (int)g_save_name_source, 13);
    strncpy(g_save_name_header, (int)g_save_name_source, 13);
    strncpy(g_save_name_icon, (int)g_save_name_source, 13);
    strncpy(g_save_name_data, (int)g_save_name_source, 13);
    strncpy(g_save_name_data + 0x14, (int)g_save_name_source, 13);
    strncpy(g_save_name_format, (int)g_save_name_source, 13);
}
