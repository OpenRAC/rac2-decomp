#include "names.h"
/* Updates a bouncing explosive projectile: flight with a particle trail, bounces that lose speed,
   a fading slide after the fourth bounce, then an explosion that damages everything in range.
   Needs -g (pre-div.s nop pairs) and hazard labels (two branch targets). The length is stored
   to the member before it is scaled: that store is deleted after allocation, but until then it
   keeps the call result alive past the multiplication, which ties the product to the scale. */
#include "common.h"
#include "structs/particle.h"
#include "units.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "pvars/bouncing_explosive.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"


typedef struct { float r, g, b; } Color;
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
extern void moby_forward_position_call(void *, void *, int);
extern Particle *SpawnSpinningSparkParticle(Vec4 *, float, float, float, int, const Vec4 *, float, int, int);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern int coll_process_hit(Vec4 *, float, int, char *, HitInfo *);
extern void DeleteMoby(void *);

/* Per-frame update of a bouncing explosive. The status byte at +0x20 selects the phase: 0 and 1
   in flight (1 becomes 0 once it starts to fall), 2 sliding along the ground and changing color,
   3 exploding, which damages everything within 6 units and removes it. Hitting something other
   than its owner, or the timer running out, sets phase 3. It also spins faster the faster it
   moves. */
