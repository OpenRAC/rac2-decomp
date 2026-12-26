#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
/* sliding_l18_platform_update_pal, the PAL copy of sliding_l18_platform_update: the same C, where rename part_spawn_trail_particles becomes part_spawn_trail_particles_pal; scale g_platform_move_frames; scale g_platform_move_frames. */
#include "pvars/damosel_sliding_platform.h"
#include "structs/moby.h"

extern int g_platform_move_frames __attribute__((sda));
extern float g_platform_move_distance __attribute__((sda));
extern int g_platform_wait_frames __attribute__((sda));
extern u8 *g_moby_l18_table[] __attribute__((sda));
extern void part_spawn_trail_particles_pal(u8 *);

/* Slides the object out and back by a fixed step each frame, moving a linked object with it, and sprays particles while it moves out. (PAL: 50 Hz timings) */
void sliding_l18_platform_update_pal(Moby *moby) {
    DamoselSlidingPlatformVars *vars = moby->pvars;
    switch (moby->state) {
    case 0:
        qcopy_nc(vars, moby->position);
        vec_scale_to_length(vars->step, moby->rot_rows, g_platform_move_distance / PAL_FRAMES(g_platform_move_frames));
        moby_set_state(moby, 1, -1);
        vars->frames = 0;
        break;
    case 1: {
        if (vars->frames >= 2) {
            FastVecSub(moby->position, moby->position, vars->step);
            FastVecAdd(g_moby_l18_table[0] + (vars->linked_moby << 8) + 0x10,
                         g_moby_l18_table[0] + (vars->linked_moby << 8) + 0x10,
                         vars->step);
            --vars->frames;
        } else if (vars->frames > 0) {
            qcopy_nc(moby->position, vars);
            qcopy_nc((u8 *)((vars->linked_moby << 8) +
                           (int)g_moby_l18_table[0] + 0x10), vars);
            --vars->frames;
        }
        break;
    }
    case 2:
        if (flag_set_first_pending(moby))
            snd_play_from_class_bank(0, 0, moby, 0x1152);
        if (vars->frames < PAL_FRAMES(g_platform_move_frames)) {
            FastVecAdd(moby->position, moby->position, vars->step);
            FastVecSub(g_moby_l18_table[0] + (vars->linked_moby << 8) + 0x10,
                         g_moby_l18_table[0] + (vars->linked_moby << 8) + 0x10,
                         vars->step);
            ++vars->frames;
        }
        if (vars->is_moving)
            part_spawn_trail_particles_pal(moby);
        if (g_platform_wait_frames < moby->state_time)
            moby_set_state(moby, 1, -1);
        break;
    }
    if (moby->state_time <= 0xFFFEu)
        ++moby->state_time;
}
