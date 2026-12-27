#include "common.h"
#include "structs/ui_pal.h"
#include "globals/view_params.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "globals/water_camera.h"
#include "globals/race_banner_keys_x.h"

extern void VU1_addGSregister(u32 final_word, u64 value);

#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HudDrawRaceBannerVars {
    /* 0x00 */ u8 pad_00[0x28C];
    /* 0x28C */ f32 turn;
    /* 0x290 */ u8 pad_290[0x104];
    /* 0x394 */ s32 unk_394;
} HudDrawRaceBannerVars;

/* hud_draw_race_banner_pal: the PAL copy of hud_draw_race_banner (src/levels/shared/ui/display/hud_draw_race_banner.c),
   with the same flags. PAL runs at 50 Hz, so the fade-in timeline is shorter: its 150-frame base is 125,
   every window bound goes through pal_frames, and the fade rates are 1/25 and 1/12 (v1.01: 1/30, 1/15).

   pal_frames is an inline function: the compiler integrates it with constant arguments substituted, so
   entry 4's bounds fold to 100, 124, 130 and 142 but keep the divide-by-zero check on the divisor, as in
   retail. The other entries' bounds are computed one at a time through j, from the window start kept
   in first; retail evaluates each argument afresh into one register. */
extern RaceBannerKeysX g_race_banner_keys_x, g_race_banner_keys_y, g_race_banner_keys_start, g_race_banner_keys_end;
extern int g_race_time_ticks __attribute__((sda));
extern UiState *g_ui_l04;
extern ViewParams g_view_params_l04;
extern float g_hud_scale_l04;
extern int g_is_pal_video;
extern int g_race_hud_mode;

/* Upstream's hud_coord (src/game/ui/display/hud_draw_timer_a.c), unchanged, with this level's display-mode global.
   The display-mode test has no effect on the result, but it is real: its load and compare go at
   flow2, after allocation, which leaves the saved but unused register ($s5, as in retail). */
static __inline__ int hud_coord(float value, float scale, float half, int active)
{
    float scaled = scale * value + half;
    int result = scaled;

    if (result != 0 && g_race_hud_mode == active)
        scaled = 1.0f;
    return result;
}
/* Typed interleaving (docs/build/compiler-notes.md, "Source methods shared with RAC1"): the same two
   integer and five float arguments, in the same order within each register bank. */
extern void gfx_draw_scaled_object_two_axes(int,float,int,float,float,float,float);
/* A 60 Hz frame count as PAL's 50 Hz one, rounded to nearest. */
static __inline__ int pal_frames(int n)
{
    return PAL_FRAMES(n);
}

/* Draws the race start banner: five fading markers and the side icons, timed from the race clock
   (PAL: 50 Hz timings). */
void hud_draw_race_banner_pal(Moby *controller)
{
    RaceBannerKeysX x = g_race_banner_keys_x;
    RaceBannerKeysX y = g_race_banner_keys_y;
    RaceBannerKeysX start = g_race_banner_keys_start;
    RaceBannerKeysX end = g_race_banner_keys_end;
    int colors[5];
    HudDrawRaceBannerVars *vars = controller->pvars;
    int frame,i,j,right,a,fade_in_end,fade_out_start,fade_out_end;
    int sprite,banner_sprite;
    float angle, sine, sign, left_x, inner_x;
    int one, top, off;
    if (controller->command==3 || controller->command==4 || controller->command==1 || controller->command==2) frame=125-vars->unk_394;
    else frame=g_race_time_ticks+125;
    if (!g_ui_l04) return;
    for(i=0;i<5;i++) {
        if(i==4) { a=pal_frames(120);fade_in_end=pal_frames(149);fade_out_start=pal_frames(156);fade_out_end=pal_frames(171); }
        else { int first; j=i*30; first=j; a=pal_frames(j); j=first+30; fade_in_end=pal_frames(j); j=first+30; fade_out_start=pal_frames(j); j=first+45; fade_out_end=pal_frames(j); }
        colors[i]=0;
        if(frame>=a && frame<fade_in_end) colors[i]=FastTweenColor(0,start.colors[i],(float)(frame-a)*0.04f);
        else if(frame>=fade_in_end && frame<fade_out_start && fade_in_end!=fade_out_start) colors[i]=start.colors[i];
        else if(frame>=fade_out_start && frame<fade_out_end) colors[i]=FastTweenColor(start.colors[i],end.colors[i],(float)(frame-fade_out_start)*0.083333336f);
        else if(frame>=fade_out_end) colors[i]=end.colors[i];
    }
    i=0;
    off=0x8710;
    angle=0.56217057f;
    sine=FastSin(angle);
    sine=sine/FastCos(angle);
    g_view_params_l04.fov=sine;
    UpdateViewContext();

    one=1;
    for(;i<2;i++) {
        if(i==0) {j=10;right=31;sign=1.0f;} else {j=498;right=478;sign=-1.0f;}
        left_x=(float)j;
        banner_sprite=image_table_find((char *)((u8 *)g_ui_l04 + off),58);
        top=hud_coord(120.0f,g_hud_scale_l04,0.5f,one);
        gfx_draw_scaled_object_two_axes(banner_sprite,(float)j,0x60442d00,(float)top,sign,1.0f,0.0f);
        sprite=image_table_find((char *)((u8 *)g_ui_l04 + off),59);
        top=hud_coord(120.0f,g_hud_scale_l04,0.5f,one);
        gfx_draw_scaled_object_two_axes(sprite,(float)j,0x55f0c070,(float)top,sign,1.0f,0.0f);
        sprite=image_table_find((char *)((u8 *)g_ui_l04 + off),60);
        gfx_draw_scaled_object_two_axes(sprite,left_x,0x55f0c070,(float)hud_coord(120.0f,g_hud_scale_l04,0.5f,one),sign,1.0f,0.0f);
        inner_x=(float)right;
        for(j=0;j<5;j++) {
            gfx_draw_scaled_object_two_axes(image_table_find((char *)g_ui_l04->images,61),inner_x,colors[j],(float)(g_is_pal_video?y.colors[j]:x.colors[j]),0.8f,0.8f,0.0f);
        }
        VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    }
    if(controller->state!=3) {
        float turn, ratio;
        turn=vars->turn;
        turn*=DEG_PER_SEC(30);
        ratio=FastSin(turn);
        ratio=ratio/FastCos(turn);
        g_view_params_l04.fov=ratio;
        UpdateViewContext();
    }
}
