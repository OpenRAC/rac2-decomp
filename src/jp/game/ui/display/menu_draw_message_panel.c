#include "names.h"
/* The Japanese copy of menu_draw_message_panel. */
#include "common.h"
#include "enums/text_id_jp.h"
#include "enums/message_mode.h"
#include "enums/save_screen.h"
#include "structs/menu.h"
#include "units.h"
#include "structs/gs_packet.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/save.h"
#include "globals/modal_state.h"
#include "globals/message_box_primary.h"

extern void level_forward_draw_args_jp(void *box, int style, int text, int mode, int center, int length, int single, int first, void *second, void *third);
extern u64 GetEffectTextureDescriptor_jp(int);
extern void text_print_window_unit_scale_jp(void *window, u64 color, void *string, int max_chars, u64 font_texture, void *glyphs);
extern ModalState g_modal_state;
extern MessageBoxPrimary g_message_box_primary;
extern MessageBoxPrimary g_message_box_secondary;
extern char g_str_message_text[];
extern char g_str_message_format[];
extern char g_str_message_format_two[];
extern char g_font_glyphs_label_jp[];
extern char *g_message_panel_icon_a __attribute__((sda));
extern char *g_message_panel_icon_b __attribute__((sda));
extern char *g_message_panel_text __attribute__((sda));
extern char *g_message_panel_extra __attribute__((sda));
extern int g_message_text_color_a __attribute__((sda));
extern int g_message_text_color_b __attribute__((sda));
extern int g_menu_panel_active;
extern int g_menu_panel_flag;
extern int g_save_menu_screen;
extern unsigned short g_screen_height;
extern int g_play_frame_count;
extern float g_hud_scale;

extern void SetupGifPaging(int);
extern unsigned long long GetFrameTexture(int);
extern int pending_request_get_jp(void);
extern int g_save_menu_flags;
extern int sprintf(char *, const char *, ...);

#define SPR ((unsigned char *)0x70000000)

