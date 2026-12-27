#include "common.h"
#include "structs/hud.h"
#include "enums/game_mode.h"

extern s32 g_weapon_wheel_slot_seven[] __attribute__((sda));
extern s32 g_cutscene_active_flag[] __attribute__((sda));
extern s32 g_hud_z[] __attribute__((sda));
extern s32 g_hud_record_active_a[] __attribute__((sda));
extern s32 g_hud_record_fade[] __attribute__((sda));
extern s32 g_hud_record_timer[] __attribute__((sda));
extern s32 g_current_game_mode[] __attribute__((sda));
extern HudElement g_hud_elements[];

/* Runs the draw function of every HUD record and fades the record display in and out. */
void hud_update_record_handlers_pal(void) {
    HudElement *record;
    s32 i;

    if (g_weapon_wheel_slot_seven[1] != 0 || g_cutscene_active_flag[0] != 0) {
        g_weapon_wheel_slot_seven[1] = 0;
        return;
    }
    record = g_hud_elements;
    g_hud_z[0] = 0xFFFFF0;
    for (i = HUD_ELEMENT_COUNT - 1; i >= 0; i--) {
        if (record->draw != 0) {
            record->draw(record);
        }
        record++;
    }
    if ((g_hud_record_active_a[0] != 0 || g_hud_record_fade[0] != 0) && g_current_game_mode[0] == GAME_MODE_PLAY) {
        if (g_hud_record_active_a[0] != 0) {
            g_hud_record_fade[0] += 0x12;
            if (g_hud_record_fade[0] > 0x80) {
                g_hud_record_fade[0] = 0x80;
            }
        } else {
            g_hud_record_fade[0] -= 0x12;
            if (g_hud_record_fade[0] < 0) {
                g_hud_record_fade[0] = 0;
            }
        }
        if (g_hud_record_active_a[0] != 0) {
            g_hud_record_active_a[0]--;
        }
        if (g_hud_record_active_a[0] == 1000) {
            g_hud_record_active_a[0] = 0;
        }
    } else {
        g_hud_record_timer[0] = 100;
    }
}
