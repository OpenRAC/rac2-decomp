#include "common.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "structs/usage_stat.h"

/* camera_page_update_pal, the PAL copy of camera_page_update: the same C, where g_frame_counter is scaled to 50 Hz in both maximum tests and their stores. */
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
extern UsageStat g_progress_statistics[];
extern int menu_update_camera_screen_pal(int);

int camera_page_update_pal(void)
{
    int result = 0;
    unsigned int flags = g_menu_input_flags;
    if (flags & 0x10) {
        if (g_progress_statistics[39].count < 0xffff) g_progress_statistics[39].count++;
        if (((s32)g_frame_counter * 5 + 2) / 6 > g_progress_statistics[39].last_time) g_progress_statistics[39].last_time = ((s32)g_frame_counter * 5 + 2) / 6;
        g_progress_statistics[39].level_mask = (g_progress_statistics[39].level_mask | (1u << g_current_map_index)) | 0x80000000u;
        return menu_go_back();
    }
    if (flags & 0x900) {
        if (g_progress_statistics[39].count < 0xffff) g_progress_statistics[39].count++;
        if (((s32)g_frame_counter * 5 + 2) / 6 > g_progress_statistics[39].last_time) g_progress_statistics[39].last_time = ((s32)g_frame_counter * 5 + 2) / 6;
        g_progress_statistics[39].level_mask = (g_progress_statistics[39].level_mask | (1u << g_current_map_index)) | 0x80000000u;
        result = 1;
    } else menu_update_camera_screen_pal(flags);
    return result;
}

extern void SetupGifPaging(long);
extern void menu_draw_camera_screen_pal(void);

/* Draws the statistics menu page between the GIF paging calls. */
int camera_page_draw_pal(void)
{
  SetupGifPaging(0);
  menu_draw_camera_screen_pal();
  DoGifPaging();
  return 0;
}
