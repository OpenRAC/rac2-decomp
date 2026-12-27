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
#include "game/gameplay.h"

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

/* Starts the banner object: on its first frame seeds the phase and copies its position, then
   every frame while it is live turns the frame counter into a phase over 60 frames, eases the
   rise and the two path samples from it, and queues the three updaters; finally hands the
   state's two coordinates to the shared mover. */
void banner_update_pal(Moby *obj) {
    BannerVars *vars = obj->pvars;
    f32 phase;
    f32 rise;
    s32 a;
    s32 b;
    s32 period;
    s32 x;
    s32 y;
    f32 buf[4];

    if (obj->state == 0) {
        vars->phase = math_random_angle();
        vec_copy(vars->position, obj->position);
        ribbon_init_emitters_pal(obj);
        moby_set_state(obj, 1, -1);
    }
    if (obj->in_view != 0) {
        period = 50;
        phase = IntToFloat(g_level_frame_count_l18 % period);
        rise = IntToFloat(50);
        phase = phase * (2 * PI);
        phase = phase / rise;
        phase = phase - PI;
        rise = FastCos(phase);
        x = g_banner_x;
        y = g_banner_y;
        vars->progress = rise * 0.5f + 0.5f;
        a = PulseColor(x, y, phase);
        b = PulseColor(g_banner_pulse_color_a, g_banner_pulse_color_b, phase);
        FastVecSub(buf, g_camera_l18.pos, obj->position);
        vec_scale_to_length(buf, buf, 1.0f);
        rise = math_fabs(FastVecDot(buf, obj->rot_rows));
        rise = rise * rise;
        vars->rise = rise;
        obj->glow_color = math_lerp_int_fraction(b, a, rise);
        banner_pick_table_vectors_pal(obj);
        gfx_add_draw_callback_first(ribbon_draw_with_bursts, obj);
        gfx_add_draw_callback_first(probe_place_at_height, obj);
        gfx_add_draw_callback_first(part_emit_fade_burst, obj);
    }
    moby_bob(obj, &vars->phase, (f32 *)(&vars->bob_offset), g_banner_angle_offset_base, g_banner_angle_speed_deg * PAL_SPEED(DEG_PER_SEC(1)), vars->position[2]);
}
