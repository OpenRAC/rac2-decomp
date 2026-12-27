#include "common.h"
#include "structs/point_light.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/particles.h"
/* pulsing_light_update_l09_pal, the PAL copy of pulsing_light_update_l09: the same C, where the start delay and each frame length get the 50 Hz scale. */
#include "pvars/pulsing_light.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern Moby *g_moby_pool_start_l09 MACRO_ADDR;
extern PointLight g_point_lights_l09[];


/* Updates a pulsing light with a looping sound: fades its colour and pitch between two settings and plays its sound at the right spot. */
void pulsing_light_update_l09_pal(Moby *moby)
{
    PulsingLightVars *vars;
    unsigned char *key_data;
    PointLight *light;
    Moby *target;
    Vec4 light_sphere, origin, offset;
    int keyframe_frames;
    float r, g, b, pitch, elapsed, duration, blend, next_red, next_green, next_blue, next_radius, mixed_red, mixed_green, mixed_blue, mixed_radius;

    if (!moby)
        return;
    vars = moby->pvars;
    if (!vars)
        return;
    if (vars->life != -1 && FastDecTimer((unsigned short *)&vars->life)) {
        if (vars->light_slot != -1) {
            gfx_free_point_light(vars->light_slot);
            vars->light_slot = -1;
        }
        DeleteMoby(moby);
        return;
    }
    switch (moby->state) {
    case 0:
        moby->update_dist = 255;
        qcopy(vars->origin, moby->position);
        vars->lowest_scale = vars->light_flags;
        vars->light_slot = -1;
        if (vars->linked_moby != -1)
            vars->attached_moby = &g_moby_pool_start_l09[vars->linked_moby];
        vars->keyframe_delay = PAL_FRAMES(vars->keyframe_time);
        vars->keyframe = 0;
        moby->state = 1;
        break;
    case 1:
        if (fast_dec_word_timer((char *)&vars->keyframe_delay))
            moby->state = 2;
        break;
    case 2:
        key_data = (unsigned char *)vars + 0x38 + vars->keyframe * 5;
        r = IntToFloat(*key_data++) * 0.01f;
        g = IntToFloat(*key_data++) * 0.01f;
        b = IntToFloat(*key_data++) * 0.01f;
        pitch = IntToFloat(*key_data++);
        keyframe_frames = PAL_FRAMES(*key_data++);
        elapsed = IntToFloat(vars->keyframe_delay);
        duration = IntToFloat(keyframe_frames);
        blend = elapsed / duration;
        if (vars->keyframe_count < vars->keyframe + 1) {
            if (vars->light_flags & 0x4000)
                key_data = (unsigned char *)vars + 0x38;
            else
                key_data -= 5;
        }
        next_red = IntToFloat(*key_data++) * 0.01f;
        next_green = IntToFloat(*key_data++) * 0.01f;
        next_blue = IntToFloat(*key_data++) * 0.01f;
        next_radius = IntToFloat(*key_data);
        mixed_red = r + (next_red - r) * blend;
        mixed_green = g + (next_green - g) * blend;
        mixed_blue = b + (next_blue - b) * blend;
        mixed_radius = pitch + (next_radius - pitch) * blend;
        qcopy(&light_sphere, moby->position);
        light_sphere.f[3] = mixed_radius;
        if (fast_bsphere_check(&light_sphere, 255.0f) != -1) {
            target = vars->attached_moby;
            if ((vars->light_flags & 0x1000000) && target && !((target->flags ^ 1) & 1))
                goto stop;
            if (target)
                qcopy_nc(&origin, target->position);
            else
                qcopy_nc(&origin, vars->origin);
            if (!(vars->light_flags & 0x800000)) {
                if (vars->light_flags & 0x100000) {
                    if (vars->light_flags & 0x200000) {
                        offset.f[0] = math_random_float_range(-vars->spread_x, vars->spread_x);
                        offset.f[1] = math_random_float_range(-vars->spread_y, vars->spread_y);
                        offset.f[2] = math_random_float_range(-vars->spread_z, vars->spread_z);
                    } else {
                        int saved = vars->lowest_scale;
                        vars->lowest_scale = 0;
                        FastVecScale(&offset, vars, math_random_float_range(*(float *)&vars->lowest_scale, 1.0f));
                        vars->lowest_scale = saved;
                    }
                } else {
                    int saved = vars->lowest_scale;
                    vars->lowest_scale = 0;
                    qcopy(&offset, vars);
                    vars->lowest_scale = saved;
                }
                if ((vars->light_flags & 0x400000) && (unsigned char *)vars->attached_moby)
                    matrix_mul_vec3(&offset, &offset, vars->attached_moby->rot_rows);
                FastVecAdd(moby->position, &origin, &offset);
            } else {
                qcopy(moby->position, &origin);
            }
            if (vars->light_slot == -1) {
                vars->light_slot = part_alloc_effect_slot_2_l00(moby->position, mixed_radius, IntToFloat(vars->strength) * 0.01f, mixed_red, mixed_green, mixed_blue);
            } else {
                light = &g_point_lights_l09[vars->light_slot];
                qcopy((unsigned char *)light->position, moby->position);
                light->radius = mixed_radius;
                light->red = mixed_red;
                light->green = mixed_green;
                light->blue = mixed_blue;
                *(float *)((u8 *)light + 0xC) = IntToFloat(vars->strength) * 0.01f;
            }
        } else {
        stop:
            if (vars->light_slot != -1) {
                gfx_free_point_light(vars->light_slot);
                vars->light_slot = -1;
            }
        }
        if (++vars->keyframe_delay >= keyframe_frames) {
            vars->keyframe_delay = 0;
            if (++vars->keyframe > vars->keyframe_count) {
                if (vars->light_flags & 0x4000)
                    vars->keyframe = 0;
                else
                    moby->state = 3;
            }
        }
        break;
    case 3:
        if (vars->light_slot != -1) {
            gfx_free_point_light(vars->light_slot);
            vars->light_slot = -1;
            DeleteMoby(moby);
        }
        break;
    }
}
