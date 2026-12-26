#include "common.h"
#include "structs/draw.h"
#include "structs/gs_packet.h"
#include "enums/game_mode.h"
#include "structs/hero.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/moby.h"

/* Incomplete-array views: the macro form (lui plus low half in ordinary flow, one $gp
   instruction in a delay slot), which is how retail reaches these resident words. */
extern int g_draw_enable_mask[] MACRO_ADDR;
extern int g_loaded_vu1_program[] MACRO_ADDR;
extern int g_current_game_mode[] MACRO_ADDR;
extern float g_screen_fade[] MACRO_ADDR;
extern float g_screen_flash_alpha[] MACRO_ADDR;

extern char *g_sky_shell_pointer[] MACRO_ADDR;
extern int g_world_draw_callback_count[] MACRO_ADDR, g_overlay_draw_callback_count[] MACRO_ADDR, g_early_draw_callback_count[] MACRO_ADDR;
extern int g_late_draw_callback_count[] MACRO_ADDR, g_final_draw_callback_count[] MACRO_ADDR;
extern int g_screen_tint_params[] SDATA(D_001A8770);
extern char g_water_vu_program[];
extern unsigned short g_water_vu_data_size NOT_SDA;
extern int g_debug_position_overlay_enabled NOT_SDA;
extern unsigned long g_debug_overlay_pad_buttons NOT_SDA;
extern float ref_0027BD70_03[];
extern char g_debug_hero_position_format[], ref_0027BD70_05[];
extern int g_screen_height[] MACRO_ADDR;
extern int g_underwater_tint_enabled NOT_SDA;
extern unsigned char g_clear_color_r[] MACRO_ADDR, g_clear_color_g[] MACRO_ADDR;
extern unsigned char g_clear_color_b[] MACRO_ADDR, g_clear_color_a[] MACRO_ADDR;
extern int g_screen_tint_flag_a __attribute__((sda)), g_screen_tint_flag_b __attribute__((sda));
extern char g_gfx_dma_chain_buffer[];
extern int g_is_pal_video[] MACRO_ADDR;
extern float g_draw_frame_time_ratio[] MACRO_ADDR;
extern char g_tfrag_patch_input[], g_shrub_render_data[];
extern int g_occl_fallback_mode[] MACRO_ADDR;

extern void SetupGifPaging(int);
extern void append_dma_tag(int);
extern void gfx_draw_screen_tint_step(void *);
extern double __extendsfdf2(float);
extern int sprintf(char *, char *, ...);
extern void LightShrubs(void *);
extern void UpdateOcclusion(void);
extern void draw_sky(void);
extern void DrawTfrag(void);
extern void DrawTies(void);
extern void gfx_run_early_draw_callbacks(void);
extern void VU1_gsRegsNormal(void);
extern void DrawShrubs(void);
extern void gfx_run_late_draw_callbacks(void);
extern void gfx_render_object_preview_to_texture(void);
extern void gfx_run_world_draw_callbacks(void);
extern void DrawLensFlare(void);
extern void DrawLightQuads(void);
extern void PartProc(void);
extern void gfx_run_overlay_draw_callbacks(void);
extern void DrawGlowSprites(void);
extern void gfx_run_final_draw_callbacks(void);
extern void hud_draw_reticle_and_markers(void);
extern void gfx_queue_first_strip_packet(void);
extern void DrawLetterboxBars(void);
extern void DrawSubtitleBox(void);
extern void DrawSubtitles(void);
extern void gfx_draw_screen_stripe_effect(void);
extern void PatchTfragGifs(void);
extern void LightTies(void);
extern void PatchTieGifs(void);
extern void patch_shrub_gifs(void);

