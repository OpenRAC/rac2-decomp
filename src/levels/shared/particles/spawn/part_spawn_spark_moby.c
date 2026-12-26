#include "structs/moby.h"
#include "units.h"
#include "vector_math.h"

/* Moby.pvars of SWAYING_CLASS, from swaying_effect_update. */
typedef struct {
    /* 0x00 */ f32 base[4]; /* it sways around this */
    /* 0x10 */ f32 direction[4]; /* flat, of length 1 */
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ s32 timer;
    /* 0x34 */ f32 sway_speed; /* radians each frame */
    /* 0x38 */ f32 sway_width;
    /* 0x3C */ f32 sway_time;
    /* 0x40 */ f32 tilt;
    /* 0x44 */ f32 fall_speed;
    /* 0x48 */ f32 floor_z;
    /* 0x4C */ u8 mode; /* SWAYING_* */
    /* 0x4D */ u8 is_wide; /* (assumed) */
    /* 0x4E */ u8 pictures[2]; /* (assumed) */
    /* 0x50 */ f32 size[2];
    /* 0x58 */ u32 color;
} SwayingVars;

#define SWAYING_CLASS 4535
#define SWAYING_MODEL 0 /* drawn as a moby, with one of four parts (assumed) */
/* Another value: it draws itself as a picture (assumed). */

/* Makes a small moby that flies off with a velocity and then sways to the ground like a leaf. It is seen from as far
   away as the source moby is updated. */
Moby *part_spawn_spark_moby(Moby *source, void *position, void *velocity, int mode, float sway_speed, float sway_width)
{
    Moby *moby = CreateMoby(SWAYING_CLASS);
    SwayingVars *vars;
    int red, green, blue, green_alpha;

    if (moby) {
        moby->update_dist = source->update_dist;
        vars = moby->pvars;
        moby->draw_dist = source->update_dist;
        moby->state = 0;
        vars->sway_width = sway_width;
        vars->sway_speed = sway_speed * DEG(6) /* 2 * pi / 60 */;
        vars->fall_speed = math_random_float_range(0.5f, 1.0f) * (1.0f / 60.0f);
        vars->mode = mode;
        qcopy(moby->position, position);
        qcopy(vars->base, position);
        qcopy(vars->velocity, velocity);
        qcopy(vars->direction, velocity);
        vars->direction[2] = 0;
        vec_scale_to_length(vars->direction, vars->direction, 1.0f);
        if (mode == SWAYING_MODEL) {
            moby->flags &= ~MOBY_HIDDEN;
            moby->alpha = 80;
            moby->in_view = 1;
            moby->parts_left = (1 << math_random_int_below(4)) - 0x8000;
        } else {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
            vars->pictures[0] = 0x44;
            vars->pictures[1] = 0x46;
            moby->alpha = 127;
            if (math_random_int_below(2)) {
                u8 first = vars->pictures[0];

                vars->pictures[0] = vars->pictures[1];
                vars->pictures[1] = first;
            }
            vars->is_wide = math_random_int_below(2);
            if (vars->is_wide) {
                vars->size[0] = math_random_float_range(0.2f, 0.3f);
                vars->size[1] = math_random_float_range(0.1f, 0.15f);
            } else {
                vars->size[0] = math_random_float_range(0.1f, 0.15f);
                vars->size[1] = math_random_float_range(0.2f, 0.3f);
            }
            red = math_random_int_range(100, 127);
            green = math_random_int_range(100, 127);
            blue = math_random_int_range(100, 127);
            green_alpha = (green << 8) | 0x7F000000;
            vars->color = (red << 16) | green_alpha | blue;
        }
    }
    return moby;
}
