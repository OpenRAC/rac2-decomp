#include "common.h"
#include "game/gameplay.h"
#include "structs/usage_stat.h"

extern unsigned int g_menu_input_flags;
extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern char g_menu_system[];
typedef struct {
    char pad[0x1d4];
    unsigned short count;
    unsigned short unused;
    unsigned int maximum;
    unsigned int levels;
} Statistics;
extern UsageStat g_progress_statistics[];
extern int resident_update_camera_screen_input(int);

/* Handles button input for a menu page: counts the visit in the statistics and either accepts, cancels or passes the button to the page. (USA v2.00) */
int camera_page_update_us2(void)
{
    int result = 0;
    unsigned int flags = g_menu_input_flags;
    if (flags & 0x10) {
        char *root;
        int value, status;
        if (g_progress_statistics[39].count < 0xffff) g_progress_statistics[39].count++;
        if (g_frame_counter > g_progress_statistics[39].last_time) g_progress_statistics[39].last_time = g_frame_counter;
        g_progress_statistics[39].level_mask = (g_progress_statistics[39].level_mask | (1u << g_current_map_index)) | 0x80000000u;
        root = g_menu_system;
        value = *(int *)(*(char **)(root + 0x14) + 0xe0);
        if (value != 0) *(int *)(root + 0x18) = value;
        else {
            switch (*(int *)(root + 0x134)) {
            case 0: status = -1; goto finish;
            default: break;
            }
        }
        status = 0;
finish:
        return status;
    }
    if (flags & 0x900) {
        if (g_progress_statistics[39].count < 0xffff) g_progress_statistics[39].count++;
        if (g_frame_counter > g_progress_statistics[39].last_time) g_progress_statistics[39].last_time = g_frame_counter;
        g_progress_statistics[39].level_mask = (g_progress_statistics[39].level_mask | (1u << g_current_map_index)) | 0x80000000u;
        result = 1;
    } else resident_update_camera_screen_input(flags);
    return result;
}

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
void resident_camera_screen_draw(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
unsigned long long camera_page_draw_us2(void)
{
    SetupGifPaging(0);
    resident_camera_screen_draw();
    DoGifPaging();
    return 0;
}

extern void resident_helpdesk_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
unsigned long long helpdesk_page_draw_us2(void)
{
    SetupGifPaging(0);
    resident_helpdesk_screen_draw();
    DoGifPaging();
    return 0;
}

extern void resident_subtitles_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
int subtitles_page_draw_us2(void) {
    SetupGifPaging(0);
    resident_subtitles_screen_draw();
    DoGifPaging();
    return 0;
}
