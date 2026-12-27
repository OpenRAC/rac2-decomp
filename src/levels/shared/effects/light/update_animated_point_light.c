#include "common.h"
#include "structs/point_light.h"
#include "pvars/animated_point_light.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/moby.h"
/* Incomplete sda array read as [0]: retail's tied absolute macro load of the moby table base. */
extern Moby *g_moby_pool_start_l00[] __attribute__((sda));
extern PointLight g_point_lights_l00[];
/* The retail code checks flag pairs through the aligned lifetime/flags doubleword. */
/* colorReset mirrors the radius cycle's reset flag but no colour path sets it: retail keeps the
 * constant test (li v0,1; bnel v0,zero), so a nonzero interval never randomizes the channel. */
#define UPDATE_COLOR(n, randomFlag, pairMask, pairValue, pauseFlag, downFlag, topFlag, bottomFlag) { int colorReset = 0; \
    if (s->interval[n] && FastDecTimer(&s->timer[n])) { \
        s->timer[n] = s->interval[n]; \
        s->rgb[n] = (float)s->color[n].minimum; \
        s->flags &= ~(downFlag); \
    } \
    if (!(s->flags & (randomFlag))) { \
        if ((*(u64 *)&s->lifetime & (pairMask)) == (pairValue)) s->flags ^= (pauseFlag); \
        if (!(s->flags & (pauseFlag))) { \
            if (s->flags & (downFlag)) { \
                low = IntToFloat(s->color[n].minimum) * 0.01f; \
                s->rgb[n] -= IntToFloat(s->color[n].fall) * 0.01f; \
                if (s->rgb[n] <= low) { \
                    s->rgb[n] = low; \
                    if ((s->flags & (bottomFlag)) && !s->interval[n]) s->flags ^= (downFlag); \
                } \
            } else { \
                high = IntToFloat(s->color[n].maximum) * 0.01f; \
                s->rgb[n] += IntToFloat(s->color[n].rise) * 0.01f; \
                if (high <= s->rgb[n]) { \
                    s->rgb[n] = high; \
                    if (!(s->flags & (topFlag))) s->flags ^= (downFlag); \
                    else { s->flags = (s->flags | (pauseFlag)) ^ (downFlag); s->delay[n] = s->hold[n]; } \
                } \
            } \
        } else { \
            if (s->hold[n] && fast_dec_byte_timer(&s->delay[n])) s->flags ^= (pauseFlag); \
        } \
    } else { \
        if (!s->interval[n] || colorReset == 1) { \
            s->rgb[n] = math_random_float_range((float)FloatToInt((float)s->color[n].minimum) * 0.01f, \
                                      (float)FloatToInt((float)s->color[n].maximum) * 0.01f); \
        } \
    } }
