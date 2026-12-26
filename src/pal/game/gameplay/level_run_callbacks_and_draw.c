#include "common.h"
#include "enums/game_mode.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "globals/ref_l000030cfe001.h"

/* level_run_callbacks_and_draw_pal, the PAL copy of level_run_callbacks_and_draw: the same C, where the callback tables move
   up by 0x738 and the camera scale moves. */
extern int ref_L00_0030CFE0_00[] __attribute__((sda));
extern int g_current_game_mode[] __attribute__((sda));
extern char *g_ui[] __attribute__((sda));
extern unsigned int menu_get_saved_state(void);
extern void hud_update_letterbox_bars(void);
extern void resident_circle_menu_draw(void);
extern void resident_hud_update_subobject_alt(void);

typedef unsigned int (*Cb)(void);

typedef struct { void *update; int pad; } SlotBf;
typedef struct {
    char pad0[0x7A84];
    void *update;
    char pad1[0x7AA4 - 0x7A88];
    void *update_hook;
    char pad2[0x7AAC - 0x7AA8];
    SlotBf hooks[4];
    SlotBf late_hooks[2];
} SubBf;

/* The same table seen from its other end: the callback pointer is the second word. */
typedef struct { int pad; void *fn; } FnBf;

/* The camera object: its projection scale is at +0xB0. */
extern RefL000030cfe001 ref_L00_0030CFE0_01;

void level_run_callbacks_and_draw_pal(void)
{
    int result;
    int i;
    Cb fn;
    SubBf *sub;
    char *g;
    float saved;

    if (ref_L00_0030CFE0_00[0] != 0)
        return;

    if (g_ui[0] != 0) {
        if (g_current_game_mode[0] == GAME_MODE_MESSAGE) {
            if (menu_get_mode() == 8)
                return;
        }

        hud_update_letterbox_bars();
        result = 0;
        resident_circle_menu_draw();

        fn = (Cb)((SubBf *)(g_ui[0] + 0x38000))->update_hook;
        if (fn != 0)
            result = fn() != 0;

        for (i = 0; i < 4; i++) {
            sub = (SubBf *)(g_ui[0] + 0x38000);
            if (sub->hooks[i].update != 0)
                result |= ((Cb)((FnBf *)(g_ui[0] + 0x3FAA8))[i].fn)();
        }

        for (i = 0; i < 2; i++) {
            sub = (SubBf *)(g_ui[0] + 0x38000);
            if (sub->late_hooks[i].update != 0)
                result |= ((Cb)((FnBf *)(g_ui[0] + 0x3FAC8))[i].fn)();
        }

        if (result != 0)
            return;
    }
    if (g_current_game_mode[0] != GAME_MODE_PLAY && g_current_game_mode[0] != GAME_MODE_VENDOR) {
        if (g_current_game_mode[0] == GAME_MODE_MESSAGE) {
            if (menu_get_saved_state() != 7)
                return;
        }
    }

    g = g_ui[0];
    if (g != 0) {
        SubBf *b = g + 0x38000;
        g = (char *)b->update;
        ((Cb)g)();
        saved = ref_L00_0030CFE0_01.scale;
        ref_L00_0030CFE0_01.scale = 0.62f;
        UpdateViewContext();
        resident_hud_update_subobject_alt();
        ref_L00_0030CFE0_01.scale = saved;
        UpdateViewContext();
    }
}