/* Draws one whole frame: all the game layers, the overlays, the subtitles and the fade effects, in order. */
void RenderFrame(void)
{
    char text[64];
    float ticks;

    if (!g_sky_shell_pointer[0] || *(short *)(g_sky_shell_pointer[0] + 4) ||
        ((g_draw_enable_mask[0] ^ DRAW_SKY) & DRAW_SKY))
        clear_large_picture(0);
    update_camera_view_matrices();
    update_moby_blend_slots();
    UpdateOcclusion();
    ResetGsRegisters();
    g_loaded_vu1_program[0] = VU_PROGRAM_NONE;
    if (g_sky_shell_pointer[0] && (g_draw_enable_mask[0] & DRAW_SKY))
        draw_sky();
    if (g_draw_enable_mask[0] & DRAW_TFRAGS)
        DrawTfrag();
    append_dma_tag(CHAIN_PART_DONE(CHAIN_TFRAGS));
    if (g_draw_enable_mask[0] & DRAW_TIES)
        DrawTies();
    append_dma_tag(CHAIN_PART_DONE(CHAIN_TIES));
    if (g_early_draw_callback_count[0]) {
        vu1_gs_regs_alt();
        SetupGifPaging(1);
        gfx_run_early_draw_callbacks();
        DoGifPaging();
        VU1_gsRegsNormal();
    }
    if (g_draw_enable_mask[0] & DRAW_SHRUBS)
        DrawShrubs();
    append_dma_tag(CHAIN_PART_DONE(CHAIN_SHRUBS));
    if (g_screen_tint_params[0])
        gfx_draw_screen_tint_step(g_screen_tint_params);
    if (g_late_draw_callback_count[0]) {
        vu1_gs_regs_alt();
        SetupGifPaging(1);
        gfx_run_late_draw_callbacks();
        DoGifPaging();
        VU1_gsRegsNormal();
    }
    if (g_draw_enable_mask[0] & DRAW_MOBYS) {
        if (g_current_game_mode[0] == GAME_MODE_CUTSCENE)
            gfx_render_object_preview_to_texture();
        else
            DrawMobys();
    }
    append_dma_tag(CHAIN_PART_DONE(CHAIN_MOBYS));
    SetupGifPaging(0);
    if ((g_draw_enable_mask[0] & DRAW_EFFECTS) && g_loaded_vu1_program[0] != VU_PROGRAM_MOBYS) {
        VU1_addDataRef(g_water_vu_program, g_water_vu_data_size);
        g_loaded_vu1_program[0] = VU_PROGRAM_MOBYS;
    }
    if (g_draw_enable_mask[0] & DRAW_EFFECTS) {
        vu1_gs_regs_alt();
        if (g_world_draw_callback_count[0])
            gfx_run_world_draw_callbacks();
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
        DrawLensFlare();
        vu1_gs_regs_alt();
        DrawLightQuads();
        VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_EDGE);
        vu1_gs_regs_alt();
        FlushCache(0);
        PartProc();
        g_loaded_vu1_program[0] = VU_PROGRAM_PARTS;
        if (g_overlay_draw_callback_count[0]) {
            vu1_gs_regs_alt();
            gfx_run_overlay_draw_callbacks();
        }
        DrawGlowSprites();
        if (g_final_draw_callback_count[0]) {
            vu1_gs_regs_alt();
            gfx_run_final_draw_callbacks();
        }
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
        hud_draw_reticle_and_markers();
    }
    gfx_queue_first_strip_packet();
    vu1_gs_regs_alt();
    if ((g_draw_enable_mask[0] & (DRAW_HUD | DRAW_LETTERBOX)) && !game_mode_is_requested(GAME_MODE_MENU)) {
        VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_ALWAYS);
        DrawLetterboxBars();
        if (g_draw_enable_mask[0] & DRAW_HUD) {
            level_run_callbacks_and_draw();
            hud_update_record_handlers();
            DrawSubtitleBox();
        }
    }
    if (g_current_game_mode[0] == GAME_MODE_CUTSCENE)
        DrawSubtitles();
    if (g_debug_position_overlay_enabled && (g_debug_overlay_pad_buttons & 5) == 5) {
        sprintf(text, g_debug_hero_position_format,
            __extendsfdf2(g_hero.motion.pos[0]),
            __extendsfdf2(g_hero.motion.pos[1]),
            __extendsfdf2(g_hero.motion.pos[2]));
        text_draw_medium(24, g_screen_height[0] - 54, 0x80F0F0F0L, text, -1);
        sprintf(text, ref_0027BD70_05,
            __extendsfdf2(ref_0027BD70_03[80]),
            __extendsfdf2(ref_0027BD70_03[81]),
            __extendsfdf2(ref_0027BD70_03[82]));
        text_draw_medium(24, g_screen_height[0] - 40, 0x80F0F0F0L, text, -1);
    }
    DoGifPaging();
    if (g_draw_enable_mask[0] & DRAW_OVERLAYS) {
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
        if (g_underwater_tint_enabled)
            gfx_set_clear_color_packet(g_clear_color_r[0], g_clear_color_g[0], g_clear_color_b[0], g_clear_color_a[0]);
        if (g_screen_fade[0] > 0.0f) {
            if (g_screen_fade[0] > 1.0f)
                g_screen_fade[0] = 1.0f;
            gfx_set_clear_color_packet(0, 0, 0, FloatToInt(g_screen_fade[0] * 128.0f));
        }
        if (g_screen_flash_alpha[0] > 0.0f) {
            if (g_screen_flash_alpha[0] > 1.0f)
                g_screen_flash_alpha[0] = 1.0f;
            gfx_set_clear_color_packet(255, 255, 255, FloatToInt(g_screen_flash_alpha[0] * 128.0f));
        }
        if (g_screen_tint_flag_a && g_screen_tint_flag_b)
            gfx_draw_screen_stripe_effect();
    }
    VU0_loadMicroProgram(g_gfx_dma_chain_buffer);
    FlushCache(0);
    ticks = IntToFloat(((int)T1_COUNT));
    g_draw_frame_time_ratio[0] = ticks * (g_is_pal_video[0] ? (1.0f / 11520.0f) : (1.0f / 9600.0f));
    VU1_syncChain(CHAIN_TFRAGS);
    if (g_draw_enable_mask[0] & DRAW_TFRAGS) {
        LightTfrags(g_tfrag_patch_input);
        PatchTfragGifs();
    }
    VU1_syncChain(CHAIN_TIES);
    if (g_draw_enable_mask[0] & DRAW_TIES) {
        LightTies();
        PatchTieGifs();
    }
    VU1_syncChain(CHAIN_SHRUBS);
    if (g_draw_enable_mask[0] & DRAW_SHRUBS) {
        LightShrubs(g_shrub_render_data);
        patch_shrub_gifs();
    }
    VU1_syncChain(CHAIN_MOBYS);
    if (g_draw_enable_mask[0] & DRAW_MOBYS)
        PatchMobyGifs();
    UpdateFog();
    g_occl_fallback_mode[0] = 0;
}
