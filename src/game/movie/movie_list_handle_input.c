#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

/* func_002D0930 in its own unit, a sibling of func_002D01D0: the cursor and the D_001A7478 write
   go through $gp, so the file is compiled at -G32 (config/cflags.txt). */



extern PadState g_pad_state;
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern int g_movie_list_cursor __attribute__((sda));
extern short g_sequence_active_flag[];
typedef struct { char reserved00[0x10]; int flags; } FlagTarget;
typedef struct { char reserved00[0x44]; int f44; int f48; int f4c; int f50; int f54; int f58; } MenuFields;

extern int D_001A7478_sda __attribute__((sda));
extern int g_loader_state_word;
extern char g_loader_movie[];
extern void menu_restore_saved_screen_image(int);
extern int req_push_queue(char *, int);
extern int req_launch_queued(char *);
extern MenuFields g_movie_menu_fields;
extern FlagTarget *g_movie_menu_flag_targets[];
typedef struct { short f0; short text; short enabled; } MenuEntry;
extern MenuEntry g_movie_entries[];
typedef struct { char p00[8]; int f08; char p0c[8]; int f14; int f18; char pad[0xE4]; int f100; int f104; char pad2[0x38]; int f140; } GameObj;


/* Handles input on the list of 33 movies: moves the cursor and starts the chosen movie if it is unlocked. */
int cinematics_page_update(void)
{
    int result = 0;
    int flags = (int)g_pad_state.pressed_unmasked;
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
        if (g_pad_state.pressed_unmasked & PAD_CROSS) {
            if (g_movie_entries[g_movie_list_cursor].enabled != 0) {
                char *obj;
                snd_play_from_global_bank(4, 0, 0);
                menu_restore_saved_screen_image(0);
                g_menu_system.return_page = g_menu_system.current;
                g_menu_system.return_kind = g_menu_system.opened_as;
                g_menu_system.saved_decode_mode = g_loader_state_word;
                D_001A7478_sda = 2;
                obj = g_loader_movie;
                req_push_queue(obj, g_movie_entries[g_movie_list_cursor].text);
                req_launch_queued(obj);
            } else
                snd_play_from_global_bank(5, 0, 0);
        }
        {
            MenuFields *menu = &g_movie_menu_fields;
            menu->f58 = g_movie_list_cursor;
            if (g_movie_entries[g_movie_list_cursor].enabled != 0) {
                if (oldCursor == g_movie_list_cursor) {
                    if (g_sequence_active_flag[0] == 0) {
                        if (menu->f50 == oldCursor && menu->f44 == 2) {
                            g_movie_menu_flag_targets[0]->flags &= -5;
                        } else if (menu->f54 == oldCursor && menu->f44 == 4) {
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
