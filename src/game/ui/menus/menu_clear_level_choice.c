#include "common.h"
#include "structs/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/text.h"
#include "globals/map_marker_entry.h"

extern int g_menu_level_choice;

/* Sets a stored level choice to -1, meaning nothing is selected. */
void menu_clear_level_choice(void)
{
    g_menu_level_choice = -1;
}

extern UiState *g_ui;

/* Draws the first on-screen menu panel, if the menu system exists. */
void ui_draw_help_box(void) {
    if (g_ui != 0)
        hud_draw_help_box(&g_ui->hud);
}

extern int g_ship_weapon_menu_depth __attribute__((sda));
extern int g_ship_weapon_menu_enabled __attribute__((sda));
extern int g_notice_owner;

/* Draws a menu panel, but only when the menu system exists and the game is in the right state. */
void ui_draw_circle_menu(void) {
    if (g_ship_weapon_menu_depth != 0 && g_notice_owner == 0 && g_ship_weapon_menu_enabled != 0 && g_ui != 0)
        circle_menu_draw(&g_ui->circle_menu);
}

/* Does nothing. */
void menu_no_op_a(void) {
}

extern void hud_update_subsystems(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_update_hud(void) {
    if (g_ui != 0)
        hud_update_subsystems(&g_ui->hud);
}

extern void hud_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_hud(void) {
    if (g_ui != 0)
        hud_draw(&g_ui->hud);
}

extern void choice_list_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_choice_list(void) {
    if (g_ui != 0)
        choice_list_draw(&g_ui->choice_list);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_choice_list(int value) {
    if (g_ui != 0)
        return choice_list_update(&g_ui->choice_list, value);
    return 0;
}

extern void weapon_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_weapon_screen(void) {
    if (g_ui != 0)
        weapon_screen_draw(&g_ui->weapon_screen);
}

extern void gadget_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_gadget_screen(void) {
    if (g_ui != 0)
        gadget_screen_draw(&g_ui->gadget_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_weapon_screen(int value) {
    if (g_ui != 0)
        return weapon_screen_update(&g_ui->weapon_screen, value);
    return 0;
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_gadget_screen(int first, int second)
{
    if (g_ui != 0)
        return gadget_screen_update(&g_ui->gadget_screen, first, second);
    return 0;
}

extern int mission_screen_place_parts(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_mission_screen(int value) {
    if (g_ui != 0)
        return mission_screen_place_parts(&g_ui->mission_screen, value);
    return 0;
}

extern void mission_screen_draw_parts(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_mission_screen(void) {
    if (g_ui != 0)
        mission_screen_draw_parts(&g_ui->mission_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_list_screen(int value) {
    if (g_ui != 0)
        return list_screen_layout(&g_ui->list_screen, value);
    return 0;
}

extern void list_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_list_screen(void) {
    if (g_ui != 0)
        list_screen_draw(&g_ui->list_screen);
}

extern void map_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_map_screen(void) {
    if (g_ui != 0)
        map_screen_draw(&g_ui->map_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_map_screen(int value) {
    if (g_ui != 0)
        return map_screen_update_layout(&g_ui->map_screen, value);
    return 0;
}

extern void planet_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_planet_screen(void) {
    if (g_ui != 0)
        planet_screen_draw(&g_ui->planet_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_planet_screen(int value) {
    if (g_ui != 0)
        return planet_screen_update(&g_ui->planet_screen, value);
    return 0;
}

extern void item_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_item_screen(void) {
    if (g_ui != 0)
        item_screen_draw(&g_ui->item_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_item_screen(int value) {
    if (g_ui != 0)
        return item_screen_update(&g_ui->item_screen, value);
    return 0;
}

extern void tab_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_tab_screen(void) {
    if (g_ui != 0)
        tab_screen_draw(&g_ui->tab_screen);
}

extern int tab_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_tab_screen(int value) {
    if (g_ui != 0)
        return tab_screen_update(&g_ui->tab_screen, value);
    return 0;
}

/* Same as the other 3BE08 panel draw: draws the menu panel if the menu system exists. */
void ui_draw_tab_screen_2(void) {
    if (g_ui != 0)
        tab_screen_draw(&g_ui->tab_screen);
}

/* Same as the other 3BE08 panel update: updates the menu panel and returns its answer. */
int ui_update_tab_screen_2(int value) {
    if (g_ui != 0)
        return tab_screen_update(&g_ui->tab_screen, value);
    return 0;
}

extern void item_list_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_item_list_screen(void) {
    if (g_ui != 0)
        item_list_screen_draw(&g_ui->item_list_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_item_list_screen(int value) {
    if (g_ui != 0)
        return item_list_screen_update(&g_ui->item_list_screen, value);
    return 0;
}

/* Draws a menu panel, if the menu system exists. */
void ui_draw_help_log_screen(void) {
    if (g_ui != 0)
        help_log_screen_draw(&g_ui->help_log_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_help_log_screen(int value) {
    if (g_ui != 0)
        return help_log_screen_update(&g_ui->help_log_screen, value);
    return 0;
}

extern void controls_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_controls_screen(void) {
    if (g_ui != 0)
        controls_screen_draw(&g_ui->controls_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_controls_screen(int value) {
    if (g_ui != 0)
        return controls_screen_update(&g_ui->controls_screen, value);
    return 0;
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_camera_screen(int value) {
    if (g_ui != 0)
        return camera_screen_update(&g_ui->camera_screen, value);
    return 0;
}

extern void camera_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_camera_screen(void) {
    if (g_ui != 0)
        camera_screen_draw(&g_ui->camera_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_helpdesk_screen(int value) {
    if (g_ui != 0)
        return helpdesk_screen_update(&g_ui->helpdesk_screen, value);
    return 0;
}

extern void helpdesk_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_helpdesk_screen(void) {
    if (g_ui != 0)
        helpdesk_screen_draw(&g_ui->helpdesk_screen);
}

extern int subtitles_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_subtitles_screen(int value) {
    if (g_ui != 0)
        return subtitles_screen_update(&g_ui->subtitles_screen, value);
    return 0;
}

extern void subtitles_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_subtitles_screen(void) {
    if (g_ui != 0)
        subtitles_screen_draw(&g_ui->subtitles_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_progressive_scan_screen(int value) {
    if (g_ui != 0)
        return progressive_scan_screen_update(&g_ui->progressive_scan_screen, value);
    return 0;
}

extern void progressive_scan_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_progressive_scan_screen(void) {
    if (g_ui != 0)
        progressive_scan_screen_draw(&g_ui->progressive_scan_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_widescreen_screen(int value) {
    if (g_ui != 0)
        return widescreen_screen_update(&g_ui->widescreen_screen, value);
    return 0;
}

extern void widescreen_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_widescreen_screen(void) {
    if (g_ui != 0)
        widescreen_screen_draw(&g_ui->widescreen_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_list_page(int value) {
    if (g_ui != 0)
        return list_page_update(&g_ui->list_page, value);
    return 0;
}

/* Draws a menu panel, if the menu system exists. */
void ui_draw_list_page(void) {
    if (g_ui != 0)
        list_page_draw(&g_ui->list_page);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_sound_screen(int value) {
    if (g_ui != 0)
        return sound_screen_update(&g_ui->sound_screen, value);
    return 0;
}

/* Draws a menu panel, if the menu system exists. */
void ui_draw_sound_screen(void) {
    if (g_ui != 0)
        sound_screen_draw(&g_ui->sound_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_vibration_screen(int value) {
    if (g_ui != 0)
        return vibration_screen_update(&g_ui->vibration_screen, value);
    return 0;
}

/* Draws a menu panel, if the menu system exists. */
void ui_draw_vibration_screen(void) {
    if (g_ui != 0)
        vibration_screen_draw(&g_ui->vibration_screen);
}

extern int list_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_list_menu(int value) {
    if (g_ui != 0)
        return list_menu_update(&g_ui->list_menu, value);
    return 0;
}

/* Draws a menu panel, if the menu system exists. */
void ui_draw_list_menu(void) {
    if (g_ui != 0)
        list_menu_draw(&g_ui->list_menu);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_small_list_menu(int value) {
    if (g_ui != 0)
        return small_list_menu_set_selected(&g_ui->small_list_menu, value);
    return 0;
}

/* Draws a menu panel, if the menu system exists. */
void ui_draw_small_list_menu(void) {
    if (g_ui != 0)
        small_list_menu_draw_rows(&g_ui->small_list_menu);
}

extern void UpdateBoltCounter(void);

/* Updates the bolt counter, if the menu system exists. */
void resident_update_bolt_counter(void) {
    if (g_ui != 0)
        UpdateBoltCounter();
}

extern void DrawBoltCounterDeltas(void);

/* Draws the bolt gain and loss numbers, if the menu system exists. */
void resident_draw_bolt_counter_deltas(void) {
    if (g_ui != 0)
        DrawBoltCounterDeltas();
}

extern void hud_set_bolt_counter(void *, int);

/* Gives a value to a menu panel, if the menu system exists. */
void ui_set_bolt_counter(int value) {
    if (g_ui != 0)
        hud_set_bolt_counter(&g_ui->hud.hud, value);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_quick_select_screen(int value) {
    if (g_ui != 0)
        return quick_select_screen_update(&g_ui->quick_select_screen, value);
    return 0;
}

/* Draws a menu panel, if the menu system exists. */
void ui_draw_quick_select_screen(void) {
    if (g_ui != 0)
        quick_select_screen_draw(&g_ui->quick_select_screen);
}

/* Passes three values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_localized(int first, int second, int third) { if (g_ui != 0) msg_box_init_localized(&g_ui->hud, first, second, third); }

extern void msg_box_init_short(void *, int, int);

/* Passes two values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_short_alt(void *first, int second) {
    if (g_ui != 0)
        msg_box_init_short(&g_ui->hud, first, second);
}

extern void msg_box_init_long(void *, int, int);

/* Passes two other values to the first menu panel, if the menu system exists. */
void ui_show_help_long(int first, int second) {
    if (g_ui != 0)
        msg_box_init_long(&g_ui->hud, first, second);
}

/* Does nothing. */
void menu_no_op_b(void) {
}

extern int g_is_pal_video[] __attribute__((sda));

/* Tells the menu code whether a stored game flag is set. */
void menu_apply_pal_scale_mode(void) {
    gfx_set_scale_mode_values(g_is_pal_video[0] != 0);
}

/* If the menu system exists and the game is not paused, turns something on and runs a follow-up setup step. */
void menu_start_notice_if_unpaused(void)
{
    extern int g_notice_owner;
    if (g_ui != 0) {
        if (g_notice_owner == 0) {
            hud_update_record_timers(1);
            level_run_callbacks();
        }
    }
}

/* Draws a menu panel, if the menu system exists. */
void ui_draw_popup(void) {
    if (g_ui != 0)
        popup_draw(&g_ui->popup);
}

extern int popup_update_position(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_popup(int value) {
    if (g_ui != 0)
        return popup_update_position(&g_ui->popup, value);
    return 0;
}

/* Original assembly: RAC1 game/render/miscproc.c, func_0020C210. */
ASM_FUNC("asm/game", DmaToSpr);

/* Original assembly: RAC1 game/render/miscproc.c, func_0020C230. */
ASM_FUNC("asm/game", DmaToSprSync);

/* Original assembly: $at as a working register and trapping addi/add/sub; the compiler cannot emit them. */
ASM_FUNC("asm/game", dma_copy_through_scratchpad);

ASM_FUNC("asm/game", init_dma);

/* Original assembly: $at as a working register and trapping addi/add; the compiler cannot emit them. */
ASM_FUNC("asm/game", flush_pending_texture_uploads);

/* Original assembly: lqc2/qmtc2/qmfc2 VU0 ops, $at as a working register and trapping addi/add. */
ASM_FUNC("asm/game", draw_native_quad_vertices);

/* Original assembly: lqc2/qmtc2/qmfc2 VU0 ops, $at as a working register and trapping addi/add. */
ASM_FUNC("asm/game", draw_packed_native_quad_vertices);

ASM_FUNC("asm/game", fast_decompress);

ASM_FUNC("asm/game", fast_decompress_spr_dma_start);

/* Original assembly: RAC1 game/render/miscproc.c, func_0020C758 (live-in $v1, unconditional `teq` traps; one more nop before the final return). */
ASM_FUNC("asm/game", fast_decompress_spr_dma_wait);

extern unsigned char g_map_visited_flags[];
extern unsigned char g_item_owned_flags[];
extern unsigned char g_help_unlocked_flags[];
extern unsigned char g_game_flag_table[];
extern unsigned int g_scene_played_bits[];
extern unsigned char g_level_progress_flags[];
extern int g_selected_map_index[];

extern MapMarkerEntry g_map_marker_table[];

/* Checks one kind of progress condition (a flag, a counter, a bit, or a callback) and returns whether it is true. */
int progress_condition_met(short kind, int arg)
{
    int kindIndex = kind;

    switch (kindIndex) {
    case 0:
            return 1;
    case 1:
            return g_map_visited_flags[arg] != 0;
    case 2:
            return g_item_owned_flags[arg] != 0;
    case 3:
            return g_help_unlocked_flags[arg] != 0;
    case 4:
            if (arg < 0x72)
                return g_map_marker_table[arg].fourth != 0;
            break;
    case 5:
            if (arg < 0x72)
                return g_map_marker_table[arg].fourth >= 2;
            break;
    case 6:
            return g_game_flag_table[arg] != 0;
    case 7:
            return ((int (*)(void))arg)() != 0;
    case 9: {
            unsigned int mask = 1 << (arg & 0x1F);
            return (g_scene_played_bits[(unsigned)arg >> 2] & mask) != 0;
        }
    case 8:
            return g_level_progress_flags[(arg & 0xFFFF) + (arg >> 16) * 4] != 0;
    case 10:
            return save_test_flag_bit_2(g_selected_map_index[0], arg);
    case 11:
                break;
    }
    return 0;
}

extern int g_subtitle_pending_word[];
extern unsigned char g_menu_status_flag[];

/* Returns 1 when a progress counter is negative and its flag is set, otherwise 0. */
int menu_test_negative_subtitle_pending(void) {
    if (g_subtitle_pending_word[0] < 0) {
        if (g_menu_status_flag[0] != 0)
            return 1;
    }
    return 0;
}