/* Updates a configured animated point light: radius, RGB cycles and attachment. */
void UpdateAnimatedPointLight(Moby *actor) {
    AnimatedPointLightVars *s;
    Vec4 sphere, origin, offset;
    u8 startup;
    int radiusReset, index;
    float low, high, intensity;
    if (!actor) return;
    s = actor->pvars;
    radiusReset = 0;
    if (!s) return;
    if (!(u8)actor->state) {
        actor->update_dist = 0xFF;
        startup = *((u8 *)&s->origin + 12); actor->command = startup;
        qcopy(&s->origin, actor->position);
        s->light = -1;
        *((u8 *)&s->origin + 12) = startup;
        *(u32 *)&s->offset.f[3] = s->flags;
        s->timer[0] = s->interval[0];
        s->timer[1] = s->interval[1];
        s->timer[2] = s->interval[2];
        s->timer[3] = s->interval[3];
        s->rgb[0] = IntToFloat(s->color[0].initial) * 0.01f;
        s->rgb[1] = IntToFloat(s->color[1].initial) * 0.01f;
        s->rgb[2] = IntToFloat(s->color[2].initial) * 0.01f;
        index = s->parent_index;
        s->radius = s->initial_radius;
        if (index != -1) s->parent = &g_moby_pool_start_l00[0][index];
        if (s->radius_rise < 0) s->radius_rise = -s->radius_rise;
        if (s->radius_fall < 0) s->radius_fall = -s->radius_fall;
        actor->state = 1;
    }
    if ((u8)actor->command) { --((u8 *)actor)[0xBC]; return; }
    if (s->lifetime != -1 && fast_dec_word_timer(&s->lifetime)) {
        if (s->light != -1) { gfx_free_point_light(s->light); s->light = -1; }
        DeleteMoby(actor); return;
    }
    qcopy(&sphere, actor->position); sphere.f[3] = s->radius;
    if (fast_bsphere_check(&sphere, 255) != -1) {
        if (s->parent) qcopy(&origin, ((char *)s->parent + 0x10));
        else qcopy(&origin, &s->origin);
        if (!(s->flags & 0x800000)) {
            if (s->flags & 0x100000) {
                if (s->flags & 0x200000) {
                    offset.f[0] = math_random_float_range(-s->offset.f[0], s->offset.f[0]);
                    offset.f[1] = math_random_float_range(-s->offset.f[1], s->offset.f[1]);
                    offset.f[2] = math_random_float_range(-s->offset.f[2], s->offset.f[2]);
                } else {
                    u32 saved = *(u32 *)&s->offset.f[3]; s->offset.f[3] = 0;
                    FastVecScale(&offset, &s->offset, math_random_float_range(s->offset.f[3], 1));
                    *(u32 *)&s->offset.f[3] = saved;
                }
            } else {
                u32 saved = *(u32 *)&s->offset.f[3]; s->offset.f[3] = 0;
                qcopy(&offset, &s->offset); *(u32 *)&s->offset.f[3] = saved;
            }
            if ((s->flags & 0x400000) && s->parent) matrix_mul_vec3(&offset, &offset, (char *)s->parent + 0xC0);
            FastVecAdd(actor->position, &origin, &offset);
        } else qcopy(actor->position, &origin);
        if (s->interval[3] && FastDecTimer(&s->timer[3])) {
            s->timer[3] = s->interval[3];
            if (s->flags & 4) { radiusReset = 1; s->radius = s->minimum_radius; s->flags &= ~8; }
        }
        if (!(s->flags & 0x80000)) {
            if ((*(u64 *)&s->lifetime & 0x300000000ULL) == 0x200000000ULL) s->flags ^= 2;
            if (!(s->flags & 2)) {
                if (s->flags & 8) {
                    s->radius -= s->radius_fall;
                    if (s->radius <= s->minimum_radius) {
                        s->radius = s->minimum_radius;
                        if ((s->flags & 4) && !s->interval[3]) s->flags ^= 8;
                    }
                } else {
                    s->radius += s->radius_rise;
                    if (s->maximum_radius <= s->radius) {
                        s->radius = s->maximum_radius;
                        if (!(s->flags & 1)) s->flags ^= 8;
                        else { s->flags = (s->flags | 2) ^ 8; s->delay[3] = s->hold[3]; }
                    }
                }
            } else {
                if (s->hold[3] && fast_dec_byte_timer(&s->delay[3])) s->flags ^= 2;
            }
        } else {
            if (!s->interval[3] || radiusReset == 1) s->radius = math_random_float_range(s->minimum_radius, s->maximum_radius);
        }
        UPDATE_COLOR(0, 0x10000, 0x3000000000ULL, 0x2000000000ULL, 0x20, 0x80, 0x10, 0x40);
        UPDATE_COLOR(1, 0x20000, 0x30000000000ULL, 0x20000000000ULL, 0x200, 0x800, 0x100, 0x400);
        UPDATE_COLOR(2, 0x40000, 0x300000000000ULL, 0x200000000000ULL, 0x2000, 0x8000, 0x1000, 0x4000);
        if (s->light == -1) {
            s->light = part_l00_alloc_effect_slot_2(actor->position, s->radius * 0.8f, IntToFloat(s->intensity) * 0.01f, s->rgb[0], s->rgb[1], s->rgb[2]);
        } else {
            PointLight *entry = &g_point_lights_l00[s->light];
            qcopy((Vec4 *)entry->position, actor->position);
            entry->radius = s->radius * 0.8f;
            entry->red = s->rgb[0]; entry->green = s->rgb[1]; entry->blue = s->rgb[2];
            *(f32 *)((u8 *)entry + 0xC) = IntToFloat(s->intensity) * 0.01f;
        }
        return;
    }
    if (s->light != -1) { gfx_free_point_light(s->light); s->light = -1; }
}
