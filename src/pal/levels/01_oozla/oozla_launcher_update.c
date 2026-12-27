#include "common.h"
#include "structs/cuboid.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/camera.h"
#include "pvars/oozla_launcher.h"

/* oozla_launcher_update_pal, the PAL copy of oozla_launcher_update: the same C, with the launcher timers scaled to 50 Hz. */

extern void STUB_printf(const char *, ...);
extern unsigned char *moby_spawn_child_l01(unsigned char *, Vec4 *, Vec4 *, int, int);
extern Moby *g_moby_pool_start_l01 __attribute__((sda));
extern Cuboid *g_cuboids_l01 __attribute__((sda));
extern char g_str_launcher_debug_format[], g_str_launcher_debug_format_alt[];
extern int g_launcher_command_table[];
/* Updates the launcher. In turn it waits for its trigger, fires projectiles on its timer, and holds the camera override while the hero is in its zone (PAL: 50 Hz timers). */
void oozla_launcher_update_pal(Moby *moby)
{
    OozlaLauncherVars *state = moby->pvars;
    Vec4 point, target;
    int i, command;
    switch (moby->state) {
    case 0:
        state->camera = 0;
        for (i = 0; i < 2; i++) {
            if (state->paths[i] == -1) {
                STUB_printf(g_str_launcher_debug_format, moby->oclass, moby->uid, i);
                moby_set_state(moby, 4, -1);
            }
            if (state->start_cuboids[i] == -1) {
                STUB_printf(g_str_launcher_debug_format_alt, moby->oclass, moby->uid, i);
                moby_set_state(moby, 4, -1);
            }
        }
        if (moby->state == 0) moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->command) {
            g_moby_pool_start_l01[state->running_moby].command = 1;
            state->shot_timer = 0;
            moby->command = 0;
            state->shot = 0;
            state->end_timer = (state->duration * 5 + 2) / 6;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (fast_dec_word_timer(&state->shot_timer)) {
            command = g_launcher_command_table[state->shot];
            switch (command) {
            case 0:
                state->barrel = 0;
                state->shot_kind = 0;
                break;
            case 1:
                state->barrel = 1;
                state->shot_kind = 1;
                break;
            case 2:
                state->shot_kind = 1;
                state->barrel = 0;
                break;
            }
            {
                Cuboid *base = g_cuboids_l01;
                int index;
                int selection = state->barrel;
                state->shot++;
                index = state->start_cuboids[selection];
                qcopy_nc(&point, (unsigned char *)&base->position[index * 32]);
                qcopy_nc(&target, (unsigned char *)&base->rotation[index * 32]);
                moby_spawn_child_l01(moby, &point, &target, state->shot_kind + MOBY_CLASS_LAUNCHED_PROJECTILE, state->barrel);
            }
            {
                int duration = PAL_FRAMES(state->delay);
                int triggerIndex = state->shot_moby;
                state->shot_timer = duration;
                g_moby_pool_start_l01[triggerIndex].command = 1;
            }
        }
        if (state->shot_timer < PAL_FRAMES(state->delay) - 33)
            g_moby_pool_start_l01[state->shot_moby].command = 0;
        if (fast_dec_word_timer(&state->end_timer)) moby_set_state(moby, 3, -1);
        break;
    case 3:
        g_moby_pool_start_l01[state->running_moby].command = 0;
        moby_set_byte_on_group(moby->group, 0);
        moby_set_state(moby, 1, -1);
        break;
    }
    if (moby->state == 2 && state->camera_cuboid != -1 && IsPointInCuboid(g_hero.motion.pos, state->camera_cuboid)) {
        if (state->camera == 0) {
            state->camera = cam_alloc_override_slot(5);
            qzero(&state->camera->dir);
            state->camera->dir.f[0] = -1.0f;
            state->camera->strafe = 1;
            state->camera->height = 6.0f;
            state->camera->disable_user_cam = 1;
            state->camera->look_dir_lock = 1;
        }
    } else if (state->camera) {
        cam_end_override(state->camera);
        state->camera = 0;
    }
}
