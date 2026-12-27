#include "names.h"
#include "enums/text_id_pal.h"
/* menu_draw_message_panel_pal (3,472 bytes): the PAL copy of menu_draw_message_panel (src/game/ui/display/menu_draw_message_panel.c), the
 * HUD panel with eleven cases, with the release's text ids and its 50 Hz fade and countdown. Its first
 * accept test also passes while g_save_menu_flags & (SAVE_FLAG_SAVED | SAVE_FLAG_AUTO_SAVE_OFF) and menu_get_pending_value_pal() hold, as in the
 * release's func_00287018 copy. Same unit flags as the v1.01 copy (config/cflags.txt).
 */
#include "common.h"
#include "enums/message_mode.h"
#include "enums/save_screen.h"
#include "structs/menu.h"
#include "structs/gs_packet.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/save.h"
#include "globals/modal_state.h"
#include "globals/message_box_primary.h"

/* Near miss: menu_draw_message_panel (boot 0x2859C8, 3436 bytes, in every level too).

   What still differs: cases 9, 10 and 11, the FontSetWindow setup only.
     retail 9, 10: f1=100 v0=3 f0=g_hud_scale f2=0.5 | mul.s sw &box a1 a0=&box a2 add.s a3 t0 t1 cvt jal
     retail 11:    f1=100 f0=g_hud_scale f2=0.5 &box | mul.s s1=3 sw a0=&box a1 a2 add.s a3 ...
     this C:       &box and a0 are issued in the free ALU slots of the first cycles.

   What the sched2 dump (x.i.sched2 from tools/regalloc.py) shows. The r5900 issues 2 insns per cycle;
   a1..t1 are ready from cycle 1 and fill any free ALU slot, so retail's idle slots cannot come from
   priorities or operand order. Something holds the ALU work back: either a scheduling barrier in the
   block, or two insns that take issue slots and later vanish. add.s still has to follow mul.s by its
   latency in the same block, so a real block boundary between them is ruled out. A helper whose return
   value ends a block does not fit either: it moves cvt ahead of the arguments.

   Measured, all with this C otherwise unchanged. Rows are the same masked count as above:
   - Empty volatile asm (FORBIDDEN, diagnostic only): k = 100.0f; n = 3; sc = g_hud_scale; h = 0.5f;
     then the asm, then f = sc * k + h; and (int)f as the argument. Cases 9 and 10 become exact. Case 11,
     with k, sc, h, the asm, then enabled = 1 and (int)(sc * k + h), leaves 9 rows, first difference
     +0xBB0, so the model holds but no exact-bytes form was reached. Moving case 11's asm between sc and
     h gives 14 rows. Retail's order there fits a barrier between f0 and f2, which this source does not
     reproduce.
   - do { } while (0) around the same loads, or around the call (FORBIDDEN): 3444 bytes. The loop notes
     add a padding nop at a later label that retail lacks, and around the call they also change
     allocation across the function. A loop in these two positions does not fit retail.
   - No change, 36 rows before the case 11 fix or 32 after: const or volatile on g_hud_scale; an inline
     helper returning float; -fno-sched-interblock, -fno-sched-spec, -fno-rerun-loop-opt, -fno-force-mem,
     -frac2-qcopy, -frac2-keep-block-order; a dead-arm test before the call (it folds or dies before
     sched1).
   - Worse: the whole call as an inline helper (frame 0x4C0, &box no longer kept in a register, as
     FIXED_BASE_PLUS_P arguments are substituted); the (int) in a helper with a vanishing test (61 rows);
     separate statements for the sprintf text calls (53 rows).
   - Not found: a USE, CLOBBER or no-op move that survives to sched2 here. The dump has no no-op moves,
     and its only USE insns are the scheduler's own, after calls that end a block. The compiler's USE and
     CLOBBER emission sites were read; none was found to apply.

   Next: find the original construct that gives a barrier without an instruction or a loop note. The
   same rounding of g_hud_scale needs a barrier in circle_menu_init too, so a shared macro is possible.

   What made the difference while matching, for the next attempt:
   - every case keeps its own block-scoped variables (one shared `id` or `text`
     becomes one pseudo and drags every case into callee-saved registers), except
     case 11's `a`, which retail does share between its inner cases 1 and 3;
   - case 11's `enabled` gives the saved 1 in $s0 and the state-base ordering;
   - memset (memset) must return void *, strncpy (strncpy) char *
     and sprintf (sprintf) int: the call setting $v0 steers the next value
     to $v1 (local-alloc's anti-false-dependency rule), which fixed the box
     builders, case 2's first byte test and several argument orders at once;
   - the SPR base is a register variable (`spr`), not a folded constant;
   - `show = 1` precedes the f5C test in case 1 (it lands in the blez delay slot);
   - inner cases 2 and 21 assign id1 after the text call, 17/18/20 before it,
     which is what decides retail's cross-jumped tails;
   - the plain small extern g_menu_panel_flag under -G8 gives retail's $gp load in a
     delay slot and lui/lw elsewhere; g_message_panel_flags must be non-small (cc1 splits
     it, so its lui can sit in a delay slot on its own);
   - case 11's {0, 1, 2, 3} switch (0 and 2 just break) reproduces retail's
     decision tree; case 3's tail is text_draw_window_small's body inlined.
*/

