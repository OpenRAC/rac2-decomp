#include "names.h"
/* spark_projectile_update_pal, the PAL copy of projectile_update_trail_impact: the same C, where the literals
   0.10471977f, 0.016666668f and 1.6666667f become 0.12566373f, 0.020000001f and 2.0000002f, the
   arguments 7 and 13 become 6 and 11, and part_spawn_cloud and SpawnExplosionEffects become
   part_spawn_cloud_pal and SpawnExplosionEffects_pal. */
#include "common.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/particles.h"
#include "pvars/projectile_trail_impact.h"

extern void DeleteMoby(void *object);

/* spark_projectile_update_pal: a 16-byte vector with a whole-quadword view, and the 0x28-byte impact
   request make_hit_descriptor fills (attacker 0x10, flags 0x14, damage 0x1C, enabled 0x20 and the
   direction copied from its last argument). */

typedef struct {
    float direction[4];
    void *attacker;
    int flags;
    u8 kind;
    u8 mode;
    u16 object_class;
    float damage;
    int enabled;
    float unused24;
} Impact;

typedef char Impact_L09_003A01D8_extent[sizeof(Impact) == 0x28 ? 1 : -1];


extern float g_draw_frame_time_ratio_l09 MACRO_ADDR;
extern float g_frame_time_scale_l09 MACRO_ADDR;
extern int g_level_frame_count_l09 MACRO_ADDR;
extern CollisionHit g_collision_hit_l09 NOT_SDA;
extern Vec4 g_zero_vector_l09 MACRO_ADDR;
extern void *part_spawn_cloud_pal(void *position, void *velocity, int a2, int a3, int color, int t1,
                           float f12, float f13, float f14, float f15, float f16);
extern void make_hit_descriptor(void *impact, int attacker, int flags, float damage, void *direction);
extern int coll_process_hit(void *position, int a1, void *target, Impact *impact,
                         float scale);
extern void SpawnExplosionEffects_pal(void *owner, void *direction, void *position, float radius, float damage,
                          int sparks, int flashes, int smoke, float glow, float white, float cutoff,
                          float scale, int sound, float blast, int shake, int debris, int quality,
                          int channels, int flags);

/* Moves a projectile along its velocity (state = object +0x68, velocity at state +0x00),
   spinning +0xF0. Unless the level is busy on an odd frame it leaves a drifting trail particle
   and, on odd random draws, a spark. It then asks for an impact towards the owner
   (state +0x3C); on a hit against anything but the owner it explodes and deletes itself,
   otherwise it commits the predicted position. The trail vectors and the impact request share
   one stack area. */
void spark_projectile_update_pal(Moby *object)
{
    struct {
        float predicted[4];
        union {
            struct {
                Vec4 point, velocity, axis;
            } effects;
            Impact impact;
        } payload;
    } scratch;
    ProjectileTrailImpactVars *state = object->pvars;
    Moby *hit;
    float length;
    int collision;
    int busy;

    if (object->state)
        return;
    object->rot[0] = FastAddRotations(object->rot[0], 0.12566373f);
    FastVecAdd(scratch.predicted, object->position, state);
    busy = g_frame_time_scale_l09 > 0.9f || g_draw_frame_time_ratio_l09 > 0.9f;
    if (!busy || !(g_level_frame_count_l09 & 1)) {
        length = FastVecLength(state);
        scratch.payload.effects.axis.q = 0;
        scratch.payload.effects.axis.f[0] = math_random_float_range(-1.0f, 1.0f);
        scratch.payload.effects.axis.f[1] = math_random_float_range(-1.0f, 1.0f);
        scratch.payload.effects.axis.f[2] = math_random_float_range(-1.0f, 1.0f);
        scratch.payload.effects.velocity.q = (VecQuad)scratch.payload.effects.axis.q;
        vec_scale_to_length(scratch.payload.effects.velocity.f, scratch.payload.effects.velocity.f,
                      math_random_float_range(0.04f, 0.08f) * 0.020000001f);
        FastVecScale(scratch.payload.effects.point.f, state, math_random_float_range(0.2f, 0.99f));
        FastVecAdd(scratch.payload.effects.velocity.f, scratch.payload.effects.velocity.f,
                      scratch.payload.effects.point.f);
        vec_scale_to_length(scratch.payload.effects.point.f, state, math_random_float_range(0.0f, 1.0f) * length);
        FastVecAdd(scratch.payload.effects.point.f, scratch.payload.effects.point.f, object->position);
        part_spawn_cloud_pal(object->position, scratch.payload.effects.velocity.f, 6, 127, 0xB0B0B0, 3,
                      40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
        scratch.payload.effects.axis.q = 0;
        scratch.payload.effects.axis.f[2] = 0.01f;
        matrix_mul_vec3(scratch.payload.effects.axis.f, scratch.payload.effects.axis.f, object->rot_rows);
        math_apply_axis_rotation_to_quat(scratch.payload.effects.axis.f, scratch.payload.effects.axis.f, object->rot_rows,
                      math_random_angle());
        if (rand() & 1)
            part_spawn_trailing_spark(scratch.payload.effects.point.f, scratch.payload.effects.axis.f, 0x4F007FFF,
                          0x1FFFFFFF, 11, 1, 25000.0f);
    }
    make_hit_descriptor(&scratch.payload.impact, *(int *)&state->owner, 0x10001, state->speed, state);
    scratch.payload.impact.object_class = (u16)object->oclass;
    FastVecSub(scratch.payload.impact.direction, object->position, *(u8 **)((u8 *)state + 0x3C) + 0x10);
    scratch.payload.impact.direction[2] = 0.0f;
    vec_scale_to_length(scratch.payload.impact.direction, scratch.payload.impact.direction, 2.0000002f);
    scratch.payload.impact.direction[3] = HIT_PUSH_MARK;
    scratch.payload.impact.enabled |= 1;
    scratch.payload.impact.kind = 4;
    collision = CollLine(object->position, scratch.predicted, 0, object, &scratch.payload.impact);
    if (collision || coll_test_point(object->position, 1, object, 0.3f)
        || fast_dec_word_timer(&state->unk_38)) {
        hit = g_collision_hit_l09.moby;
        if (hit) {
            if ((unsigned char *)hit == state->owner) {
                qcopy(object->position, scratch.predicted);
                return;
            }
            if (hit->oclass != 0x4E)
                coll_process_hit(object->position, 0, state->owner, &scratch.payload.impact, 0.5f);
            /* The calls are written out per arm: a call ending a block that falls into a label
               gets a (use 0) from flow, which stops jump2 from cross-jumping the tails. */
            SpawnExplosionEffects_pal(object, &g_zero_vector_l09, 0, 0.0f, 0.0f, 0, 2, 10, 0.0f, 0.0f, 9.0f,
                          0.666f, -1, 0.0f, 0, 1, -1, 0, 0x810001);
            PlayMobySound(0, 0, object);
            DeleteMoby(object);
        } else {
            SpawnExplosionEffects_pal(object, &g_zero_vector_l09, 0, 0.0f, 0.0f, 0, 2, 8, 0.0f, 0.0f, 9.0f,
                          0.5f, -1, 0.0f, 0, 1, -1, 0, 0x810001);
            PlayMobySound(0, 0, object);
            DeleteMoby(object);
        }
    } else
        qcopy(object->position, scratch.predicted);
}
