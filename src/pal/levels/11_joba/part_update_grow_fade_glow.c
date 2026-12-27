#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
/* part_update_grow_fade_glow_pal, the PAL copy of part_update_grow_fade_glow: the same C, where rename part_spawn_particle_burst becomes part_spawn_particle_burst_pal; scale (f32)g_glow_grow_frames; scale g_glow_grow_frames; scale (f32)g_glow_fade_frames; wrap FastTweenColor(g_glow_colors[1], g_glow_colors[2], fad; wrap g_glow_fade_frames PAL_FRAMES({e}); rewrap (obj->state_time  becomes  (((int)(g_glow_fade_frames) * 5 +; rewrap g_glow_fade_frames; rewrap g_glow_grow_frames. */
#include "structs/moby.h"

extern void part_spawn_particle_burst_pal(void *moby);
extern void gfx_draw_random_ribbon(void *moby);
extern void gfx_draw_facing_quad(void *moby);
extern f32 g_glow_start_scale __attribute__((sda));
extern f32 g_glow_end_scale __attribute__((sda));
extern s32 g_glow_grow_frames __attribute__((sda));
extern s32 g_glow_fade_frames __attribute__((sda));
/* Three words interpolated pairwise by FastTweenColor. Declared as an incomplete sda array:
   element 0 is a one-instruction load (retail's GP form in a call's delay slot), elements 1
   and 2 are constant-offset macro loads that stay out of delay slots and assemble absolute. */
extern s32 g_glow_colors[] __attribute__((sda));


typedef struct {
    f32 velocity[4];
    Moby *target;
    s32 savedModeBits;
    f32 scale;
    f32 scaleStep;
    f32 speed;
    s32 point;
    f32 extent;
    f32 curExtent;
    s32 color;
} Grow;

/* Three-state controller: saves and sets its target moby's mode bits; then, for
   g_glow_grow_frames frames, moves the target by its velocity, scales one of the target's
   vectors by a growing factor and raises the target's alpha; then, for g_glow_fade_frames
   frames, scales back toward 1 before restoring the mode bits and freeing itself. Every
   frame it queues gfx_draw_random_ribbon and gfx_draw_facing_quad with itself. */
void part_update_grow_fade_glow_pal(Moby *moby) {
    Grow *vars = moby->pvars;
    f32 progress;

    switch (moby->state) {
    case 0:
        vars->savedModeBits = vars->target->flags;
        vars->target->flags |= 0x100;
        vars->target->flags |= 8;
        vars->target->flags |= 2;
        vars->curExtent = 0;
        part_spawn_particle_burst_pal(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(moby)) {
            vec_scale_to_length(vars, vars->target->rot_rows[vars->point], vars->speed * PAL_SPEED(PER_SEC(1)));
            {
                f32 delta = g_glow_end_scale - g_glow_start_scale;
                f32 step = delta / (f32)g_glow_grow_frames;
                vars->scale = g_glow_start_scale;
                vars->scaleStep = step;
            }
            vars->target->flags &= 0xFFFE;
            vars->target->in_view = 1;
        }
        FastVecAdd(vars->target->position, vars->target->position, vars);
        vec_scale_to_length(vars->target->rot_rows[vars->point], vars->target->rot_rows[vars->point], vars->scale);
        vars->scale += vars->scaleStep;
        progress = IntToFloat(moby->state_time) / (f32)(PAL_FRAMES(g_glow_grow_frames));
        vars->target->alpha = FloatToInt(progress * 128.0f);
        vars->curExtent = vars->extent * progress;
        vars->color = FastTweenColor(g_glow_colors[0], g_glow_colors[1], progress);
        if (moby->state_time > PAL_FRAMES(g_glow_grow_frames))
            moby_set_state(moby, 2, -1);
        break;
    case 2: {
        f32 fade;
        if (flag_set_first_pending(moby)) {
            vars->scaleStep = (vars->scale - 1.0f) / (f32)g_glow_fade_frames;
            vars->target->alpha = 0x80;
            vars->target->flags &= 0xFFF7;
        }
        vec_scale_to_length(vars->target->rot_rows[vars->point], vars->target->rot_rows[vars->point], vars->scale);
        vars->scale += vars->scaleStep;
        fade = IntToFloat(moby->state_time) / (f32)(PAL_FRAMES(g_glow_fade_frames));
        vars->curExtent = vars->extent + -vars->extent * fade;
        vars->color = FastTweenColor(g_glow_colors[1], g_glow_colors[2], fade);
        if (PAL_FRAMES(moby->state_time > PAL_FRAMES(g_glow_fade_frames))) {
            vars->target->flags = vars->savedModeBits;
            vars->target->flags &= 0xFFFE;
            vars->target->in_view = 1;
            vec_scale_to_length(vars->target->rot_rows[vars->point], vars->target->rot_rows[vars->point], 1.0f);
            DeleteMoby(moby);
            return;
        }
        break;
    }
    }
    gfx_add_draw_callback_third(gfx_draw_random_ribbon, moby);
    gfx_add_draw_callback_third(gfx_draw_facing_quad, moby);
    if (moby->state_time < 0xFFFF)
        ++moby->state_time;
}
