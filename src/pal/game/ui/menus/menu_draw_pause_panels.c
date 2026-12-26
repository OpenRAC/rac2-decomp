#include "names.h"
/* func_002CBC58 (2,100 bytes, 28 places): draws the pause-menu panels. -G8 sibling of 002C7748.c.
 * The crop arithmetic follows the renderer in RAC1's src/game/pause.c.
 * Retail keeps `panels` zero from the entry and selects the page's list with movn. gcse's constant
 * propagation would fold that entry zero into a conditional move formed by the jump pass after
 * cse1 (movz, 2092 bytes), so the selection has to stay a branch until gcse is over:
 *   panels = page->panels; panels = (T)((char *)panels + none);
 * `none` is a set-once zero (allowed by owner ruling, 9 November 2026). The arm is two insns for
 * the first jump pass; cprop turns the add into a no-op, the jump pass before cse2 (the only one
 * that deletes dead sets, jump.c after_regscan) leaves one insn and forms the cmov there.
 * The g_pause_page_third arm is empty: its test leaves retail's dead load of D_001AB910.
 * The bounds loop reads the page after the D_001AA450[j] test through a loop-local `st`, which
 * gives retail's beqz slot and preheader order.
 */
#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

typedef struct PanelCBC58 PanelCBC58;
struct PanelCBC58 {
    int unused;
    int (*draw)(PanelCBC58 *);
    int pad8[2];
    int flags, pad14;
    int x, y, width, height;
};
typedef struct { int x, y, width, height; } RectCBC58;
typedef struct { RectCBC58 bounds[14]; char padE0[12]; PanelCBC58 *panels[14]; } PauseMenuPage;
typedef struct {
    int mode, active;
    char pad8[12];
    PauseMenuPage *page;
    char pad18[8];
    void *buffer;
    char pad24[0x144];
    int field168, field16C;
    char pad170[0x50];
    float fade, step, target;
} PauseMenuState;
extern MenuSystem g_menu_system;
extern int g_screen_height, g_vram_display_address;
extern int g_pause_debug_flag_a __attribute__((sda));
extern volatile int g_pause_menu_busy_flag __attribute__((sda));
extern int g_pause_panel_enabled_flags[14] SDATA(D_001AA450);
extern int g_menu_panel_fill_color __attribute__((sda));
extern int g_pause_debug_flag_b __attribute__((sda));
extern int g_pause_second_pass_flag __attribute__((sda));
extern long g_quad_texture __attribute__((sda));
extern char g_pause_page_main[], g_pause_page_sixth[], g_pause_page_fifth[], g_pause_page_fourth[], g_pause_page_third[];
extern PanelCBC58 g_pause_panel_special;
extern char g_str_pause_debug_a[], g_str_pause_debug_b[];
extern PadState g_pad_combo_state;
extern void (*g_gif_paging_callback)(void) __attribute__((nosda));
extern void gfx_append_draw_list_buffer_tag(int);
extern void gfx_upload_image_to_gs_packets(void *, int, int);
extern void gfx_write_clear_color_packets(void);
extern void gfx_set_clear_color_packet(int,int,int,int);
extern void SetupGifPaging(int), DoGifPaging(void);
extern void hud_update_record_handlers_pal(void), level_run_callbacks_and_draw_pal(void), menu_draw_mission_screen_pal(void), menu_draw_list_screen_pal(void);
extern void VU1_addGSregister(int, long);
extern void DrawMobysSetup(void), mem_fill_scratch_area(void), mem_save_scratch_area(void);
extern void STUB_printf(void *);
extern int menu_set_clip_rect(PanelCBC58 *), menu_faded_picture_draw(PanelCBC58 *);
extern int menu_list_draw_pal(PanelCBC58 *), menu_picture_draw_pal(PanelCBC58 *);
extern void gfx_setup_screen_copy_draw_state(int,int,int,float);
extern void gfx_draw_screen_rect_with_depth(int,int,int,int,long,int,int);
extern void gfx_refresh_engine_and_view_pal(void);
extern void DrawTexturedQuad(int,int,int,int,int,int,int,int,long,long);
extern void mem_restore_scratch_area(void),PatchMobyGifs(void);
extern int tex_run_upload_and_setup(void);
extern void gfx_wait_for_dma_status_bits(unsigned long);
extern int FloatToInt(float);

