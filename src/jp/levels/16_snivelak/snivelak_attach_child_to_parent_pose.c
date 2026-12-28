#include "common.h"
#include "structs/music.h"
#include "units.h"
#include "enums/level.h"
#include "structs/impact.h"
#include "structs/hero.h"
#include "pvars/snivelak_activation.h"
#include "pvars/snivelak.h"
#include "pvars/snivelak_aiming_and_debris.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/ui.h"

extern void hud_start_overlay_jp(int icon_id, int result_code, float fade);

extern void moby_bob_along_sine_wave(void *);
extern u8 *g_camera_state_ptr_l16 __attribute__((nosda));
extern float g_snivelak_camera_distance __attribute__((sda));
extern float g_snivelak_camera_height __attribute__((sda));
extern s32 g_level_frame_count_l16[] __attribute__((sda));
extern u8 *snivelak_spawn_rock_projectile(void *, s32);

/* Updates a boss part each frame: follows the parent, makes sounds and moves the children. */
void snivelak_part_update_jp(Moby *moby)
{
    SnivelakVars *state;
    s32 value;
    float rate;
    state = moby->pvars;
    if (state->has_started != 0)
        moby_bob_along_sine_wave(moby);
    if (moby->behavior != SNIVELAK_IS_NOT_STARTED) {
        if (g_hero.motion.pos[2] > 118.0f && *(s16 *)(g_camera_state_ptr_l16 + 0x86) == 0) {
            rate = 0.003f;
            follow_camera_set_distance(0, g_snivelak_camera_distance, rate);
            follow_camera_set_height(g_snivelak_camera_height, rate);
        }
        hud_start_overlay_jp(11, 0, state->info.health / IntToFloat(state->info.max_health));
        if ((g_level_frame_count_l16[0] & 31) == (((s32)moby >> 8) & 31))
            snivelak_spawn_rock_projectile(moby, 0);
        moby_update_ground_check(moby);
    }
    gfx_update_color_fade(moby, &state->fade);
    value = moby_pack_handle(moby);
    if (state->body) moby_set_light_color(state->body, value);
    if (state->first_light) moby_set_light_color(state->first_light, value);
    if (state->second_light) moby_set_light_color(state->second_light, value);
    if (moby->state_time < 0xFFFF) ++moby->state_time;
    joint_turn_set_cheat_scale(state->body, &state->body_turn, 2, 1, 4.0f);
}
