#include "common.h"
#include "globals/request_queue.h"
#include "structs/music.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/ui.h"
#include "structs/moby.h"

extern int g_movie_list_cursor __attribute__((sda));
typedef struct { char reserved00[0x10]; int flags; } FlagTarget;

extern int D_001A7478_sda __attribute__((sda));
extern int g_loader_state_word;
extern RequestQueue g_request_queue;
extern MenuGrid g_movie_menu_fields;
extern FlagTarget *g_movie_menu_flag_targets[];
typedef struct { short f0; short text; short enabled; } MenuEntry;
extern MenuEntry g_movie_entries[];

/* Handles input on the list of 33 movies: moves the cursor and starts the chosen movie if it is unlocked. */
int cinematics_page_update_jp(void)
{
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    int oldCursor = g_movie_list_cursor;

    if (flags & PAD_TRIANGLE) {
        g_movie_list_cursor = 0;
        return menu_go_back();
    }
    if (flags & 0x900) {
        g_movie_list_cursor = 0;
        result = 1;
    } else {
        if (flags & 0x1000) {
            snd_play_from_global_bank(3, 0, 0);
            if (--g_movie_list_cursor < 0)
                g_movie_list_cursor = 0x20;
        } else if (flags & 0x4000) {
            snd_play_from_global_bank(3, 0, 0);
            if (++g_movie_list_cursor >= 0x21)
                g_movie_list_cursor = 0;
        }
        if (g_pad_state.pressed_unmasked & (PAD_CROSS | PAD_CIRCLE)) {
            if (g_movie_entries[g_movie_list_cursor].enabled != 0) {
                RequestQueue *obj;
                snd_play_from_global_bank(4, 0, 0);
                menu_restore_saved_screen_image(0);
                g_menu_system.return_page = g_menu_system.current;
                g_menu_system.return_kind = g_menu_system.opened_as;
                g_menu_system.saved_decode_mode = g_loader_state_word;
                D_001A7478_sda = 2;
                obj = &g_request_queue;
                req_push_queue(obj, g_movie_entries[g_movie_list_cursor].text);
                req_launch_queued(obj);
            } else
                snd_play_from_global_bank(5, 0, 0);
        }
        {
            MenuGrid *menu = &g_movie_menu_fields;
            menu->right = g_movie_list_cursor;
            if (g_movie_entries[g_movie_list_cursor].enabled != 0) {
                if (oldCursor == g_movie_list_cursor) {
                    if (g_music_state.read_state == 0) {
                        if (menu->down == oldCursor && menu->cols == 2) {
                            g_movie_menu_flag_targets[0]->flags &= -5;
                        } else if (menu->left == oldCursor && menu->cols == 4) {
                            g_movie_menu_flag_targets[0]->flags &= -5;
                        }
                    }
                }
            } else {
                g_movie_menu_flag_targets[0]->flags |= 4;
            }
        }
    }
    return result;
}
