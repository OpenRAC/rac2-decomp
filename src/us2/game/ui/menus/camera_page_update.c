#include "common.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "structs/pad.h"
#include "structs/usage_stat.h"
#include "game/ui.h"

extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern MenuSystem g_menu_system;
extern UsageStat g_progress_statistics[];

/* Handles button input for a menu page: counts the visit in the statistics and either accepts, cancels or passes the button to the page. (USA v2.00) */
int camera_page_update_us2(void)
{
    int result = 0;
    unsigned int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        if (g_progress_statistics[39].count < 0xffff) g_progress_statistics[39].count++;
        if (g_frame_counter > g_progress_statistics[39].last_time) g_progress_statistics[39].last_time = g_frame_counter;
        g_progress_statistics[39].level_mask = (g_progress_statistics[39].level_mask | (1 << g_current_map_index)) | 0x80000000;
        return menu_go_back();
    }
    if (flags & 0x900) {
        if (g_progress_statistics[39].count < 0xffff) g_progress_statistics[39].count++;
        if (g_frame_counter > g_progress_statistics[39].last_time) g_progress_statistics[39].last_time = g_frame_counter;
        g_progress_statistics[39].level_mask = (g_progress_statistics[39].level_mask | (1 << g_current_map_index)) | 0x80000000;
        result = 1;
    } else ui_update_camera_screen(flags);
    return result;
}

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
void ui_draw_camera_screen(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
unsigned long long camera_page_draw_us2(void)
{
    SetupGifPaging(0);
    ui_draw_camera_screen();
    DoGifPaging();
    return 0;
}

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
unsigned long long helpdesk_page_draw_us2(void)
{
    SetupGifPaging(0);
    ui_draw_helpdesk_screen();
    DoGifPaging();
    return 0;
}

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
int subtitles_page_draw_us2(void) {
    SetupGifPaging(0);
    ui_draw_subtitles_screen();
    DoGifPaging();
    return 0;
}
