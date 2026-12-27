#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "pvars/banner.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/render.h"

extern s32 g_level_frame_count_l18 __attribute__((sda));
extern s32 g_banner_x __attribute__((sda));
extern s32 g_banner_y __attribute__((sda));
extern s32 g_banner_pulse_color_a __attribute__((sda));
extern s32 g_banner_pulse_color_b __attribute__((sda));
extern f32 g_banner_angle_offset_base __attribute__((sda));
extern f32 g_banner_angle_speed_deg __attribute__((sda));
extern CameraSystem g_camera_l18;
extern void ribbon_init_emitters_pal(u8 *);
extern void banner_pick_table_vectors_pal(u8 *);
extern void ribbon_draw_with_bursts(u8 *);
extern void probe_place_at_height(u8 *);
extern void part_emit_fade_burst(u8 *);

/* Starts the banner object: on its first frame seeds the phase and copies its position, then
   every frame while it is live turns the frame counter into a phase over 60 frames, eases the
   rise and the two path samples from it, and queues the three updaters; finally hands the
   state's two coordinates to the shared mover. */
void banner_update_pal(Moby *moby) {
    BannerVars *vars = moby->pvars;
    f32 phase;
    f32 rise;
    s32 color_a;
    s32 color_b;
    s32 period;
    s32 banner_x;
    s32 banner_y;
    f32 to_camera[4];

    if (moby->state == 0) {
        vars->phase = math_random_angle();
        vec_copy(vars->position, moby->position);
        ribbon_init_emitters_pal(moby);
        moby_set_state(moby, 1, -1);
    }
    if (moby->in_view != 0) {
        period = 50;
        phase = IntToFloat(g_level_frame_count_l18 % period);
        rise = IntToFloat(50);
        phase = phase * (2 * PI);
        phase = phase / rise;
        phase = phase - PI;
        rise = FastCos(phase);
        banner_x = g_banner_x;
        banner_y = g_banner_y;
        vars->progress = rise * 0.5f + 0.5f;
        color_a = PulseColor(banner_x, banner_y, phase);
        color_b = PulseColor(g_banner_pulse_color_a, g_banner_pulse_color_b, phase);
        FastVecSub(to_camera, g_camera_l18.pos, moby->position);
        vec_scale_to_length(to_camera, to_camera, 1.0f);
        rise = math_fabs(FastVecDot(to_camera, moby->rot_rows));
        rise = rise * rise;
        vars->rise = rise;
        moby->glow_color = math_lerp_int_fraction(color_b, color_a, rise);
        banner_pick_table_vectors_pal(moby);
        gfx_add_draw_callback_first(ribbon_draw_with_bursts, moby);
        gfx_add_draw_callback_first(probe_place_at_height, moby);
        gfx_add_draw_callback_first(part_emit_fade_burst, moby);
    }
    moby_bob(moby, &vars->phase, (f32 *)(&vars->bob_offset), g_banner_angle_offset_base, g_banner_angle_speed_deg * PAL_SPEED(DEG_PER_SEC(1)), vars->position[2]);
}
