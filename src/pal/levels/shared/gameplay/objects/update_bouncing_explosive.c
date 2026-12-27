#include "common.h"
#include "pal_frames.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/particles.h"
/* UpdateBouncingExplosive_pal, the PAL copy of UpdateBouncingExplosive: the same C at 50 Hz, with the trail
   lifetime scaled, per-frame speeds 0.02 instead of 1/60, and a slowdown scaled by 1.2.
   Updates a bouncing explosive projectile: flight with a particle trail, bounces that lose speed,
   a fading slide after the fourth bounce, then an explosion that damages everything in range.
   Needs -g (pre-div.s nop pairs) and hazard labels (two branch targets). The length is stored
   to the member before it is scaled: that store is deleted after allocation, but until then it
   keeps the call result alive past the multiplication, which ties the product to the scale. */
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/particle.h"
#include "pal_units.h"

typedef struct { float r, g, b; } Color;

typedef struct {
    unsigned char pad[0x10];
    Vec4 velocity;
    int timer;
    char *owner;
    short particle_timer, bounces;
    float fade_scale;
} ProjectileState;
/* The hit pointer is outside the GP-relative displacement range. */
extern CollisionHit g_collision_hit_l00;
extern int g_spherical_world_l00;
extern Vec4 g_zero_vector_l00 __attribute__((sda)) NOT_SDA;
extern Moby *g_nearby_mobys_l00[];
extern unsigned char g_kilonoid_weapon_index NOT_SDA;
extern Color g_bouncing_explosive_color;
extern float g_bouncing_explosive_probe_radius __attribute__((sda));
extern int g_bouncing_explosive_timer __attribute__((sda));
extern float g_bouncing_explosive_min_time __attribute__((sda));
extern float g_bouncing_explosive_slowdown __attribute__((sda));
extern float g_bouncing_explosive_bounce_damping __attribute__((sda));
extern float g_bouncing_explosive_friction __attribute__((sda));
extern char *SpawnSpinningSparkParticle_pal(Vec4 *, float, float, float, int, const Vec4 *, float, int, int);
extern void SpawnExplosionEffects_pal(void *, float, void *, float, void *, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern int coll_process_hit(Vec4 *, int, char *, HitInfo *, float);
extern int weapon_start_health_drain_pal(char *, int, Moby *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 timer;
} UpdateBouncingExplosiveProperties;

void UpdateBouncingExplosive_pal(Moby *object)
{
    union {
        HitInfo request;
        Color color;
        struct { Vec4 end, normal, scaled; } motion;
    } scratch;
    Vec4 point, temporary, vertical, tangent;
    ProjectileState *state = object->pvars;
    Particle *particle;
    char **hit;
    int count, i, spin, crossed;
    int red, green, blue;
    float speed, fade, damage, dot, minimum;

    if (coll_test_point((Vec4 *)object->position, 0, object, 0.65f) != 0 &&
        (char *)g_collision_hit_l00.moby != 0 && (char *)g_collision_hit_l00.moby != state->owner)
        object->state = 3;
    if (fast_dec_word_timer(&state->timer) != 0)
        object->state = 3;
    switch (object->state) {
    case 0:
    case 1:
        FastVecAdd(&scratch.motion.end, object->position, &state->velocity);
        moby_forward_position_call(object, &scratch.motion.normal, 0);
        FastVecScale(&scratch.motion.scaled, &scratch.motion.normal, state->velocity.f[3]);
        FastVecAdd((&state->velocity), (&state->velocity), &scratch.motion.scaled);
        if (g_spherical_world_l00 != 0) {
            if (object->state == 1 && FastVecDot(&state->velocity, &scratch.motion.normal) > 0.0f)
                object->state = 0;
        } else if (object->state == 1) {
            if (state->velocity.f[2] < 0.0f)
                object->state = 0;
        }
        FastDecTimer(&state->particle_timer);
        if (state->particle_timer != 0) {
            for (i = 0; i < 3; ++i) {
                float one = 1.0f;
                float third = 0.3333f;
                float life;
                VecQuad copy = ((Vec4 *)object->position)->q;
                temporary.q = copy;
                LerpVector4(&point, &temporary, &scratch.motion.end, (float)i * third);
                spin = math_random_int_below(6);
                if (math_random_int_below(2) != 0) spin = -spin;
                fade = IntToFloat(PAL_FRAMES(g_bouncing_explosive_timer));
                life = (float)state->particle_timer / fade * 45000.0f + 5000.0f;
                particle = SpawnSpinningSparkParticle_pal(&point, 0.025f, one, one, spin, &g_zero_vector_l00,
                                        life, (int)0x80808080, 1);
                if (particle != 0) {
                    UpdateBouncingExplosiveProperties *properties;
                    particle->timer = PAL_FRAMES(120);
                    properties = particle->data;
                    properties->unk_04 = 2;
                    properties->unk_0A = 127;
                    properties->timer = particle->timer;
                }
            }
        }
        if (CollLine((Vec4 *)object->position, &scratch.motion.end, 0, object, 0) != 0 &&
            (g_collision_hit_l00.moby == 0 || g_collision_hit_l00.moby != state->owner))
            qcopy((Vec4 *)object->position, g_collision_hit_l00.point.i);
        else
            qcopy((Vec4 *)object->position, &scratch.motion.end);
        if (g_spherical_world_l00 != 0) {
            FastVecSub(&point, object->position, g_collision_hit_l00.point.i);
            crossed = FastVecDot(&point, &scratch.motion.normal) > 0.0f;
        } else {
            crossed = ((Vec4 *)object->position)->f[2] - g_collision_hit_l00.point.f[2] < 0.0f;
        }
        if (coll_test_point((Vec4 *)object->position, 0, object, g_bouncing_explosive_probe_radius) == 0) break;
        if (object->state != 0 && !crossed) break;
        if (g_collision_hit_l00.moby != 0 && g_collision_hit_l00.moby == state->owner) break;
        vec_scale_to_length(&point, g_collision_hit_l00.normal.i, g_bouncing_explosive_probe_radius);
        FastVecAdd((Vec4 *)object->position, g_collision_hit_l00.point.i, &point);
        reflect_vector(&state->velocity, &state->velocity, g_collision_hit_l00.normal.i);
        PlayMobySound(1, 0, object);
        if (object->state == 0) {
            object->state = 3;
            ++state->bounces;
            if (state->bounces == 1) {
                vec_set_length_xy(&state->velocity, &state->velocity, g_bouncing_explosive_friction * PAL_SPEED(PER_SEC(1)));
                if (g_spherical_world_l00 != 0) {
                    dot = FastVecDot(&state->velocity, &scratch.motion.normal);
                    FastVecScale(&temporary, &scratch.motion.normal, -dot);
                    FastVecSub(&vertical, &state->velocity, &temporary);
                    FastVecScale(&temporary, &temporary, g_bouncing_explosive_bounce_damping);
                    FastVecAdd(&state->velocity, &vertical, &temporary);
                } else {
                    state->velocity.f[2] *= g_bouncing_explosive_bounce_damping;
                }
                vec_add_transformed_or_copy(&state->velocity, &state->velocity, object->position);
            } else {
                FastVecScale(&temporary, &state->velocity, g_bouncing_explosive_bounce_damping);
                speed = vec_length_xy(&temporary);
                minimum = g_bouncing_explosive_min_time * PAL_SPEED(PER_SEC(1));
                if (speed < minimum) {
                    vec_set_length_xy(&state->velocity, &state->velocity, minimum);
                    if (g_spherical_world_l00 != 0) {
                        dot = FastVecDot(&state->velocity, &scratch.motion.normal);
                        FastVecScale(&vertical, &scratch.motion.normal, -dot);
                        FastVecSub(&tangent, &state->velocity, &vertical);
                        FastVecScale(&vertical, &vertical, g_bouncing_explosive_bounce_damping);
                        FastVecAdd(&state->velocity, &tangent, &vertical);
                    } else {
                        state->velocity.f[2] *= g_bouncing_explosive_bounce_damping;
                    }
                    vec_add_transformed_or_copy(&state->velocity, &state->velocity, object->position);
                } else {
                    qcopy(&state->velocity, &temporary);
                }
            }
        }
        if (state->bounces >= 4) {
            object->state = 2;
            if (g_spherical_world_l00 != 0) {
                dot = FastVecDot(&state->velocity, &scratch.motion.normal);
                FastVecScale(&temporary, &scratch.motion.normal, -dot);
                FastVecSub((&state->velocity), (&state->velocity), &temporary);
            } else state->velocity.f[2] = 0.0f;
            {
                float min;
                state->velocity.f[3] = vec_length_xy(&state->velocity);
                state->velocity.f[3] *= g_bouncing_explosive_bounce_damping;
                min = g_bouncing_explosive_min_time * 0.020000001f;
                if (state->velocity.f[3] < min)
                    state->velocity.f[3] = min;
            }
            vec_scale_to_length((&state->velocity), (&state->velocity), state->velocity.f[3]);
            vec_add_transformed_or_copy((&state->velocity), (&state->velocity), (Vec4 *)object->position);
            state->fade_scale = 1.0f / IntToFloat(state->timer);
        }
        break;
    case 2:
        scratch.color = g_bouncing_explosive_color;
        fade = (float)state->timer * state->fade_scale;
        red = FloatToInt((scratch.color.r - 255.0f) * fade + 255.0f);
        green = FloatToInt(scratch.color.g * fade);
        blue = FloatToInt(scratch.color.b * fade);
        {
            float slowdown = (g_bouncing_explosive_slowdown - 1.0f) * 1.2f + 1.0f;
            float min = g_bouncing_explosive_min_time * 0.020000001f;
            unsigned int packed = blue << 16;
            packed |= 0xff000000;
            packed |= green << 8;
            packed |= red;
            object->glow_color = packed;
            state->velocity.f[3] *= slowdown;
            if (state->velocity.f[3] < min)
                state->velocity.f[3] = min;
        }
        vec_scale_to_length((&state->velocity), (&state->velocity), state->velocity.f[3]);
        FastVecAdd((Vec4 *)object->position, (Vec4 *)object->position, (&state->velocity));
        vec_transform_or_copy((Vec4 *)object->position, (Vec4 *)object->position);
        break;
    case 3:
        damage = (&g_weapon_table_l00[g_kilonoid_weapon_index])->damage_more[0];
        snd_play_from_class_bank(5, 0, object, 0xb02);
        SpawnExplosionEffects_pal(object, 0.0f, (&state->velocity), 0.0f, (Vec4 *)object->position, 5, 2, 4,
                     6.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1, -1, 0, 0x810001);
        hit_info_init((char *)&scratch.request, object, 0x810000, damage);
        scratch.request.kind = 2;
        scratch.request.strength = 1;
        scratch.request.source_class = (u16)object->oclass;
        count = coll_process_hit((Vec4 *)object->position, 0x10, object, &scratch.request, 6.0f);
        if (count > 0) {
        int remaining = count;
        hit = g_nearby_mobys_l00;
        do {
            weapon_start_health_drain_pal(*hit, 61, object->parent);
            ++hit;
            --remaining;
        } while (remaining != 0);
        }
        DeleteMoby(object);
        return;
    }
    if (object->state < 2) speed = vec_length_xy(&state->velocity);
    else if (object->state == 2) speed = state->velocity.f[3];
    else return;
    {
        float lo = 0.004f;
        float hi = 0.120000005f;
        float ratio;
        if (speed < lo) speed = lo;
        if (speed > hi) speed = hi;
        speed -= lo;
        ratio = speed / (hi - lo);
        object->rot[1] = FastAddRotations((ratio * 7.0f + 1.0f) * DEG(1),
                                               object->rot[1]);
    }
}
