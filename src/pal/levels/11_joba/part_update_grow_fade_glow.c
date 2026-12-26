#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
/* part_update_grow_fade_glow_pal, the PAL copy of part_update_grow_fade_glow: the same C, where rename part_spawn_particle_burst becomes part_spawn_particle_burst_pal; scale (f32)g_glow_grow_frames; scale g_glow_grow_frames; scale (f32)g_glow_fade_frames; wrap FastTweenColor(g_glow_colors[1], g_glow_colors[2], fad; wrap g_glow_fade_frames (((int)({e}) * 5 + 2) / 6); rewrap (*(u16 *)(obj + 0x96)  becomes  (((int)(g_glow_fade_frames) * 5 +; rewrap g_glow_fade_frames; rewrap g_glow_grow_frames. */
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
void part_update_grow_fade_glow_pal(Moby *obj) {
    Grow *ctx = obj->pvars;
    f32 t;

    switch (obj->state) {
    case 0:
        ctx->savedModeBits = ctx->target->flags;
        ctx->target->flags |= 0x100;
        ctx->target->flags |= 8;
        ctx->target->flags |= 2;
        ctx->curExtent = 0;
        part_spawn_particle_burst_pal(obj);
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(obj)) {
            vec_scale_to_length(ctx, ctx->target->rot_rows[ctx->point], ctx->speed * 0.020000001f);
            {
                f32 delta = g_glow_end_scale - g_glow_start_scale;
                f32 step = delta / (f32)g_glow_grow_frames;
                ctx->scale = g_glow_start_scale;
                ctx->scaleStep = step;
            }
            ctx->target->flags &= 0xFFFE;
            ctx->target->in_view = 1;
        }
        FastVecAdd(ctx->target->position, ctx->target->position, ctx);
        vec_scale_to_length(ctx->target->rot_rows[ctx->point], ctx->target->rot_rows[ctx->point], ctx->scale);
        ctx->scale += ctx->scaleStep;
        t = IntToFloat(obj->state_time) / (f32)(((int)(g_glow_grow_frames) * 5 + 2) / 6);
        ctx->target->alpha = FloatToInt(t * 128.0f);
        ctx->curExtent = ctx->extent * t;
        ctx->color = FastTweenColor(g_glow_colors[0], g_glow_colors[1], t);
        if (obj->state_time > (((int)(g_glow_grow_frames) * 5 + 2) / 6))
            moby_set_state(obj, 2, -1);
        break;
    case 2: {
        f32 fade;
        if (flag_set_first_pending(obj)) {
            ctx->scaleStep = (ctx->scale - 1.0f) / (f32)g_glow_fade_frames;
            ctx->target->alpha = 0x80;
            ctx->target->flags &= 0xFFF7;
        }
        vec_scale_to_length(ctx->target->rot_rows[ctx->point], ctx->target->rot_rows[ctx->point], ctx->scale);
        ctx->scale += ctx->scaleStep;
        fade = IntToFloat(obj->state_time) / (f32)(((int)(g_glow_fade_frames) * 5 + 2) / 6);
        ctx->curExtent = ctx->extent + -ctx->extent * fade;
        ctx->color = FastTweenColor(g_glow_colors[1], g_glow_colors[2], fade);
        if (((int)((obj->state_time > (((int)(g_glow_fade_frames) * 5 + 2) / 6))) * 5 + 2) / 6) {
            ctx->target->flags = ctx->savedModeBits;
            ctx->target->flags &= 0xFFFE;
            ctx->target->in_view = 1;
            vec_scale_to_length(ctx->target->rot_rows[ctx->point], ctx->target->rot_rows[ctx->point], 1.0f);
            DeleteMoby(obj);
            return;
        }
        break;
    }
    }
    gfx_add_draw_callback_third(gfx_draw_random_ribbon, obj);
    gfx_add_draw_callback_third(gfx_draw_facing_quad, obj);
    if (obj->state_time < 0xFFFF)
        ++obj->state_time;
}
