#include "common.h"
#include "structs/camera.h"
#include "units.h"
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

extern void ribbon_init_emitters(u8 *);
extern void banner_pick_table_vectors(u8 *);
extern void ribbon_draw_with_bursts(u8 *);
extern void probe_place_at_height(u8 *);
extern void part_emit_fade_burst(u8 *);

/* Starts the banner object: on its first frame seeds the phase and copies its position, then
   every frame while it is live turns the frame counter into a phase over 60 frames, eases the
   rise and the two path samples from it, and queues the three updaters; finally hands the
   state's two coordinates to the shared mover. */
void banner_update(Moby *obj) {
    BannerVars *state = obj->pvars;
    f32 phase;
    f32 rise;
    s32 a;
    s32 b;
    s32 period;
    s32 x;
    s32 y;
    f32 buf[4];

    if (obj->state == 0) {
        state->phase = math_random_angle();
        vec_copy(state->position, obj->position);
        ribbon_init_emitters(obj);
        moby_set_state(obj, 1, -1);
    }
    if (obj->in_view != 0) {
        period = 60;
        phase = IntToFloat(g_level_frame_count_l18 % period);
        rise = IntToFloat(60);
        phase = phase * (2 * PI);
        phase = phase / rise;
        phase = phase - PI;
        rise = FastCos(phase);
        x = g_banner_x;
        y = g_banner_y;
        state->progress = rise * 0.5f + 0.5f;
        a = PulseColor(x, y, phase);
        b = PulseColor(g_banner_pulse_color_a, g_banner_pulse_color_b, phase);
        FastVecSub(buf, g_camera_l18.pos, obj->position);
        vec_scale_to_length(buf, buf, 1.0f);
        rise = math_fabs(FastVecDot(buf, obj->rot_rows));
        rise = rise * rise;
        state->rise = rise;
        obj->glow_color = math_lerp_int_fraction(b, a, rise);
        banner_pick_table_vectors(obj);
        gfx_add_draw_callback_first(ribbon_draw_with_bursts, obj);
        gfx_add_draw_callback_first(probe_place_at_height, obj);
        gfx_add_draw_callback_first(part_emit_fade_burst, obj);
    }
    moby_bob(obj, &state->phase, (f32 *)(&state->bob_offset), g_banner_angle_offset_base, g_banner_angle_speed_deg * DEG_PER_SEC(1), state->position[2]);
}
