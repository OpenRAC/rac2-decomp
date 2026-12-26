#include "include_asm.h"
#include "common.h"
#include "structs/menu.h"

/* func_PAL_002D3C20, the PAL copy of func_002D2CE8: the same C, where D_001A7390 is scaled to 50 Hz in both maximum tests and their stores. */
extern unsigned int g_menu_input_flags;
extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern MenuSystem g_menu_system;
typedef struct {
    char pad[0x1d4];
    unsigned short count;
    unsigned short unused;
    unsigned int maximum;
    unsigned int levels;
} Statistics;
extern Statistics g_progress_statistics;
extern int menu_update_camera_screen_pal(int);

int camera_page_update_pal(void)
{
    int result = 0;
    unsigned int flags = g_menu_input_flags;
    if (flags & 0x10) {
        Statistics *stats = &g_progress_statistics;
        if (stats->count < 0xffff) stats->count++;
        if (((s32)g_frame_counter * 5 + 2) / 6 > stats->maximum) stats->maximum = ((s32)g_frame_counter * 5 + 2) / 6;
        stats->levels = (stats->levels | (1u << g_current_map_index)) | 0x80000000u;
        return menu_go_back();
    }
    if (flags & 0x900) {
        Statistics *stats = &g_progress_statistics;
        if (stats->count < 0xffff) stats->count++;
        if (((s32)g_frame_counter * 5 + 2) / 6 > stats->maximum) stats->maximum = ((s32)g_frame_counter * 5 + 2) / 6;
        stats->levels = (stats->levels | (1u << g_current_map_index)) | 0x80000000u;
        result = 1;
    } else menu_update_camera_screen_pal(flags);
    return result;
}

extern void SetupGifPaging(long);
extern void menu_draw_camera_screen_pal(void);
extern void DoGifPaging(void);

/* Draws the statistics menu page between the GIF paging calls. */
int camera_page_draw_pal(void)
{
  SetupGifPaging(0);
  menu_draw_camera_screen_pal();
  DoGifPaging();
  return 0;
}

