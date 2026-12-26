#include "common.h"
#include "structs/draw.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "vector_math.h"
#include "game/moby.h"
#include "globals/scene_playback_state.h"
#include "globals/view_params.h"

#include "structs/memcard.h"
extern char g_str_transition_debug[];
extern ViewParams g_view_params;
typedef struct { char pad[0x64]; int variant; } SceneMenu;
extern SceneMenu g_hero_moby_default;
extern ScenePlaybackState g_scene_playback_state;
extern char *g_transition_effect_list MACRO_ADDR;
extern int g_frame_counter_3 MACRO_ADDR, g_transition_force_flag MACRO_ADDR;
extern int g_loaded_vu1_program __attribute__((sda));
extern float g_screen_fade MACRO_ADDR;
extern int g_screen_height;
extern void cam_build_view_transforms(void);
extern void SetupGifPaging(int);
extern void gfx_draw_overlay_quads(void);
extern void append_dma_tag(int);
extern void hud_draw_planet_name(int);
extern void ship_draw_engine_flames(void *);
extern void render_environment_mapped_object_pal(void *);
extern void part_draw_effect_records(void);
extern void STUB_printf(void *,int,int);
extern void ship_spawn_thruster_particles_pal(void *);

/* Renders the transition scene, its loading indicator and the final fade. */
void transition_render_scene_pal(void) {
    float saved_fov;
    char *object;
    int alpha;
    clear_large_picture(0);
    update_camera_view_matrices();
    update_moby_blend_slots();
    ResetGsRegisters();
    saved_fov = g_view_params.fov;
    g_loaded_vu1_program = VU_PROGRAM_NONE;
    if (saved_fov<0.62f) g_view_params.fov = 0.62f;
    UpdateViewContext();
    update_camera_view_matrices();
    cam_build_view_transforms();
    g_view_params.fov = saved_fov;
    UpdateViewContext();
    update_camera_view_matrices();
    if (g_hero_moby_default.variant==4) {
        SetupGifPaging(1);
        gfx_draw_overlay_quads();
        DoGifPaging();
    }
    DrawMobys();
    append_dma_tag(CHAIN_PART_DONE(CHAIN_MOBYS));
    SetupGifPaging(1);
    if (g_hero_moby_default.variant==4 && g_scene_playback_state.frame>60) {
        alpha = (g_scene_playback_state.frame-60)*2;
        if (alpha>128) alpha = 128;
        hud_draw_planet_name(alpha);
    }
    if (!g_transition_effect_list || *(short *)(g_transition_effect_list + 0xAA)==0xD54) {
        object = g_scene_playback_state.objects[0];
        if (*(unsigned char *)(object + 0x95)>16) {
            ship_draw_engine_flames(object);
            render_environment_mapped_object_pal(object);
            part_draw_effect_records();
        }
        else STUB_printf(g_str_transition_debug, *(unsigned char *)(object + 0x95), g_frame_counter_3);

    } else if (*(unsigned char *)((g_scene_playback_state.objects[0]) + 0x95)>16) part_draw_effect_records();
    if (g_transition_effect_list && ((unsigned short)(*(short *)(g_transition_effect_list + 0xAA)-0x128C)<2 || *(short *)(g_transition_effect_list + 0xAA)==0x1342)) ship_spawn_thruster_particles_pal(g_transition_effect_list);
    if ((unsigned int)(g_memcard_state.state-15)<2 || g_memcard_state.job==CARD_SAVE_GAME || g_transition_force_flag) {
        float y, angle;
        VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(4) | GS_DEPTH_ALWAYS);
        DrawTexturedQuad(0x2C, g_screen_height-0x60, 64, 64, 0, 0, 64, 64, 0x80808080ULL, GetEffectTextureDescriptor(3));
        y = (float)((g_screen_height-0x40)<<4);
        angle = (g_frame_counter_3%55)*-0.11423972994f;
        DrawRotatedSprite(1216.0f, y, 272.0f, 272.0f, angle, 64, 64, GetEffectTextureDescriptor(4));
        if ((unsigned int)(g_memcard_state.state-15)<2 || g_memcard_state.job==CARD_SAVE_GAME) g_transition_force_flag = 25;
        else g_transition_force_flag = g_transition_force_flag-1;
    }
    DoGifPaging();
    if (g_screen_fade>0.0f) {
        if (g_screen_fade>1.0f) g_screen_fade = 1.0f;
        gfx_set_clear_color_packet(0, 0, 0, FloatToInt(g_screen_fade*128.0f));
    }
    VU1_syncChain(CHAIN_MOBYS);
    PatchMobyGifs();
}
