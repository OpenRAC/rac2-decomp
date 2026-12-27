#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"

#include "structs/pad.h"
#include "pvars/warp_pad.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_notice_owner_l19 __attribute__((sda));
extern CameraSystem g_camera_l19;
extern float g_black_fade_l19;
extern Cuboid *g_cuboids_l19;
extern void level_load_chunk_pal(int, int);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);

/* Warp pad: when the hero stands on it and presses the button, glows, loads the linked scene and moves the hero to the target (PAL: 50 Hz timings). */
void warp_pad_update_pal(Moby *moby)
{
    WarpPadVars *vars = moby->pvars;
    Cuboid *target;
    unsigned timer;
    int waiting;
    if (moby->state == 0) {
        moby->update_dist = 255;
        moby_set_state(moby, 1, -1);
        vars->voice_index = -1;
    }
    if (moby->state == 1) {
        if (hero_is_current_selected_id(moby)) {
            if (vars->notice_kind == 0) TryClaimNotice(8, TEXT_RETURN_TO_THE_SURFACE, 1);
            else if (vars->notice_kind == 1) TryClaimNotice(8, TEXT_ENTER_FACTORY, 1);
            else TryClaimNotice(8, TEXT_ENTER_MINE_SHAFT, 1);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && g_notice_owner_l19 == 8 && g_hero.move_lock_timer == 0 && g_camera_l19.current->id != 5) {
                moby->state_time = 0;
                g_hero.move_lock_timer = 2;
                moby_set_state(moby, 2, -1);
            }
        }
    }
    if (moby->state == 2) {
        ApproachValue(&g_black_fade_l19, 1.0f, PAL_SPEED(PER_SEC(2)));
        timer = moby->state_time;
        waiting = timer++ < 0x1B;
        moby->state_time = timer;
        if (!waiting) {
            target = &g_cuboids_l19[vars->target_index];
            g_hero.water_surface_z = 0;
            g_hero.sink_surface_z = 0;
            level_load_chunk_pal(vars->chunk, vars->chunk_state);
            hero_reset_position_and_direction_pal(target->position, target->rotation, 0, 1);
            g_black_fade_l19 = 1.0f;
            moby_set_state(moby, 3, -1);
        } else g_hero.move_lock_timer = 2;
    }
    if (moby->state == 3) {
        ApproachValue(&g_black_fade_l19, 0.0f, PAL_SPEED(PER_SEC(2)));
        if (g_black_fade_l19 <= 0.0f) {
            g_black_fade_l19 = 0.0f;
            moby_set_state(moby, 1, -1);
            if (vars->voice_index != -1) {
                snd_stop_voice(vars->voice_index);
                vars->voice_index = -1;
            }
        }
    }
}