/* Draws all the panels of the pause menu and fades the screen. */
void menu_draw_pause_panels_pal(int mode)
{
    PanelCBC58 **panels = 0;
    int none = 0;
    MenuSystem *state = &g_menu_system;
    int pass, i, j, x, y, w, h, lw, lh, result;
    int left, top, right, bottom, tw, th;
    float delta;
    gfx_append_draw_list_buffer_tag(0);
    gfx_upload_image_to_gs_packets(state->background, g_vram_display_address, g_screen_height << 11);
    if (!mode) {
    gfx_write_clear_color_packets();
    gfx_set_clear_color_packet(0,0,0,0x38);
    if (g_menu_system.state == 4 && state->page_frames) {
    if (g_pause_debug_flag_a) {
        void *page = state->current;
        if (page == g_pause_page_main) {
            SetupGifPaging(0); g_gif_paging_callback(); DoGifPaging(); return;
        }
        if (page == g_pause_page_sixth) {
            SetupGifPaging(0); hud_update_record_handlers_pal(); level_run_callbacks_and_draw_pal(); DoGifPaging(); return;
        }
        if (page == g_pause_page_fifth && !g_pause_menu_busy_flag) {
            SetupGifPaging(0); menu_draw_mission_screen_pal(); DoGifPaging();
        } else if ((PauseMenuPage *)g_menu_system.current == (void *)g_pause_page_fourth && !g_pause_menu_busy_flag) {
            SetupGifPaging(0); menu_draw_list_screen_pal(); DoGifPaging(); return;
        } else if ((PauseMenuPage *)g_menu_system.current == (void *)g_pause_page_third && !g_pause_menu_busy_flag) {
            ;
        }
    }
    VU1_addGSregister(0x47,0x5360B);
    if (g_menu_system.redraws) {
        DrawMobysSetup(); mem_fill_scratch_area(); mem_save_scratch_area();
    }
    if ((PauseMenuPage *)g_menu_system.current) {
        panels = ((PauseMenuPage *)g_menu_system.current)->panels;
        panels = (PanelCBC58 **)((char *)panels + none);
    }
    if ((g_pad_combo_state.held&(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1))==15 && ((int)g_pad_combo_state.pressed_unmasked&(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)))
        STUB_printf(g_str_pause_debug_a);
    for (j=0;j<14;j++) {
        PauseMenuState *st = (PauseMenuState *)&g_menu_system;
        if (g_pause_panel_enabled_flags[j]) {
            PauseMenuPage *pg = st->page;
            if (panels && panels[j]) {
                panels[j]->x = pg->bounds[j].x - pg->bounds[j].width/2;
                panels[j]->y = st->page->bounds[j].y - st->page->bounds[j].height/2;
                panels[j]->width = st->page->bounds[j].width;
                panels[j]->height = st->page->bounds[j].height;
                if (panels[j] == &g_pause_panel_special) panels[j]->height=256;
            }
        }
    }
    if ((g_pad_combo_state.held&(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1))==15 && ((int)g_pad_combo_state.pressed_unmasked&(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)))
        STUB_printf(g_str_pause_debug_b);
    for (pass=0;pass<2;pass++) {
        for (i=0;i<14;i++) {
            PanelCBC58 *p;
            if (!panels || !(p=panels[i]) || (p->flags&4) || !g_pause_panel_enabled_flags[i] || !p->draw) continue;
            if (!pass && !(p->flags&2)) continue;
            if (pass==1 && (p->flags&2)) continue;
            if (p->flags&1) { p->draw(p); continue; }
            x=p->x; y=p->y; w=p->width; h=p->height;
            lw=7; while ((1<<lw)<w) lw++;
            lh=7; while ((1<<lh)<h) lh++;
            while (lw+lh>=18) lh--;
            if ((panels[i]->draw == menu_set_clip_rect || panels[i]->draw == menu_faded_picture_draw ||
                 panels[i]->draw == menu_list_draw_pal || panels[i]->draw == menu_picture_draw_pal) && !(panels[i]->flags&8)) {
                gfx_setup_screen_copy_draw_state(lw,lh,0,1.0f);
                gfx_draw_screen_rect_with_depth(0,0,1<<lw,1<<lh,g_menu_panel_fill_color,0,0);
                result=panels[i]->draw(panels[i]);
                gfx_refresh_engine_and_view_pal();
            } else result=panels[i]->draw(panels[i]);
            VU1_addGSregister(0x42,0x8000000064L);
            VU1_addGSregister(0x47,0x43);
            if (result&1) continue;
            tw=1<<lw; th=1<<lh; left=0; right=tw; top=0; bottom=th;
            if (result&2) { right=w; bottom=h; }
            else if (result&8) {
                left=(right-w)/2;
                right-=left;
                left=left > -1 ? left : 0;
                top=(bottom-h)/2;
                bottom-=top;
                top=top > -1 ? top : 0;
                if (tw<right) right=tw;
                if (th<bottom) bottom=th;
            } else if (result&4) {
                if (w<h) { left=right/2-w*right/(h*2); right-=left; }
                else { top=bottom/2-h*bottom/(w*2); bottom-=top; }
            } else if (!(result&16)) continue;
            if (g_pause_debug_flag_b)
                DrawTexturedQuad(x,y,w,h,left,top,right-left,bottom-top,0x80808080L,g_quad_texture);
        }
        if (g_pause_second_pass_flag && !pass && g_menu_system.redraws) {
            mem_restore_scratch_area(); tex_run_upload_and_setup(); gfx_wait_for_dma_status_bits(16); PatchMobyGifs();
            g_menu_system.redraws=0; g_menu_system.unk_16C=0;
        }
    }
    gfx_write_clear_color_packets();
    if (g_menu_system.fade != g_menu_system.fade_target) {
        delta=g_menu_system.fade_target-g_menu_system.fade;
        if (delta>g_menu_system.fade_step) delta=g_menu_system.fade_step;
        else if (delta < -g_menu_system.fade_step) delta=-g_menu_system.fade_step;
        g_menu_system.fade+=delta;
    }
    if (g_menu_system.fade != 0.0f)
        gfx_set_clear_color_packet(0,0,0,FloatToInt(g_menu_system.fade*128.0f));
    VU1_addGSregister(0x42,0x8000000044L);
    VU1_addGSregister(0x47,0x5360B);
    }
    }
}
