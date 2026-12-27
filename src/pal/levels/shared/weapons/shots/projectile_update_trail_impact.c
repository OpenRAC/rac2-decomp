#include "common.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/particles.h"

extern void DeleteMoby(void *object);
/* projectile_update_trail_impact_pal, the PAL copy of projectile_update_trail_impact: the same C, where rename part_spawn_cloud becomes part_spawn_cloud_pal; rename SpawnExplosionEffects becomes SpawnExplosionEffects_pal. */
#include "pvars/projectile_trail_impact.h"
#include "structs/moby.h"
#include "structs/hit_info.h"

/* The level's resident spawn counters, in small data. */
/* Small data the run's step needs: the resident mode word (0x001A79F0), the level's
   release word (0x001A9040) and the level's record table (0x001B285C). */
/* Small data: the query range, drop and radius are read $gp-relative; the two level weights
   and the toggle word are plain absolute loads (a weight load the scheduler moves into a delay
   slot comes out $gp-relative). */
extern float g_draw_frame_time_ratio_l09 MACRO_ADDR;
extern float g_frame_time_scale_l09 MACRO_ADDR;
extern int g_level_frame_count_l09 MACRO_ADDR;

/* For joints 5 to 7: queries near g_hero_position when close enough, then spawns falling particles
   (two colours by the toggle word, then a third). While neither level weight is above 0.95
   and +0x31 is set, joints 3 and 4 also spawn particles along the +0xC0 vector. */
/* Steps the run: refreshes the object's frame, drops the record it still points at when
   the resident mode word says 9, and rebuilds the effect. */
/* The walks below read the group count through $gp; the group table of id lists is absolute
   and the entity base (the level's record table, g_moby_pool_start_l09 above through $gp) is the bare
   `lui`/`lw` pair here, a second name sized over 8 bytes with `sda` in this -G8 unit. */
/* Counts the class-0xD0F entities of the object's group whose private state has bit 0 of its
   byte at +0x302 clear and the word a1 at +0x420; -1 when a1 is 0. */
/* The largest word at +0x420 (0 at least) in the private states, whose byte at +0x302 is 0, of
   the class-0xD0F entities of the object's group. */
/* Re-arms the frame's four spawn slots, bumps the object's counter and re-runs the stage. */
/* projectile_update_trail_impact_pal: a 16-byte vector with a whole-quadword view, and the 0x28-byte impact
   request make_hit_descriptor fills (attacker 0x10, flags 0x14, damage 0x1C, enabled 0x20 and the
   direction copied from its last argument). */


extern CollisionHit g_collision_hit_l09 NOT_SDA;
extern Vec4 g_zero_vector_l09 MACRO_ADDR;
extern void *part_spawn_cloud_pal(void *position, void *velocity, int a2, int a3, int color, int t1,
                           float f12, float f13, float f14, float f15, float f16);
extern void make_hit_descriptor(void *impact, int attacker, int flags, float damage, void *direction);
extern int coll_process_hit(void *position, int a1, void *target, HitInfo *impact,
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
void projectile_update_trail_impact_pal(Moby *object)
{
    struct {
        float predicted[4];
        union {
            struct {
                Vec4 point, velocity, axis;
            } effects;
            HitInfo impact;
        } payload;
    } frame;
    u8 *state = object->pvars, *hit;
    float length;
    int collision;
    int busy;

    if (object->state)
        return;
    object->rot[0] = FastAddRotations(object->rot[0], 0.12566373f);
    FastVecAdd(frame.predicted, object->position, state);
    busy = g_frame_time_scale_l09 > 0.9f || g_draw_frame_time_ratio_l09 > 0.9f;
    if (!busy || !(g_level_frame_count_l09 & 1)) {
        length = FastVecLength(state);
        frame.payload.effects.axis.q = 0;
        frame.payload.effects.axis.f[0] = math_random_float_range(-1.0f, 1.0f);
        frame.payload.effects.axis.f[1] = math_random_float_range(-1.0f, 1.0f);
        frame.payload.effects.axis.f[2] = math_random_float_range(-1.0f, 1.0f);
        frame.payload.effects.velocity.q = (VecQuad)frame.payload.effects.axis.q;
        vec_scale_to_length(frame.payload.effects.velocity.f, frame.payload.effects.velocity.f,
                      math_random_float_range(0.04f, 0.08f) * 0.020000001f);
        FastVecScale(frame.payload.effects.point.f, state, math_random_float_range(0.2f, 0.99f));
        FastVecAdd(frame.payload.effects.velocity.f, frame.payload.effects.velocity.f,
                      frame.payload.effects.point.f);
        vec_scale_to_length(frame.payload.effects.point.f, state, math_random_float_range(0.0f, 1.0f) * length);
        FastVecAdd(frame.payload.effects.point.f, frame.payload.effects.point.f, object->position);
        part_spawn_cloud_pal(object->position, frame.payload.effects.velocity.f, 6, 127, 0xB0B0B0, 3,
                      40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
        frame.payload.effects.axis.q = 0;
        frame.payload.effects.axis.f[2] = 0.01f;
        matrix_mul_vec3(frame.payload.effects.axis.f, frame.payload.effects.axis.f, object->rot_rows);
        math_apply_axis_rotation_to_quat(frame.payload.effects.axis.f, frame.payload.effects.axis.f, object->rot_rows,
                      math_random_angle());
        if (rand() & 1)
            part_spawn_trailing_spark(frame.payload.effects.point.f, frame.payload.effects.axis.f, 0x4F007FFF,
                          0x1FFFFFFF, 11, 1, 25000.0f);
    }
    make_hit_descriptor(&frame.payload.impact, (int)((ProjectileTrailImpactVars *)state)->owner, 0x10001, ((ProjectileTrailImpactVars *)state)->speed, state);
    frame.payload.impact.source_class = (u16)object->oclass;
    FastVecSub(frame.payload.impact.push.f, object->position, ((ProjectileTrailImpactVars *)state)->owner->position);
    frame.payload.impact.push.f[2] = 0.0f;
    vec_scale_to_length(frame.payload.impact.push.f, frame.payload.impact.push.f, PAL_SPEED(PER_SEC(100)));
    frame.payload.impact.push.f[3] = HIT_PUSH_MARK;
    frame.payload.impact.has_push |= 1;
    frame.payload.impact.kind = 4;
    collision = CollLine(object->position, frame.predicted, 0, object, &frame.payload.impact);
    if (collision || coll_test_point(object->position, 1, object, 0.3f)
        || fast_dec_word_timer(&((ProjectileTrailImpactVars *)state)->unk_38)) {
        hit = (Moby *)g_collision_hit_l09.moby;
        if (hit) {
            if (hit == ((ProjectileTrailImpactVars *)state)->owner) {
                qcopy(object->position, frame.predicted);
                return;
            }
            if (*(short *)(hit + 0xAA) != 0x4E)
                coll_process_hit(object->position, 0, ((ProjectileTrailImpactVars *)state)->owner, &frame.payload.impact, 0.5f);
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
        qcopy(object->position, frame.predicted);
}
