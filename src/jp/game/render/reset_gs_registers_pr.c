#include "common.h"
#include "enums/text_id.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "structs/draw.h"
#include "structs/gs_packet.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "globals/screen_width.h"

extern void FontSetWindow(void *window, int y_min, int y_max, int x_min, int x_max, int x_anchor, int y_start,
    int line_height, int flags);
extern void *GetLocalizedString(int string_id);
extern int text_draw_centered_small_l00_jp(int, int y, u64 style, void *text, int length);
extern void ref_JP_002813E0_00(int, int y, u64 style, void *text, int length);
extern void ref_JP_002813E0_01(void *layout, u64 style, void *text, int length);

/* Rotated sprite construction follows RAC1 draw.c (GPL-3.0). */
typedef struct { unsigned int tag, addr, vif0, vif1; } QuadDmaTag;
union QuadCursor { QuadDmaTag *tag; int *words; unsigned char *bytes; int addr; };
extern union QuadCursor g_dma_packet_cursor __attribute__((sda));

/* Write the measured GS privileged 64-bit register configuration in order. */
typedef unsigned long long GsRegisterValue;

extern GsRegisterValue g_gs_display_regs[3];

/* Scalar GS setup wrapper; pinned standard integer arguments and helper calls. */
extern void gfx_build_screen_sprite_packet(int width, int height, int address, int mode);

extern void VU1_addGSregister(unsigned int reg, unsigned long value);

extern void DrawCenteredCaptureBackground(int width, int height);

/* Qwen draft (branch qwen/autonomy, 00dc80b4), checked by tools/check.py */
/* Wrapper function that calls gfx_append_draw_list_header and returns.
 * Stack frame is used only to save/restore the return address (ra).
 * The function follows standard MIPS ABI conventions:
 * - addiu sp,sp,-0x10 allocates 16 bytes on the stack
 * - sd ra,0x(sp) saves the return address
 * - jal calls the external helper
 * - delay slot is a nop
 * - ld ra,0x(sp) restores the return address
 * - jr ra returns to caller
 * - _addiu sp,sp,0x10 deallocates stack
 */
void gfx_call_sync_helper(void);

/* Qwen draft (branch qwen/autonomy, b9c5326c), checked by tools/check.py */
void menu_draw_pause_panels(int);

/* Family 489bf28ebf58470c (120 B, 2 placements): call every registered
 * callback with its paired argument, bounded by a resident count word.
 *
 * The three resident globals are reached with `lui`+`lw` / `lui`+`addiu`
 * pairs that the ASSEMBLER macro expands from a single RTL insn; this only
 * happens when the externs carry the `sda` attribute (SYMBOL_REF_FLAG), which
 * suppresses gcc's HIGH/LO_SUM address split.  Without it the compiler keeps
 * the `%hi` in an extra callee-saved register and the body is 3 words long.
 */
typedef void (*fn_t)(int);

extern int g_final_draw_callback_count_l02 __attribute__((sda));

   /* resident callback count */
extern fn_t g_final_draw_callbacks_l02[] __attribute__((sda));

 /* callback table        */
extern int g_final_draw_callback_args_l02[] __attribute__((sda));

extern int g_screen_offset_x __attribute__((sda));

extern int g_screen_offset_y __attribute__((sda));

extern void gfx_append_flat_quad_packet(void *v, void *x);

/* Set up aligned GS buffer state and emit pinned register/clear helper calls; source identity and matching require complete-unit qualification */

extern unsigned int menu_get_second_value(void);
extern void clear_large_picture(int);
extern int g_draw_enable_mask __attribute__((sda));
extern void RenderFrame(void);
extern void menu_draw_pause_panels(int);
extern void menu_draw_message_panel(void);

/* SetupGifPaging: defined in gfx_draw_screen_tint_step.c. */

extern int g_world_draw_callback_count[] __attribute__((sda));
extern fn_t g_world_draw_callbacks[];
extern int g_world_draw_callback_args[];

extern int g_early_draw_callback_count[] __attribute__((sda));
extern fn_t g_early_draw_callbacks[];
extern int g_early_draw_callback_args[];

extern int g_late_draw_callback_count[] __attribute__((sda));
extern fn_t g_late_draw_callbacks[];
extern int g_late_draw_callback_args[];

extern int g_overlay_draw_callback_count[] __attribute__((sda));
extern fn_t g_overlay_draw_callbacks[];
extern int g_overlay_draw_callback_args[];

extern int g_final_draw_callback_count[] __attribute__((sda));
extern fn_t g_final_draw_callbacks[] __attribute__((sda));
extern int g_final_draw_callback_args[] __attribute__((sda));

  /* argument table        */

extern int g_text_pulse_counter;

extern unsigned char g_display_mode_flag __attribute__((sda));

