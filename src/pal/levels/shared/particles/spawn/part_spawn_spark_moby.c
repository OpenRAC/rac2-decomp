#include "include_asm.h"


#include "common.h"
#include "pvars/swaying_effect.h"
#include "structs/moby.h"
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern void vec_scale_to_length(void *, void *, float);

/* Creates one small flying particle object (moby class 4535) at the given spot, moving in the given direction. */
char *part_spawn_spark_moby_pal(Moby *moby, void *position, void *velocity, int kind, float size, float life)
{
    Moby *obj = CreateMoby(0x11B7 /* moby class 4535 */);
    SwayingEffectVars *vars;
    int red, green, blue, green_alpha;
    if (obj) {
        obj->update_dist = (s8)moby->update_dist;
        vars = obj->pvars;
        obj->draw_dist = (u8)(s8)moby->update_dist;
        obj->state = 0;
        vars->height = life;
        vars->sway_speed = size * 0.12483149f;
        vars->fall_speed = math_random_float_range(0.5f, 1.0f) * 0.020000001f;
        vars->mode = kind;
        qcopy(obj->position, position);
        qcopy(vars, position);
        qcopy(vars->velocity, velocity);
        qcopy(vars->direction, velocity);
        vars->direction[2] = 0;
        vec_scale_to_length(vars->direction, vars->direction, 1.0f);
        if (!kind) {
            obj->flags &= ~MOBY_HIDDEN;
            obj->alpha = 0x50;
            obj->in_view = 1;
            obj->parts_left = (1 << math_random_int_below(4)) - 0x8000;
        } else {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
            vars->pictures = 0x44;
            vars->unk_4F = 0x46;
            obj->alpha = 0x7F;
            if (math_random_int_below(2)) { u8 t = vars->pictures; vars->pictures = vars->unk_4F; vars->unk_4F = t; }
            vars->is_wide = math_random_int_below(2);
            if ((u8)vars->is_wide) {
                vars->size = math_random_float_range(0.2f, 0.3f);
                vars->unk_54 = math_random_float_range(0.1f, 0.15f);
            } else {
                vars->size = math_random_float_range(0.1f, 0.15f);
                vars->unk_54 = math_random_float_range(0.2f, 0.3f);
            }
            red = math_random_int_range(100,127);
            green = math_random_int_range(100,127);
            blue = math_random_int_range(100,127);
            green_alpha = (green << 8) | 0x7F000000;
            vars->color = (red << 16) | green_alpha | blue;
        }
    }
    return obj;
}

