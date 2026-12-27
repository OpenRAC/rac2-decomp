#include "common.h"
#include "enums/game_mode.h"

extern int g_skip_frame_updates[] __attribute__((sda));
extern int g_current_game_mode[] __attribute__((sda));
extern char *g_ui[] __attribute__((sda));
extern int update_ship_weapon_menu_pal(void);
extern unsigned int level_get_word_a(void);
extern void ui_update_help_box_l00_pal(void);
typedef int (*Fn)(void);
typedef struct { void *update; int pad; } MenuCallbacksSlot;
typedef struct {
    char pad0[0x7A88];
    void *update;
    char pad1[0x7368 - 0x7354];
    void *update_hook;
    char pad2[0x7370 - 0x736C];
    MenuCallbacksSlot hooks[4];
    MenuCallbacksSlot late_hooks[2];
} MenuCallbacksPart;

/* Runs the resident menu callbacks and slot handlers, then the level call handler, unless a game mode blocks it. */
void menu_callbacks_run_pal(void)
{
    int i;
    int result;
    MenuCallbacksPart *sub;
    Fn fn;
    char *g;

    if (g_skip_frame_updates[0] != 0)
        return;

    if (g_ui[0] != 0) {
        update_ship_weapon_menu_pal();
        fn = (Fn)((MenuCallbacksPart *)(g_ui[0] + 0x38000))->update_hook;
        if (fn != 0) {
            if (fn() != 0)
                return;
        }
        result = 0;
        for (i = 0; i < 4; i++) {
            sub = (MenuCallbacksPart *)(g_ui[0] + 0x38000);
            if (sub->hooks[i].update != 0)
                result |= ((Fn *)(g_ui[0] + 0x3FAA8))[i * 2]();
        }
        if (result != 0)
            return;
        for (i = 0; i < 2; i++) {
            sub = (MenuCallbacksPart *)(g_ui[0] + 0x38000);
            if (sub->late_hooks[i].update != 0)
                result |= ((Fn *)(g_ui[0] + 0x3FAC8))[i * 2]();
        }
        if (result != 0)
            return;
    }
    if (g_current_game_mode[0] != GAME_MODE_PLAY && g_current_game_mode[0] != GAME_MODE_VENDOR) {
        if (g_current_game_mode[0] == GAME_MODE_MESSAGE) {
            if (level_get_word_a() != 7)
                return;
        }
    }
    g = g_ui[0];
    if (g != 0) {
        MenuCallbacksPart *b = g + 0x38000;
        g = (char *)b->update;
        ((Fn)g)();
        ui_update_help_box_l00_pal();
    }
}