void menu_draw_message_panel_jp(void)
{
    char buf[0x300];
    MessageBoxPrimary box;
    MessageBoxPrimary tmp;
    MessageBoxPrimary tmp2;
    char buf2[0x100];

    if (g_modal_state.camera_active == 0)
        gfx_set_clear_color_packet(0, 0, 0, 0x30);
    if (g_modal_state.timer != 0)
        return;
    SetupGifPaging(0);
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    switch (g_modal_state.mode) {
    case MESSAGE_SAVING: {
        unsigned char *spr;
        unsigned char *p;
        int h, len, i, x, y;

        box = g_message_box_primary;
        spr = SPR;
        strncpy(spr, GetLocalizedString(TEXT_AUTOSAVE_HELP), 0x400);
        p = spr;
        while (*p >= 2)
            p++;
        while (*p == 1) {
            *p = 0;
            p++;
        }
        box.flags |= 4;
        text_draw_window_small(&box, 0x80000000UL, spr, -1);
        box.flags ^= 4;
        h = box.unk_00E;
        len = strlen(spr);
        for (i = 4; i >= 0; i--)
            spr[len + i] = 1;
        spr[len + 5] = 0;
        level_forward_draw_args_jp(&box, 0x80F0F0F0, spr, 1, 1, -1, 1, GetLocalizedString(0x1136), 0, 0);
        x = box.unk_000 + h;
        VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(4) | GS_DEPTH_ALWAYS);
        y = x + 8;
        hud_draw_sprite(GetIconFrame(0x755D, 0), 0xE0, y, 0x40, 0x40, 0x80);
        DrawRotatedSprite(4096.0f, (x + 40) * 16, 272.0f, 272.0f,
                      (g_play_frame_count % 55) * -0.11423973f, 0x40, 0x40,
                      GetFrameTexture(GetIconFrame(0x755D, 1)));
        break;
    }
    case MESSAGE_CARD_REMOVED:
        if (g_modal_state.elapsed > 0) {
            unsigned char *p;
            int id;

            strncpy(SPR, GetLocalizedString(TEXT_CARD_REMOVED_AUTOSAVE_OFF), 0x400);
            p = SPR;
            while (*p >= 2)
                p++;
            while (*p == 1) {
                *p = 0;
                p++;
            }
            id = g_modal_state.countdown ? 0 : 0x1136;
            memset(&tmp, 0, sizeof(tmp));
            tmp.height = g_screen_height;
            tmp.unk_004 = 0x60;
            tmp.unk_006 = 0x1A0;
            tmp.unk_008 = 0x100;
            tmp.f0_a = 0x68;
            tmp.unk_010 = 0x10;
            tmp.flags = 1;
            box = tmp;
            level_forward_draw_args_jp(&box, 0x80F0F0F0, p, 1, 1, -1, 0, id ? GetLocalizedString(id) : 0, 0, 0);
        }
        break;
    case MESSAGE_SAVE_FAILED:
        if (g_modal_state.elapsed > 0) {
            char *text;
            int id;

            text = GetLocalizedString(g_modal_state.saved_value ? TEXT_SAVE_FAILED_AUTOSAVE_OFF : TEXT_SAVE_FAILED);
            id = g_modal_state.countdown ? 0 : 0x1136;
            memset(&tmp2, 0, sizeof(tmp2));
            tmp2.height = g_screen_height;
            tmp2.unk_004 = 0x60;
            tmp2.unk_006 = 0x1A0;
            tmp2.unk_008 = 0x100;
            tmp2.f0_a = 0x68;
            tmp2.unk_010 = 0x10;
            tmp2.flags = 1;
            box = tmp2;
            level_forward_draw_args_jp(&box, 0x80F0F0F0, text, 1, 1, -1, 0, id ? GetLocalizedString(id) : 0, 0, 0);
        }
        break;
    case MESSAGE_MEMORY_CARD: {
        int show, id1, id2;
        char *text;

        show = 1;
        if (g_modal_state.elapsed > 0) {
            text = g_str_message_text;
            id1 = 0;
            id2 = 0;
            if (autosave_failed_get() || ((g_save_menu_flags & (SAVE_FLAG_SAVED | SAVE_FLAG_AUTO_SAVE_OFF)) && pending_request_get_jp())) {
                id1 = 0x1136;
                text = GetLocalizedString(TEXT_SAVE_FAILED_AUTOSAVE_OFF);
            } else {
                switch (g_save_menu_screen) {
                case SAVE_SCREEN_ASK_FORMAT:
                    id1 = 0x113C;
                    id2 = TEXT_NO;
                    text = GetLocalizedString(TEXT_FORMAT_CARD_QUESTION);
                    break;
                case SAVE_SCREEN_NO_SAVE_FILE:
                    if (g_menu_system.is_loading) {
                        id1 = 0xBF9;
                        text = GetLocalizedString(TEXT_INSERT_CARD);
                        break;
                    }
                case SAVE_SCREEN_ASK_CREATE:
                    id1 = 0x113C;
                    id2 = TEXT_NO;
                    text = GetLocalizedString(TEXT_NO_SAVE_CREATE_QUESTION);
                    break;
                case SAVE_SCREEN_START_CHECK:
                case SAVE_SCREEN_CHECKS:
                    text = GetLocalizedString(TEXT_CHECKING_CARD);
                    break;
                case SAVE_SCREEN_START_FORMAT:
                case SAVE_SCREEN_FORMATS:
                    text = GetLocalizedString(TEXT_FORMATTING);
                    break;
                case SAVE_SCREEN_START_CREATE:
                case SAVE_SCREEN_CREATES:
                    text = GetLocalizedString(TEXT_CREATING_SAVE_FILE);
                    break;
                case SAVE_SCREEN_FORMAT_FAILED:
                    id1 = 0x1136;
                    text = GetLocalizedString(TEXT_FORMAT_FAILED);
                    break;
                case SAVE_SCREEN_CREATE_FAILED:
                    id1 = 0x1136;
                    text = GetLocalizedString(TEXT_SAVE_FAILED);
                    break;
                case SAVE_SCREEN_CARD_REMOVED:
                    text = GetLocalizedString(TEXT_CARD_REMOVED_AUTOSAVE_OFF);
                    id1 = g_modal_state.countdown ? 0 : 0x1136;
                    break;
                case SAVE_SCREEN_NO_SPACE:
                    if (g_menu_system.is_loading) {
                        id1 = 0xBF9;
                        text = GetLocalizedString(TEXT_INSERT_CARD);
                    } else if (g_menu_panel_active) {
                        id1 = 0x113C;
                        id2 = TEXT_NO;
                        sprintf(buf, g_str_message_format, GetLocalizedString(TEXT_CARD_FULL), 1, 1,
                                      GetLocalizedString(TEXT_CONTINUE_ANYWAY));
                        text = buf;
                    } else {
                        id1 = 0x113C;
                        sprintf(buf, g_str_message_format, GetLocalizedString(TEXT_CARD_FULL), 1, 1,
                                      GetLocalizedString(TEXT_CONTINUE_ANYWAY));
                        text = buf;
                        if (g_menu_panel_flag)
                            id1 = 0x113B;
                    }
                    break;
                case SAVE_SCREEN_SAVE_FAILED:
                    text = GetLocalizedString((!g_menu_panel_active && menu_is_confirm_pending()) ? TEXT_SAVE_FAILED_AUTOSAVE_OFF : TEXT_SAVE_FAILED);
                    id1 = 0x1136;
                    break;
                case SAVE_SCREEN_LOAD_FAILED:
                    id1 = 0x1136;
                    text = GetLocalizedString(TEXT_LOAD_FAILED);
                    break;
                case SAVE_SCREEN_ASK_NO_CREATE:
                    id1 = 0x113C;
                    id2 = TEXT_NO;
                    sprintf(buf, g_str_message_format, GetLocalizedString(TEXT_NO_SAVE_WARNING), 1, 1,
                                  GetLocalizedString(TEXT_CONTINUE_ANYWAY));
                    text = buf;
                    break;
                case SAVE_SCREEN_ASK_NO_FORMAT:
                    id1 = 0x113C;
                    id2 = TEXT_NO;
                    text = GetLocalizedString(TEXT_CARD_UNFORMATTED_CONTINUE_QUESTION);
                    break;
                case SAVE_SCREEN_NO_CARD:
                case SAVE_SCREEN_LOOKS_FOR_CARD:
                    if (g_menu_panel_active && !g_menu_system.is_loading) {
                        id1 = 0x113C;
                        id2 = TEXT_NO;
                        text = GetLocalizedString(TEXT_NO_CARD_CONTINUE_QUESTION);
                    } else if (g_menu_panel_flag) {
                        id1 = 0x113C;
                        text = GetLocalizedString(TEXT_NO_CARD_CONTINUE_QUESTION);
                    } else if (g_menu_system.is_loading) {
                        id1 = 0xBF9;
                        text = GetLocalizedString(TEXT_INSERT_CARD);
                    } else {
                        id1 = 0xBF9;
                        text = GetLocalizedString(TEXT_NO_CARD);
                    }
                    break;
                case SAVE_SCREEN_INSERT_GAME_CARD:
                    id1 = 0xBF9;
                    text = GetLocalizedString(TEXT_INSERT_CARD);
                    break;
                default:
                    show = 0;
                    break;
                }
            }
            if (show) {
                memset(&tmp, 0, sizeof(tmp));
                tmp.height = g_screen_height;
                tmp.unk_004 = 0x60;
                tmp.unk_006 = 0x1A0;
                tmp.unk_008 = 0x100;
                tmp.f0_a = 0x68;
                tmp.unk_010 = 16;
                tmp.flags = 1;
                box = tmp;
                level_forward_draw_args_jp(&box, 0x80F0F0F0, text, 1, 1, -1, 0,
                              id1 ? GetLocalizedString(id1) : 0, id2 ? GetLocalizedString(id2) : 0, 0);
            }
        }
        break;
    }
    case MESSAGE_60HZ: {
        float fade;
        int textColor, promptColor, id;

        fade = 1.0f - g_modal_state.countdown * PER_SEC(2);
        box = g_message_box_secondary;
        gfx_draw_rounded_box(0x64, 0x12C, 0x60, 0x1A0, (int)(fade * 80.0f), 0x40404);
        textColor = FastTweenColor(g_message_text_color_a, g_message_text_color_b, fade);
        promptColor = FastTweenColor(0x20FFFF, 0x8020FFFF, fade);
        switch (g_modal_state.phase) {
        case 0:
        case 1:
            text_draw_centered_small(0xCA, 0x118, promptColor, GetLocalizedString(0x113C), -1);
            text_draw_centered_small(0x135, 0x118, promptColor, GetLocalizedString(TEXT_NO), -1);
            id = 0xE4D;
            break;
        case 2:
            text_draw_centered_small(0xCA, 0x118, promptColor, GetLocalizedString(0x113C), -1);
            text_draw_centered_small(0x135, 0x118, promptColor, GetLocalizedString(TEXT_NO), -1);
            id = 0xE4E;
            break;
        case 3:
            text_draw_centered_small(0x100, 0x118, promptColor, GetLocalizedString(0x1136), -1);
            id = 0xE4F;
            break;
        default:
            id = 0;
            break;
        }
        if (id)
            text_print_window_unit_scale_jp(&box, textColor, GetLocalizedString(id), -1, GetEffectTextureDescriptor_jp(1), g_font_glyphs_label_jp);
        break;
    }
    case MESSAGE_QUESTION: {
        char *icon1, *icon2, *message;

        FontSetWindow(&box, 0xF0, 0x1E0, 0x60, 0x1A0, 0x100,
                      (int)(g_hud_scale * 100.0f + 0.5f), 16, 3);
        icon1 = g_message_panel_icon_a;
        if (!icon1)
            icon1 = GetLocalizedString(0x113C);
        icon2 = g_message_panel_icon_b;
        if (!icon2)
            icon2 = GetLocalizedString(TEXT_NO);
        message = g_message_panel_text;
        if (!message)
            message = GetLocalizedString(TEXT_QUIT_YOUR_GAME_QUESTION);
        level_forward_draw_args_jp(&box, 0x80F0F0F0, message, 1, 1, -1, 0, icon1, icon2, g_message_panel_extra);
        break;
    }
    case MESSAGE_NOTICE: {
        char *icon1, *message;

        FontSetWindow(&box, 0xF0, 0x1E0, 0x60, 0x1A0, 0x100,
                      (int)(g_hud_scale * 100.0f + 0.5f), 16, 3);
        icon1 = g_message_panel_icon_a;
        if (!icon1)
            icon1 = GetLocalizedString(0x113C);
        message = g_message_panel_text;
        if (!message)
            message = GetLocalizedString(TEXT_QUIT_YOUR_GAME_QUESTION);
        level_forward_draw_args_jp(&box, 0x80F0F0F0, message, 1, 1, -1, 0, icon1, 0, g_message_panel_extra);
        break;
    }
    case MESSAGE_PROGRESSIVE: {
        int enabled;
        char *icon1;
        float k, sc, h;
        int n;
        MessageBoxPrimary *pb;

        do { k = 100.0f; sc = g_hud_scale; h = 0.5f; } while (0);
        pb = &box;
        n = 3;
        enabled = 1;
        FontSetWindow(pb, 0xF0, 0x1E0, 0x60, 0x1A0, 0x100,
                      (int)(sc * k + h), 16, n);
        switch (g_modal_state.phase) {
        case 0:
            break;
        case 1: {
            char *icon2;

            icon1 = GetLocalizedString(0x1136);
            icon2 = GetLocalizedString(TEXT_CANCEL);
            sprintf(buf2, GetLocalizedString(TEXT_SCREEN_MODE_TEST), 15);
            level_forward_draw_args_jp(&box, 0x80F0F0F0, buf2, enabled, enabled, -1, 0, icon1, icon2, 0);
            break;
        }
        case 2:
            break;
        case 3:
            g_modal_state.input_delay = g_modal_state.elapsed / 60 + 1;
            sprintf(buf2, g_str_message_format_two, GetLocalizedString(TEXT_PROGRESSIVE_SCAN_QUESTION), GetLocalizedString(TEXT_CHANGE_WILL_REVERT_IN),
                          g_modal_state.input_delay, GetLocalizedString(TEXT_SECONDS));
            icon1 = GetLocalizedString(0x113C);
            level_forward_draw_args_jp(&box, 0x80F0F0F0, buf2, enabled, enabled, -1, 0, icon1,
                          GetLocalizedString(TEXT_NO), 0);
            break;
        }
        break;
    }
    }
    DoGifPaging();
}
