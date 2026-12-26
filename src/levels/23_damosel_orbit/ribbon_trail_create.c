#include "common.h"
#include "pvars/ribbon_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_L23_004256F0 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */





extern float math_random_angle(void);

/* allocates the record, fills its sub-record from the arguments, then draws three samples into it */
/* Creates a ribbon trail object that follows a start point and aims at a target point. */
void *ribbon_trail_create(u8 *startPos, u8 *owner, u8 *targetPos, u8 alpha, u8 outerAlpha, short randRange, short angleShift, s32 baseColor, float coreWidth, float width,
                        float extend, float curveScale, s32 outerColor, s32 drawTwice, s32 lifetime, s32 useOverride) {
    Moby *ribbon;
    RibbonTrailVars *vars;

    ribbon = CreateMoby(0x11AC /* moby class 4524 */);
    if (ribbon != 0) {
        vars = ribbon->pvars;
        vars->alpha = alpha;
        vars->outer_alpha = outerAlpha;
        vars->core_width = coreWidth;
        vars->width = width;
        vars->extend = extend;
        vars->curve_scale = curveScale;
        vars->life = randRange;
        vars->angle_shift = angleShift;
        vars->base_color = baseColor;
        vars->outer_color = outerColor;
        vars->draw_twice = drawTwice;
        vars->timer = lifetime;
        vars->use_override = useOverride;
        ribbon->update_dist = 0xFF;
        ribbon->parent = owner;
        ribbon->state = 0;
        vars->end_position = targetPos;
        vars->start_position = startPos;
        *(VecQuad *)ribbon->position = *(VecQuad *)startPos;
        ribbon->rot[0] = math_random_angle();
        ribbon->rot[1] = math_random_angle();
        ribbon->rot[2] = math_random_angle();
        ribbon->state = 0;
    }
    return ribbon;
}