void UpdateBouncingExplosive(Moby *object)
{
    union {
        HitInfo request;
        Color color;
        struct { Vec4 end, normal, scaled; } motion;
    } scratch;
    Vec4 point, temporary, vertical, tangent;
    BouncingExplosiveVars *state = object->pvars;
    Particle *particle;
    char **hit;
    int count, i, spin, crossed;
    int red, green, blue;
    float speed, fade, damage, dot, minimum;

    if (coll_test_point((Vec4 *)object->position, 0, object, 0.65f) != 0 &&
        (char *)g_collision_hit_l00.moby != 0 && (char *)g_collision_hit_l00.moby != state->owner)
        object->state = 3;
    if (fast_dec_word_timer(&state->unk_20) != 0)
        object->state = 3;
    switch (object->state) {
    case 0:
    case 1:
        FastVecAdd(&scratch.motion.end, object->position, &state->velocity);
        moby_forward_position_call(object, &scratch.motion.normal, 0);
        FastVecScale(&scratch.motion.scaled, &scratch.motion.normal, state->velocity[3]);
        FastVecAdd(&state->velocity, &state->velocity, &scratch.motion.scaled);
        if (g_spherical_world_l00 != 0) {
            if (object->state == 1 && FastVecDot(&state->velocity, &scratch.motion.normal) > 0.0f)
                object->state = 0;
        } else if (object->state == 1) {
            if (state->velocity[2] < 0.0f)
                object->state = 0;
        }
        FastDecTimer(&state->timer);
        if (state->timer != 0) {
            for (i = 0; i < 3; ++i) {
                float third = 0.3333f;
                float life_range = 45000.0f;
                float one = 1.0f;
                float life_min = 5000.0f;
                float life;
                VecQuad copy = ((Vec4 *)object->position)->q;
                temporary.q = copy;
                LerpVector4(&point, &temporary, &scratch.motion.end, (float)i * third);
                spin = math_random_int_below(6);
                if (math_random_int_below(2) != 0) spin = -spin;
                fade = IntToFloat(g_bouncing_explosive_timer);
                life = (float)state->timer;
                life /= fade;
                particle = SpawnSpinningSparkParticle(&point, 0.025f, one, one, spin, &g_zero_vector_l00,
                                        life * life_range + life_min, (int)0x80808080, 1);
                if ((char *)particle != 0) {
                    char *properties;
                    particle->timer = 120;
                    properties = particle->data;
                    *(int *)(properties + 4) = 2;
                    *(unsigned char *)(properties + 0xa) = 127;
                    *(unsigned char *)(properties + 0xb) = *(unsigned char *)&particle->timer;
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
                vec_set_length_xy(&state->velocity, &state->velocity, g_bouncing_explosive_friction * PER_SEC(1));
                if (g_spherical_world_l00 != 0) {
                    dot = FastVecDot(&state->velocity, &scratch.motion.normal);
                    FastVecScale(&temporary, &scratch.motion.normal, -dot);
                    FastVecSub(&vertical, &state->velocity, &temporary);
                    FastVecScale(&temporary, &temporary, g_bouncing_explosive_bounce_damping);
                    FastVecAdd(&state->velocity, &vertical, &temporary);
                } else {
                    state->velocity[2] *= g_bouncing_explosive_bounce_damping;
                }
                vec_add_transformed_or_copy(&state->velocity, &state->velocity, object->position);
            } else {
                FastVecScale(&temporary, &state->velocity, g_bouncing_explosive_bounce_damping);
                speed = vec_length_xy(&temporary);
                minimum = g_bouncing_explosive_min_time * PER_SEC(1);
                if (speed < minimum) {
                    vec_set_length_xy(&state->velocity, &state->velocity, minimum);
                    if (g_spherical_world_l00 != 0) {
                        dot = FastVecDot(&state->velocity, &scratch.motion.normal);
                        FastVecScale(&vertical, &scratch.motion.normal, -dot);
                        FastVecSub(&tangent, &state->velocity, &vertical);
                        FastVecScale(&vertical, &vertical, g_bouncing_explosive_bounce_damping);
                        FastVecAdd(&state->velocity, &tangent, &vertical);
                    } else {
                        state->velocity[2] *= g_bouncing_explosive_bounce_damping;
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
                FastVecSub(&state->velocity, &state->velocity, &temporary);
            } else state->velocity[2] = 0.0f;
            {
                float min;
                state->velocity[3] = vec_length_xy(&state->velocity);
                state->velocity[3] *= g_bouncing_explosive_bounce_damping;
                min = g_bouncing_explosive_min_time * PER_SEC(1);
                if (state->velocity[3] < min)
                    state->velocity[3] = min;
            }
            vec_scale_to_length(&state->velocity, &state->velocity, state->velocity[3]);
            vec_add_transformed_or_copy(&state->velocity, &state->velocity, object->position);
            (*(f32 *)((u8 *)state + 0x2C)) = 1.0f / IntToFloat(state->unk_20);
        }
        break;
    case 2:
        scratch.color = g_bouncing_explosive_color;
        fade = (float)state->unk_20 * (*(f32 *)((u8 *)state + 0x2C));
        red = FloatToInt((scratch.color.r - 255.0f) * fade + 255.0f);
        green = FloatToInt(scratch.color.g * fade);
        blue = FloatToInt(scratch.color.b * fade);
        {
            float slowdown = (g_bouncing_explosive_slowdown - 1.0f) + 1.0f;
            float min = g_bouncing_explosive_min_time * PER_SEC(1);
            unsigned int packed = blue << 16;
            packed |= 0xff000000;
            packed |= green << 8;
            packed |= red;
            object->glow_color = packed;
            state->velocity[3] *= slowdown;
            if (state->velocity[3] < min)
                state->velocity[3] = min;
        }
        vec_scale_to_length(&state->velocity, &state->velocity, state->velocity[3]);
        FastVecAdd((Vec4 *)object->position, object->position, &state->velocity);
        vec_transform_or_copy((Vec4 *)object->position, object->position);
        break;
    case 3:
        damage = (&g_weapon_table_l00[g_kilonoid_weapon_index])->damage_more[0];
        snd_play_from_class_bank(5, 0, object, 0xb02);
        SpawnExplosionEffects(object, &state->velocity, object->position, 0.0f, 0.0f, 5, 2, 4, 6.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1, -1, 0, 0x810001);
        part_init_effect_record((char *)&scratch.request, (int)object, 0x810000, damage);
        scratch.request.kind = 2;
        scratch.request.strength = 1;
        scratch.request.source_class = (u16)object->oclass;
        count = coll_process_hit((Vec4 *)object->position, 6.0f, 0x10, object, &scratch.request);
        if (count > 0) {
        int remaining = count;
        hit = g_nearby_mobys_l00;
        do {
            weapon_start_health_drain(*hit, 61, (int)object->parent);
            ++hit;
            --remaining;
        } while (remaining != 0);
        }
        DeleteMoby(object);
        return;
    }
    if (object->state < 2) speed = vec_length_xy(&state->velocity);
    else if (object->state == 2) speed = state->velocity[3];
    else return;
    {
        float lo = 0.0033333336f;
        float hi = PER_SEC(6);
        float ratio;
        if (speed < lo) speed = lo;
        if (speed > hi) speed = hi;
        speed -= lo;
        ratio = speed / (hi - lo);
        object->rot[1] = FastAddRotations((ratio * 7.0f + 1.0f) * DEG(1),
                                               object->rot[1]);
    }
}
