#include "common.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "structs/collision.h"

#include "pvars/minirocket_tube.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
#include "game/weapons.h"
#include "structs/particle.h"

extern char *SpawnSpinningSparkParticle_pal(float, void *, float, float, int, void *, float, unsigned int, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 first_kind;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 first_alpha;
    /* 0x0B */ u8 unk_0B;
} EmitLayeredSparksSub;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 brightness;
    /* 0x0A */ s16 style;
} EmitLayeredSparksParticle;

/* Emit layered sparks while the object's effect timer remains active. */
void EmitLayeredSparks_pal(Moby *moby)
{
    float position[4], offset[4], velocity[4];
    int count, rotation;
    int style;
    int firstStyle;
    int firstKind, firstAlpha, secondKind, secondAlpha;
    float size;
    if (!moby->command)
        return;
    fast_dec_byte_timer(&moby->command);
    firstStyle = 7;
    firstKind = 2;
    firstAlpha = 127;
    FastVecScale(position, moby->rot_rows[1], 0.1f);
    FastVecAdd(position, position, moby->position);
    FastVecScale(offset, moby->rot_rows, 0.275f);
    FastVecAdd(position, position, offset);
    FastVecScale(velocity, moby->rot_rows[1], 0.120000005f);
    for (count = 3; count >= 0; count--) {
        Particle *particle;
        rotation = math_random_int_below(16);
        if (math_random_int_below(2))
            rotation = -rotation;
        particle = SpawnSpinningSparkParticle_pal(0.04f, position, 1.0f, 0.9f, rotation, velocity, 52500.0f, 0x7F204080, 0);
        if (particle) {
            char *sub;
            sub = particle->data;
            particle->timer = firstStyle;
            particle->draw_range = ((moby->draw_dist >> 5) << 4) + FloatToInt(4.0f);
            ((EmitLayeredSparksSub *)sub)->first_kind = firstKind;
            ((EmitLayeredSparksSub *)sub)->first_alpha = firstAlpha;
            ((EmitLayeredSparksSub *)sub)->unk_0B = *(unsigned char *)(&particle->timer);
        }
    }
    rotation = 16;
    style = 2;
    size = 15750.001f;
    secondKind = 2;
    secondAlpha = 127;
    for (count = 2; count >= 0; count--) {
        EmitLayeredSparksParticle *particle = SpawnSpinningSparkParticle_pal(0.02f, position, 1.0f, 1.0f, rotation, velocity, size, 0x7FFFFFFF, 0);
        if (particle) {
            char *sub;
            int brightness;
            sub = (u8 *)particle + 0x20;
            brightness = ((moby->draw_dist >> 5) << 4) + FloatToInt(4.0f);
            particle->style = style;
            particle->brightness = brightness;
            particle->unk_08 = math_random_int_below(255);
            ((EmitLayeredSparksSub *)sub)->first_kind = secondKind;
            ((EmitLayeredSparksSub *)sub)->first_alpha = secondAlpha;
            ((EmitLayeredSparksSub *)sub)->unk_0B = *(unsigned char *)((u8 *)particle + 0xA);
        }
        rotation = -rotation;
        style <<= 1;
        size -= 3150.0f;
    }
}

extern Vec4 g_zero_vector_l00 __attribute__((sda));

/* Runs one helper over the object and a stack buffer, then builds a second call from the object's field 104 sub-object - its field 24 as a float, the constants 2.0f/5.0f/0.6f and a bound data address - and stores the object into field 184 of the returned pointer when it is non-null. */
void weapon_spawn_muzzle_effect_pal(Moby *moby)
{
    int origin[4];
    MinirocketTubeVars *vars;
    Moby *effect;

    vars = moby->pvars;
    moby_transform_joint_to_world(moby, 0, origin);
    effect = projectile_spawn_targeted(moby, origin, vars->target, &g_zero_vector_l00, vars->lock_height, 2.0f, 5.0f, 0.6f);
    if (effect != 0) {
        effect->parent = moby;
    }
}

extern char *spark_trail_create_pal(char *, char *, char *, int);
extern int StartAttachedEffect_pal(int, int, char *);
extern unsigned char g_ray_weapon_index;
extern CollisionHit g_collision_hit_l00;

/* Traces a beam from start to end, spawns the impact trail and applies distance-scaled damage to the object it hits. */
char *beam_trace_and_apply_damage_pal(char *source, char *start, char *end, HitInfo *impactInfo)
{
    char ray[16];
    float distance;
    float baseDamage;
    int hitObject;

    FastVecSub(impactInfo, end, start);
    vec_scale_to_length(impactInfo, impactInfo, 1.5f);
    impactInfo->push.f[3] = 5627.925f;
    if (CollLine(start, end, 0x10, g_hero.moby, 0) != 0) {
        FastVecSub(ray, end, start);
        vec_scale_to_length(ray, ray, 1.0f);
        FastVecSub(ray, g_collision_hit_l00.point.f, start);
        spark_trail_create_pal(start, ray, (char *)g_collision_hit_l00.point.f, 1);
        if (g_collision_hit_l00.moby != 0) {
            baseDamage = (&g_weapon_table_l00[g_ray_weapon_index])->damage;
            distance = fast_vec_dist(g_collision_hit_l00.point.f, start);
            if (distance < 10.0f) {
                impactInfo->damage = baseDamage;
            } else if (distance < 14.0f) {
                impactInfo->damage = baseDamage * 0.75f;
            } else if (distance < 20.0f) {
                impactInfo->damage = baseDamage * 0.5f;
            } else {
                impactInfo->damage = baseDamage * 0.125f;
            }
            QueueMobyImpact(g_collision_hit_l00.moby, impactInfo);
            StartAttachedEffect_pal(g_collision_hit_l00.moby, 26, source);
        }
        hitObject = g_collision_hit_l00.moby;
    } else {
    FastVecSub(ray, end, start);
    spark_trail_create_pal(start, ray, end, 0);
    hitObject = 0;
    }
    return hitObject;
}