/* Subtitle layout and window path adapted from OpenRAC/rac1-decomp src/game/draw.c's
 * draw_subtitles (GPL-3.0). D_001A7340 is RAC1's g_screen_extent: retail reads its
 * second word as an offset from this base, a two-word load that reorg leaves out of
 * the delay slot. Retail reads the language byte twice, so it is declared volatile. */
typedef struct { short start, end, text[6]; } SubtitleRecord;
extern ScenePlaybackState g_scene_playback_state;
extern volatile unsigned char g_language[] __attribute__((sda));
extern unsigned char g_toggle_option_b[] __attribute__((sda));
extern ScreenWidth g_screen_width __attribute__((sda));
extern unsigned char g_str_pulsing_window_text[];
extern unsigned int strlen(unsigned char *);
extern void gfx_draw_rounded_box(int, int, int, int, int, int);

/* Shows the subtitle that matches the current time, as plain text or in a dark box. */
void DrawSubtitles_jp(void)
{
    SubtitleRecord *p;
    int idx;
    if (!(unsigned char *)g_scene_playback_state.buffer) return;
    idx = 0;
    if ((unsigned int)(g_language[0] - 2) < 4) idx = g_language[0] - 1;
    for (p = (SubtitleRecord *)(unsigned char *)g_scene_playback_state.buffer; p->start >= 0; ++p) {
        if (g_scene_playback_state.frame < p->start) continue;
        if (p->end < g_scene_playback_state.frame) continue;
        if (!g_toggle_option_b[0] && ((unsigned char *)g_scene_playback_state.buffer)[p->text[idx]] != '*') continue;
        if (((unsigned char *)g_scene_playback_state.buffer)[p->text[idx]] == '*') {
            int y = 0x40;
            int alpha = 0xB0000000;
            unsigned char *str;
            if (((unsigned char *)g_scene_playback_state.buffer)[p->text[idx] + 1] != '*') y = g_screen_width.height - 0xC8;
            else if (g_display_mode_flag) y = 0x18;
            if (p->end - g_scene_playback_state.frame < 0x12)
                alpha = (int)(p->end - (long)(g_scene_playback_state.frame - 1)) << 27;
            else if (g_scene_playback_state.frame - p->start < 0x12)
                alpha = (int)(g_scene_playback_state.frame - (long)(p->start - 1)) << 27;
            str = (unsigned char *)g_scene_playback_state.buffer + p->text[idx];
            if (str[1] != '*')
                text_draw_centered_small_l00_jp(0x100, 0xD0, alpha | 0xE0E0E0, str, -1);
            else
                ref_JP_002813E0_00(0x20, y, alpha | 0xE0E0E0, str, -1);
        } else {
            unsigned short win[16];
            short w, h;
            int hw, hh;
            int extent = g_screen_width.height;
            FontSetWindow(win, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          g_display_mode_flag ? extent - 0x36 : extent - 0x64, 0x12, 7);
            ref_JP_002813E0_01(win, 0x80B0B0B0UL, &((unsigned char *)g_scene_playback_state.buffer)[p->text[idx]], -1);
            win[5] -= 4;
            w = win[6];
            h = win[7];
            hh = (h >> 1) + 5;
            hw = (w >> 1) + 10;
            if ((short)win[5] + hh > g_screen_width.height - 0x14)
                win[5] = g_screen_width.height - ((h >> 1) + 0x19);
            gfx_draw_rounded_box((short)win[5] - hh, (short)win[5] + hh, 0x100 - hw, 0x100 + hw, 0x60, 0x40404);
            win[9] &= ~4;
            if (strlen(&((unsigned char *)g_scene_playback_state.buffer)[p->text[idx]]) < 0x96)
                ref_JP_002813E0_01(win, 0x80B0B0B0UL, &((unsigned char *)g_scene_playback_state.buffer)[p->text[idx]], -1);
            else
                ref_JP_002813E0_01(win, 0x80B0B0B0UL, g_str_pulsing_window_text, -1);
            return;
        }
    }
}

/* Adapted from OpenRAC/rac1-decomp src/game/draw.c's emit_textured_rectangle (GPL-3.0).
 * RAC2 writes a 16-word GS packet with a per-vertex colour, a closing (5, 0) pair and
 * z in the top of each XYZ word; the CLAMP word is built up in retail's OR order. */

/* Adapted from OpenRAC/rac1-decomp src/game/draw.c's append_rotated_sprite_quad,
 * itself adapted from Lombyte src/rendering/append_rotated_sprite_quad.c
 * (GPL-3.0). RAC2 ends the packet with a zero word. */

extern void gfx_draw_colored_rectangle(int a, int b, int c, int d, unsigned long e);

extern void gfx_draw_colored_rectangle(int a, int b, int c, int d, unsigned long e);
