#include "common.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/wave_line.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"

/* lightning_arc_spawn_pal, the PAL copy of lightning_arc_spawn: the same C, except that g_lightning_arc_flags
 * is read as a word, held in a offset across the -1 store, and scaled to 50 Hz. */

extern int g_lightning_arc_counter __attribute__((sda));
extern int g_lightning_arc_value __attribute__((sda));
extern int g_lightning_arc_flags __attribute__((sda));
extern char g_lightning_arc_point_buffers[];
extern char g_lightning_arc_state_buffers[];
extern void wave_line_reset_effect_pal(char *moby);

/* Creates a lightning arc object for an owner and gives it one of four reusable sets of points (PAL: 50 Hz timer). */
char *lightning_arc_spawn_pal(char *owner)
{
    Moby *moby = CreateMoby(MOBY_CLASS_WAVE_LINE);
    WaveLineVars *vars;
    int arc_flags;
    int counter;
    float offset[4];

    if (moby != 0) {
        moby->state = 1;
        moby->update_dist = 0xFF;
        vars = moby->pvars;
        arc_flags = g_lightning_arc_flags;
        vars->sound = -1;
        vars->life = PAL_FRAMES(arc_flags);
        euler_rotation_basis(moby->rot_rows, g_hero.motion.rot);
        counter = g_lightning_arc_counter;
        vars->point_buffer = g_lightning_arc_point_buffers + counter * 0xA0;
        vars->state_buffer = g_lightning_arc_state_buffers + counter * 0x140;
        if ((unsigned int)counter >= 4)
            g_lightning_arc_counter = 0;
        g_lightning_arc_counter = (g_lightning_arc_counter + 1) % 4;
        vars->color = g_lightning_arc_value;
        vars->child = owner;
        FastVecScale(offset, g_hero.moby->rot_rows[2], 0.75f);
        FastVecAdd(moby->position, ((char *)&g_hero + 0x90) - 0x10, offset);
        wave_line_reset_effect_pal(moby);
    }
    return moby;
}