extern ModalState g_modal_state;
extern MessageBoxPrimary g_message_box_primary;
extern MessageBoxPrimary g_message_box_secondary;
extern char g_str_message_text[];
extern char g_str_message_format[];
extern char g_str_message_format_two[];
extern char g_font_glyphs_small[];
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
extern int menu_get_pending_value_pal(void);
extern int g_save_menu_flags;
extern int sprintf(char *, const char *, ...);

#define SPR ((unsigned char *)0x70000000)

/* Draws the HUD message panel (save, load and confirm prompts) for the current modal mode, with PAL text ids and 50 Hz fade and countdown. */
void menu_draw_message_panel_pal(void)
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
        level_forward_draw_args(&box, 0x80F0F0F0, spr, 1, 1, -1, 1, GetLocalizedString(TEXT_CONTINUE), 0, 0);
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
            id = g_modal_state.countdown ? 0 : 0x1137;
            memset(&tmp, 0, sizeof(tmp));
            tmp.height = g_screen_height;
            tmp.unk_004 = 0x60;
            tmp.unk_006 = 0x1A0;
            tmp.unk_008 = 0x100;
            tmp.f0_a = 0x68;
            tmp.unk_010 = 0x10;
            tmp.flags = 1;
            box = tmp;
            level_forward_draw_args(&box, 0x80F0F0F0, p, 1, 1, -1, 0, id ? GetLocalizedString(id) : 0, 0, 0);
        }
        break;
    case MESSAGE_SAVE_FAILED:
        if (g_modal_state.elapsed > 0) {
            char *text;
            int id;

            text = GetLocalizedString(g_modal_state.saved_value ? 0xC15 : 0xC14);
            id = g_modal_state.countdown ? 0 : 0x1137;
            memset(&tmp2, 0, sizeof(tmp2));
            tmp2.height = g_screen_height;
            tmp2.unk_004 = 0x60;
            tmp2.unk_006 = 0x1A0;
            tmp2.unk_008 = 0x100;
            tmp2.f0_a = 0x68;
            tmp2.unk_010 = 0x10;
            tmp2.flags = 1;
            box = tmp2;
            level_forward_draw_args(&box, 0x80F0F0F0, text, 1, 1, -1, 0, id ? GetLocalizedString(id) : 0, 0, 0);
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
            if (autosave_failed_get() || ((g_save_menu_flags & (SAVE_FLAG_SAVED | SAVE_FLAG_AUTO_SAVE_OFF)) && menu_get_pending_value_pal())) {
                id1 = 0x1137;
                text = GetLocalizedString(TEXT_SAVE_FAILED_AUTOSAVE_OFF);
            } else {
                switch (g_save_menu_screen) {
                case SAVE_SCREEN_ASK_FORMAT:
                    id1 = 0x113C;
                    id2 = 0x1138;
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
                    id2 = 0x1138;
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
                    id1 = 0x1137;
                    text = GetLocalizedString(TEXT_FORMAT_FAILED);
                    break;
                case SAVE_SCREEN_CREATE_FAILED:
                    id1 = 0x1137;
                    text = GetLocalizedString(TEXT_SAVE_FAILED);
                    break;
                case SAVE_SCREEN_CARD_REMOVED:
                    text = GetLocalizedString(TEXT_CARD_REMOVED_AUTOSAVE_OFF);
                    id1 = g_modal_state.countdown ? 0 : 0x1137;
                    break;
                case SAVE_SCREEN_NO_SPACE:
                    if (g_menu_system.is_loading) {
                        id1 = 0xBF9;
                        text = GetLocalizedString(TEXT_INSERT_CARD);
                    } else if (g_menu_panel_active) {
                        id1 = 0x113B;
                        id2 = 0x1138;
                        sprintf(buf, g_str_message_format, GetLocalizedString(TEXT_CARD_FULL), 1, 1,
                                      GetLocalizedString(TEXT_CONTINUE_ANYWAY));
                        text = buf;
                    } else {
                        id1 = 0x113B;
                        sprintf(buf, g_str_message_format, GetLocalizedString(TEXT_CARD_FULL), 1, 1,
                                      GetLocalizedString(TEXT_CONTINUE_ANYWAY));
                        text = buf;
                        if (g_menu_panel_flag)
                            id1 = 0x113C;
                    }
                    break;
                case SAVE_SCREEN_SAVE_FAILED:
                    text = GetLocalizedString((!g_menu_panel_active && menu_is_confirm_pending()) ? 0xC15 : 0xC14);
                    id1 = 0x1137;
                    break;
                case SAVE_SCREEN_LOAD_FAILED:
                    id1 = 0x1137;
                    text = GetLocalizedString(TEXT_LOAD_FAILED);
                    break;
                case SAVE_SCREEN_ASK_NO_CREATE:
                    id1 = 0x113B;
                    id2 = 0x1138;
                    sprintf(buf, g_str_message_format, GetLocalizedString(TEXT_NO_SAVE_WARNING), 1, 1,
                                  GetLocalizedString(TEXT_CONTINUE_ANYWAY));
                    text = buf;
                    break;
                case SAVE_SCREEN_ASK_NO_FORMAT:
                    id1 = 0x113B;
                    id2 = 0x1138;
                    text = GetLocalizedString(TEXT_CARD_UNFORMATTED_CONTINUE_QUESTION);
                    break;
                case SAVE_SCREEN_NO_CARD:
                case SAVE_SCREEN_LOOKS_FOR_CARD:
                    if (g_menu_panel_active && !g_menu_system.is_loading) {
                        id1 = 0x113B;
                        id2 = 0x1138;
                        text = GetLocalizedString(TEXT_NO_CARD_CONTINUE_QUESTION);
                    } else if (g_menu_panel_flag) {
                        id1 = 0x113B;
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
                tmp.unk_010 = 0x10;
                tmp.flags = 1;
                box = tmp;
                level_forward_draw_args(&box, 0x80F0F0F0, text, 1, 1, -1, 0,
                              id1 ? GetLocalizedString(id1) : 0, id2 ? GetLocalizedString(id2) : 0, 0);
            }
        }
        break;
    }
    case MESSAGE_60HZ: {
        float fade;
        int textColor, promptColor, id;

        fade = 1.0f - g_modal_state.countdown * 0.04f;
        box = g_message_box_secondary;
        gfx_draw_rounded_box(0x64, 0x12C, 0x60, 0x1A0, (int)(fade * 80.0f), 0x40404);
        textColor = FastTweenColor(g_message_text_color_a, g_message_text_color_b, fade);
        promptColor = FastTweenColor(0x20FFFF, 0x8020FFFF, fade);
        switch (g_modal_state.phase) {
        case 0:
        case 1:
            text_draw_centered_small(0xCA, 0x118, promptColor, GetLocalizedString(TEXT_YES), -1);
            text_draw_centered_small(0x135, 0x118, promptColor, GetLocalizedString(TEXT_NO), -1);
            id = 0xE4D;
            break;
        case 2:
            text_draw_centered_small(0xCA, 0x118, promptColor, GetLocalizedString(TEXT_YES), -1);
            text_draw_centered_small(0x135, 0x118, promptColor, GetLocalizedString(TEXT_NO), -1);
            id = 0xE4E;
            break;
        case 3:
            text_draw_centered_small(0x100, 0x118, promptColor, GetLocalizedString(TEXT_CONTINUE), -1);
            id = 0xE4F;
            break;
        default:
            id = 0;
            break;
        }
        if (id)
            FontPrintWindow(&box, textColor, GetLocalizedString(id), -1, GetEffectTextureDescriptor(1), g_font_glyphs_small);
        break;
    }
    case MESSAGE_QUESTION: {
        char *icon1, *icon2, *message;

        FontSetWindow(&box, 0xF0, 0x1E0, 0x60, 0x1A0, 0x100,
                      (int)(g_hud_scale * 100.0f + 0.5f), 0x10, 3);
        icon1 = g_message_panel_icon_a;
        if (!icon1)
            icon1 = GetLocalizedString(TEXT_YES);
        icon2 = g_message_panel_icon_b;
        if (!icon2)
            icon2 = GetLocalizedString(TEXT_NO);
        message = g_message_panel_text;
        if (!message)
            message = GetLocalizedString(TEXT_QUIT_YOUR_GAME_QUESTION);
        level_forward_draw_args(&box, 0x80F0F0F0, message, 1, 1, -1, 0, icon1, icon2, g_message_panel_extra);
        break;
    }
    case MESSAGE_NOTICE: {
        char *icon1, *message;

        FontSetWindow(&box, 0xF0, 0x1E0, 0x60, 0x1A0, 0x100,
                      (int)(g_hud_scale * 100.0f + 0.5f), 0x10, 3);
        icon1 = g_message_panel_icon_a;
        if (!icon1)
            icon1 = GetLocalizedString(TEXT_YES);
        message = g_message_panel_text;
        if (!message)
            message = GetLocalizedString(TEXT_QUIT_YOUR_GAME_QUESTION);
        level_forward_draw_args(&box, 0x80F0F0F0, message, 1, 1, -1, 0, icon1, 0, g_message_panel_extra);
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
                      (int)(sc * k + h), 0x10, n);
        switch (g_modal_state.phase) {
        case 0:
            break;
        case 1: {
            char *icon2;

            icon1 = GetLocalizedString(TEXT_CONTINUE);
            icon2 = GetLocalizedString(TEXT_CANCEL);
            sprintf(buf2, GetLocalizedString(TEXT_SCREEN_MODE_TEST), 15);
            level_forward_draw_args(&box, 0x80F0F0F0, buf2, enabled, enabled, -1, 0, icon1, icon2, 0);
            break;
        }
        case 2:
            break;
        case 3:
            g_modal_state.input_delay = g_modal_state.elapsed / 50 + 1;
            sprintf(buf2, g_str_message_format_two, GetLocalizedString(TEXT_PROGRESSIVE_SCAN_QUESTION), GetLocalizedString(TEXT_CHANGE_WILL_REVERT_IN),
                          g_modal_state.input_delay, GetLocalizedString(TEXT_SECONDS));
            icon1 = GetLocalizedString(TEXT_YES);
            level_forward_draw_args(&box, 0x80F0F0F0, buf2, enabled, enabled, -1, 0, icon1,
                          GetLocalizedString(TEXT_NO), 0);
            break;
        }
        break;
    }
    }
    DoGifPaging();
}
