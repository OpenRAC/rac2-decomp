/* Update functions of many particle types, and three functions that make particles. */
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/particles/attached_spark_emitter.h"
#include "structs/particles/burst_effect.h"
#include "structs/particles/burst_ember.h"
#include "structs/particles/color_packed.h"
#include "structs/particles/falling_spark.h"
#include "structs/particles/growing_step_fade.h"
#include "structs/particles/size_alpha_tween.h"
#include "structs/particles/size_fade.h"
#include "structs/particles/smoke_wisp.h"
#include "structs/particles/spark_trail.h"
#include "structs/particles/splitting_spark.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union {
    f32 f[4];
    TI128 q;
} VecQuad;

/* The parts of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x80];
    /* 0x80 */ f32 position[4];
    u8 unk_90[0x2A0];
    /* 0x330 */ f32 water_z; /* the surface of the water the hero is in */
    u8 unk_334[0x1F5C];
    /* 0x2290 */ Moby *moby;
} HeroState;

/* A hit as its sender describes it, for CollLine and coll_process_hit. */
typedef struct {
    /* 0x00 */ VecQuad push; /* which way it pushes */
    /* 0x10 */ Moby *source;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 strength;
    /* 0x1A */ s16 source_class; /* MOBY_CLASS_* of the weapon (assumed) */
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 has_push;
} HitInfo;

/* A particle is removed when it leaves the map. */
#define WORLD_MIN 2.0f
#define WORLD_MAX 1021.0f
#define IS_OUTSIDE_WORLD(position) \
    (((position)[0] < WORLD_MIN) || ((position)[0] > WORLD_MAX) || ((position)[1] < WORLD_MIN) || \
     ((position)[1] > WORLD_MAX) || ((position)[2] < WORLD_MIN) || ((position)[2] > WORLD_MAX))

/* Particle.position[3] of some types: not 0, it moves along with what the hero stands on (assumed), from its second
   frame on. */
#define CARRIED_FROM_NOW 2.0f

#define ONE_ALPHA 0x01000000 /* 1 of 255 alpha in Particle.color */
#define PARTICLE_ALPHA 0xFF000000 /* the alpha in Particle.color */

/*
 * KEPT: these are the shared helpers by other linker names, which are part of the object. The
 * functions that use them call them by these names.
 */
extern int func_00282978_6(void *timer); /* FastDecTimer */
extern int func_00282978_9(void *timer); /* FastDecTimer */
extern int func_00282978_11(void *timer); /* FastDecTimer */
extern int func_00282978_12(void *timer); /* FastDecTimer */
extern int Fa2a84657_FUN_00282978(void *timer); /* FastDecTimer */
extern int F7cacd225_FUN_00282978(void *timer); /* FastDecTimer */
extern int Fc3cb9262_FUN_00282978(void *timer); /* FastDecTimer */
extern void func_002B9180_7(void *particle); /* part_kill */
extern void func_002B9180_10(void *particle); /* part_kill */
extern void func_002B9180_13(void *particle); /* part_kill */
extern void func_002B9180_15(void *particle); /* part_kill */
extern void func_002B9180_19(void *particle); /* part_kill */
extern void Fa2a84657_FUN_002B9180(void *particle); /* part_kill */
extern void F15a8b7f0_FUN_002B9180(void *particle); /* part_kill */
extern void Fccb147a4_FUN_002B9180(void *particle, void *data); /* part_kill, which does not read data */
extern void Fa03721e9_FUN_002B9180(void *particle); /* part_kill */
extern void F7cacd225_FUN_002B9180(void *particle); /* part_kill */
extern void Fc3cb9262_FUN_002B9180(void *particle); /* part_kill */
extern void func_00282CC0_17(void *out, void *a, void *b); /* FastVecAdd */
extern void func_00282CC0_19(void *out, void *a, void *b); /* FastVecAdd */
extern void func_00282CC0_21(void *out, void *a, void *b); /* FastVecAdd */
extern void F15a8b7f0_FUN_00282CC0(void *out, void *a, void *b); /* FastVecAdd */
extern void Fa03721e9_FUN_00282CC0(void *out, void *a, void *b); /* FastVecAdd */
extern void Fc3cb9262_FUN_00282CC0(void *out, void *a, void *b); /* FastVecAdd */
extern void func_00282D30_12(void *out, void *vector, float scale); /* FastVecScale */
extern void func_00282D30_fa(void *out, void *vector, float scale); /* FastVecScale */
extern void F15a8b7f0_FUN_00282D30(void *out, void *vector, float scale); /* FastVecScale */
/* out and vector = vector * scale. */
extern void Fa2a84657_FUN_00282D48(void *out, void *vector, float scale); /* scale_vector_xyz_in_place */
/* out and a = a + b. */
extern void Fa2a84657_FUN_00282CD8(void *out, void *a, void *b); /* add_vectors */
extern float func_00283CE0_2(int value); /* IntToFloat */
extern float func_00283CE0_4(int value); /* IntToFloat */
extern float func_00283CE0_5(int value); /* IntToFloat */
extern float F7cacd225_FUN_00283CE0(int value); /* IntToFloat */
extern int func_00283CF0_6(float value); /* FloatToInt */
extern int Fc3cb9262_FUN_00283CF0(float value); /* FloatToInt */
extern int func_00283D38_3(int from, int to, float amount); /* FastTweenColor */
extern int func_00283D38_6(int from, int to, float amount); /* FastTweenColor */
extern int F7cacd225_FUN_00283D38(int from, int to, float amount); /* FastTweenColor */
extern int moby_forward_two_values_and_amount(int from, int to, float amount); /* FastTweenColor */
extern void func_00300190_2(void *out, void *position); /* vec_transform_or_copy */
extern void func_00300190_4(void *out, void *position); /* vec_transform_or_copy */
extern void Fccb147a4_FUN_00300190(void *out, void *position); /* vec_transform_or_copy */
/* part_spawn_fading is built from rac1-decomp's source and keeps the names it gave them. */
extern Particle *r1_func_00218928(int type); /* part_alloc */
extern int r1_func_001FA898(float value); /* FloatToInt */
extern void r1_func_001F9BF0(void *out, void *a, void *b); /* FastVecSub */
extern u8 *r1_D_L00_001B2400[]; /* the pictures of each particle type */

extern int func_001163B0(void); /* rand */
extern int math_lerp_int_fraction(int from, int to, float amount);
extern int math_fast_float_d(void *timer); /* FastDecTimer for a 32-bit timer */
extern int abs(int value);
extern void ApproachValue(float *value, float target, float step);
extern void vec_add_random_offset(void *vector, float amount);
extern float vec_distance_xy(void *a, void *b);
extern void vec_fast_normalize_helper(void *out, void *vector, float length); /* vec_scale_to_length without z */
extern void vec_fast_normalize(void *out, void *vector, void *normal); /* bounces the vector off a surface */
/* A direction in 32 bits, and back. */
extern void vec_pack_direction(void *vector, void *packed);
extern void vec_decode_byte_color(void *out, void *packed);
extern void lerp_vector(void *out, void *from, void *to, float amount);
extern void euler_to_matrix(void *matrix, void *angles);
extern void transform_vector(void *out, void *vector, void *matrix);
extern void matrix_mul_vec3(void *out, void *vector, void *matrix);
/* Takes step off the alpha of a colour; true when none is left. */
extern int moby_decrement_top_byte(void *color, int step);
/* A point at a distance along a path. */
extern void anim_sample_key_track(float distance, float spacing, void *path, int *point, float *along, void *out);

/* True when the line hits something; hit may be 0. */
extern int CollLine(void *from, void *to, int what, void *ignored_moby, void *hit);
extern int GetCollHitMaterial(void); /* COLL_WATER or something else */
/* Finds the mobys in a sphere, into g_nearby_mobys, and hits them when there is a hit; returns their number. */
extern int coll_process_hit(float radius, void *center, int what, void *ignored_moby, void *hit);
extern void part_queue_impact_effect(void *moby, int hit_kind, int flags, void *place, void *push,
                                     float damage);
extern void moby_queue_knockback_for_nodes(void *source, void *place, int *mobys, int count, int unk_10, int flags,
                                           int kind, int strength, float damage, float unk_0C, float unk_10f);
#define COLL_WATER 0
#define HIT_FROM_MOBY 0x10000 /* HitInfo.flags (rac1-decomp's meaning, assumed) */

extern Particle *part_spawn_debris(void *position, int mode, int flash_frames, int burst_frames, int piece_count,
                                   int piece_life, int hit_kind, float hit_strength, float speed);
extern Particle *part_spawn_debris_two_mode(void *position, int hit_frame, int mode, int burst_frames,
                                            int piece_count, int piece_life, int hit_kind, float hit_strength,
                                            float speed);
/* KEPT: the floats stand between the others, which keeps each argument in its register. */
extern Particle *part_spawn_owned_spark(void *owner, void *position, float yaw, float angle, int life, int kind,
                                        int alpha, void *offset);
extern Particle *part_spawn_scaled_smoke(void *position, void *velocity, int flags, void *owner, int scale, int far);
extern Particle *part_spawn_smoke(void *position, void *velocity, int flags, void *owner);
extern Particle *part_spawn_smoke_alt(void *position, void *velocity, int flags, void *owner);
extern void *part_spawn_puff(void *position, int color, float size, float size_step);
void *part_spawn_drifting(void *position, float size, void *surface_z, float size_step, int color);

extern int g_game_time[] __attribute__((sda));
extern char *g_particle_pool_base[] __attribute__((sda));
extern void *g_particle_drift_target MACRO_ADDR;
extern HeroState g_hero_state;
extern HeroState g_hero_state_basis_view; /* g_hero_state. KEPT: another linker name for it. */
extern f32 g_hero_position[]; /* HeroState.position */
extern f32 g_hero_up_vector[];
extern f32 g_hero_target_point[];
extern f32 g_camera_eye_state[];
extern f32 g_rotation_base_angle[]; /* the yaw of the camera (assumed). KEPT: an array, for the order of a load. */
extern f32 g_coll_hit_position[]; /* where CollLine hit */
extern f32 g_coll_hit_normal[]; /* 8 floats after g_coll_hit_position */
extern f32 g_collision_hit[]; /* the whole result: the position is at 8 */
extern int g_nearby_mobys[];
extern u8 *g_part_tex_burst_ember_table;
extern u8 *g_part_tex_drifting;
extern u8 *g_part_tex_smoke_table;
extern u8 *g_part_tex_spark_trail_table;
extern u8 *g_part_tex_split_spark_low_table;

/* Copy the xyz components and clear the fourth word. Adapted from RAC1. */
static __inline__ void particle_copy_xyz(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    *(int *)&dst[3] = 0;
}

/* ---- Simple particles, bubbles and drops ---- */

/* Frees a particle when its lifetime timer runs out. */
void part_free_when_expired(Particle *particle)
{
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}

#define BUBBLE_FADE_TIME 14 /* frames */

/* Moves a bubble: it grows, rises and sways to the sides of the screen. It fades out at the surface, or now and then
   shortly before it. */
void part_update_smoke_wisp(Particle *particle)
{
    Bubble *bubble = (Bubble *)particle->data;
    float step[3];
    float value;
    float sway;
    float side;
    unsigned int color;

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    if (particle->position[2] > bubble->surface_z) {
        *(int *)&bubble->velocity[2] = 0;
        if (particle->timer >= BUBBLE_FADE_TIME - 1) {
            particle->timer = BUBBLE_FADE_TIME - 2;
        }
    }
    if (bubble->surface_z < particle->position[2] + 0.8666667f) {
        if (math_random_int_below(20) == 0) {
            if (particle->timer >= BUBBLE_FADE_TIME - 1) {
                particle->timer = BUBBLE_FADE_TIME - 2;
            }
        }
    }
    if (particle->timer < BUBBLE_FADE_TIME) {
        color = particle->color;
        particle->color = (((int)(color >> 24) * particle->timer / BUBBLE_FADE_TIME) << 24) | (color & PARTICLE_RGB);
    }
    particle->size += 840.00006f;
    if (bubble->max_size < particle->size) {
        particle->size = bubble->max_size;
    }
    step[0] = bubble->velocity[0];
    step[1] = bubble->velocity[1];
    step[2] = bubble->velocity[2];
    vec_fast_normalize_helper(step, step, vec_length_xy(step) * 0.97f);
    FastVecAdd(particle->position, particle->position, step);
    ApproachValue(&step[2], 0.021666666f, 0.0013888889f);
    bubble->velocity[1] = step[1];
    bubble->velocity[0] = step[0];
    bubble->velocity[2] = step[2];
    bubble->angle = FastAddRotations(bubble->angle, bubble->turn_speed);
    side = FastAddRotations(g_rotation_base_angle[0], 1.5707965f /* 90 degrees */);
    sway = math_fast_sin_or_cos_b(bubble->angle) * bubble->sway;
    step[0] = math_fast_sin_or_cos_a(side) * sway;
    step[1] = math_fast_sin_or_cos_b(side) * sway;
    step[2] = 0.0f;
    FastVecAdd(particle->position, particle->position, step);
}

/* Moves a falling drop. By its mode it leaves a ring on water or a splat on other ground and is gone; else it fades
   out when its frames are over or it is below its floor. */
void part_update_falling_spark(Particle *particle)
{
    FallingDrop *drop = (FallingDrop *)particle->data;
    float next[4] __attribute__((aligned(16)));
    int mode = drop->mode;

    if (mode == DROP_HITS_NOTHING) {
        FastVecAdd(particle->position, particle->position, drop->velocity);
    } else if (mode == DROP_RINGS_ON_WATER) {
        FastVecAdd(next, particle->position, drop->velocity);
        if (!CollLine(particle->position, next, 2, 0, 0)) {
            goto move;
        }
        if (GetCollHitMaterial() == COLL_WATER) {
            part_spawn_drifting(g_coll_hit_position, 0.2f, g_particle_drift_target, 5250.0f, -1);
        }
        part_kill(particle);
        return;
    } else if (mode == DROP_RINGS_ON_HERO_WATER) {
        FastVecAdd(particle->position, particle->position, drop->velocity);
        if (particle->position[2] < g_hero_state.water_z) {
            void *surface_z = g_particle_drift_target;

            particle->position[2] = g_hero_state.water_z;
            part_spawn_drifting(particle->position, 0.2f, surface_z, 5250.0f, -1);
            part_kill(particle);
            return;
        }
    } else {
        FastVecAdd(next, particle->position, drop->velocity);
        if (!CollLine(particle->position, next, 2, 0, 0)) {
            goto move;
        }
        if (GetCollHitMaterial() != COLL_WATER) {
            g_collision_hit[10] += 0.05f;
            part_spawn_puff(&g_collision_hit[8], -1, 0.25f, 3150.0f);
        }
        part_kill(particle);
        return;
move:
        qcopy(particle->position, next);
    }
    drop->velocity[2] -= drop->gravity;
    particle->spin += 2;
    if ((--drop->frames <= 0) || (particle->position[2] < drop->floor_z)) {
        particle->color -= 16 * ONE_ALPHA;
        if (particle->color < 0) {
            part_kill(particle);
        }
    }
}

/* PARTICLE_SMOOTHED_DRIFT: Particle.data. */
typedef struct {
    /* 0x00 */ f32 place[4];
    /* 0x10 */ s32 max_color;
    /* 0x14 */ s32 half_life;
} CameraGlow;

/* Keeps a light at its place, a little towards the camera. It gets brighter for half of its life and then darker. */
void part_update_smoothed_drift(Particle *particle)
{
    CameraGlow *glow = (CameraGlow *)particle->data;
    float to_camera[4];
    int from_middle;
    float brightness;

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    FastVecSub(to_camera, g_camera_eye_state, glow->place);
    if (FastVecLength(to_camera) > 5.0f) {
        vec_scale_to_length(to_camera, to_camera, 1.25f);
    } else {
        FastVecScale(to_camera, to_camera, 0.25f);
    }
    FastVecAdd(particle->position, glow->place, to_camera);
    from_middle = abs(particle->timer - glow->half_life);
    brightness = (float)(glow->half_life - from_middle) / (float)glow->half_life;
    particle->color = math_lerp_int_fraction(0, glow->max_color, brightness);
}

/* ---- Fire and smoke that splits ---- */

#define SPLIT_MAX_ALPHA 0.08f
#define SPLIT_PICTURES 8

/* Adapted from RAC1 effect_particle_updates.c; measured against RAC2 retail. */
/* Updates a piece of fire: it grows, bounces off what it hits and hurts it, then shrinks. At the end of its time it
   splits in two. */
void part_update_splitting_spark(Particle *particle)
{
    VecQuad next;
    VecQuad from;
    HitInfo info;
    f32 off[4];
    SplittingSpark *spark;
    Particle *child;
    u8 *pictures;
    u8 flags;
    s32 turn_flags;
    s64 hit;
    f32 value, direction, alpha;

    spark = (SplittingSpark *)particle->data;
    if ((particle->timer != 0) && FastDecTimer(&particle->timer)) {
        f32 spread, neg_spread;

        spark->flags |= SPLIT_HAS_SPLIT | SPLIT_DIES;
        spread = particle->size / (func_00283CE0_2(spark->scale) * 28125.0f);
        particle->size *= 0.8f;
        value = math_random_float_range(0.5f, 0.7f);
        neg_spread = -spread;
        func_00282D30_12(next.f, spark, value);
        from.f[0] = particle->position[0] + math_random_float_range(neg_spread, spread);
        from.f[1] = particle->position[1] + math_random_float_range(neg_spread, spread);
        from.f[2] = particle->position[2] + math_random_float_range(neg_spread, spread);
        next.f[0] += math_random_float_range(-spark->velocity[0] * 0.2f, spark->velocity[0] * 0.2f);
        next.f[1] += math_random_float_range(-spark->velocity[1] * 0.2f, spark->velocity[1] * 0.2f);
        next.f[2] += math_random_float_range(-spark->velocity[2] * 0.2f, 0.0f);
        child = part_spawn_scaled_smoke(from.f, next.f,
                                        (spark->flags & SPLIT_HITS_NOTHING) | SPLIT_HAS_SPLIT | SPLIT_DIES,
                                        spark->owner, spark->scale, 128);
        if (child != 0) {
            child->timer = 2;
            child->size = particle->size;
        }
        func_00282D30_12(spark, spark, math_random_float_range(0.5f, 0.7f));
        spark->velocity[0] += math_random_float_range(-spark->velocity[0] * 0.2f, spark->velocity[0] * 0.2f);
        spark->velocity[1] += math_random_float_range(-spark->velocity[1] * 0.2f, spark->velocity[1] * 0.2f);
        spark->velocity[2] += math_random_float_range(-spark->velocity[2] * 0.2f, 0.0f);
        particle->position[0] += math_random_float_range(neg_spread, spread);
        particle->position[1] += math_random_float_range(neg_spread, spread);
        particle->position[2] += math_random_float_range(neg_spread, spread);
    }
    pictures = g_part_tex_smoke_table;
    {
        int picture = particle->texture - pictures[0];

        particle->texture = pictures[(particle->timer + spark->dying_time + picture) & (SPLIT_PICTURES - 1)];
    }
    FastVecAdd(next.f, particle->position, spark);
    hit = 0;
    if (spark->age > 3) {
        FastVecSub(from.f, particle->position, spark);
    } else {
        from.q = *(TI128 *)particle->position;
    }
    /* BUG: info is not set yet; the frames that use it set its push below. */
    func_00282D30_12(&info, &info, 0.01f);
    flags = spark->flags;
    if (flags & SPLIT_DIES) {
        if ((particle->color & PARTICLE_ALPHA) == 0) {
            goto kill;
        }
        spark->flags = flags | SPLIT_DIES;
        if (!(spark->flags & SPLIT_HITS_NOTHING)) {
            hit = CollLine(from.f, next.f, 4, spark->owner, 0) != 0;
        }
    } else {
        info.source = spark->owner;
        info.flags = HIT_FROM_MOBY | 1;
        info.damage = 1.0f;
        info.push.q = *(TI128 *)spark->velocity;
        if (flags & SPLIT_PUSHES_NOTHING) {
            vec_clear_128(&info);
        }
        info.has_push = 1;
        if (!(spark->flags & SPLIT_HITS_NOTHING)) {
            hit = CollLine(from.f, next.f, 0, spark->owner, &info) != 0;
        }
    }
    if (hit) {
        vec_scale_to_length(off, g_coll_hit_normal, 1.0f);
        vec_fast_normalize(spark, spark, g_coll_hit_normal);
        func_00282D30_12(spark, spark, 0.02f);
        vec_scale_to_length(off, g_coll_hit_normal, 0.055f);
        FastVecAdd(particle->position, g_coll_hit_normal - 8 /* g_coll_hit_position */, off);
        if ((particle->size < 200000.0f) && !(spark->flags & SPLIT_DIES)) {
            particle->size += particle->size;
        }
        spark->flags |= SPLIT_DIES;
    } else {
        qcopy(particle->position, next.f);
    }
    if (spark->flags & SPLIT_DIES) {
        spark->dying_time++;
        particle->size -= (func_00283CE0_2(spark->scale) * 8437.5f - func_00283CE0_2(spark->scale) * 937.5f)
                          * 0.069444448f;
        if (particle->size <= 0.0f) {
kill:
            part_kill(particle);
            return;
        }
    } else {
        particle->size += (func_00283CE0_2(spark->scale) * 8437.5f - func_00283CE0_2(spark->scale) * 937.5f)
                          * 0.055555556f;
    }
    alpha = func_00283CE0_2(spark->age) * 0.00024691358f + SPLIT_MAX_ALPHA;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    if (SPLIT_MAX_ALPHA < alpha) {
        alpha = SPLIT_MAX_ALPHA;
    }
    if (spark->flags & SPLIT_DIES) {
        alpha /= ((f32)spark->dying_time * 0.14285715f + 1.0f);
    }
    particle->color = (particle->color & PARTICLE_RGB) | (FloatToInt(alpha * 256.0f) << 24);
    spark->velocity[2] += 0.008f;
    if ((spark->age > 25) || (spark->flags & SPLIT_DIES)) {
        spark->velocity[0] *= 0.95f;
        spark->velocity[1] *= 0.95f;
    }
    turn_flags = spark->flags;
    direction = -1.0f;
    if (turn_flags & SPLIT_TURNS_FORWARD) {
        direction = 1.0f;
    }
    if (turn_flags & SPLIT_DIES) {
        spark->velocity[2] += 0.008f;
        value = func_00283CE0_2(spark->dying_time);
        spark->turn += direction * (-0.01f) / value;
    } else {
        spark->turn += direction * (-0.01f);
    }
    if (1.0f < spark->turn) {
        spark->turn -= 1.0f;
    }
    if (spark->turn < 0.0f) {
        spark->turn += 1.0f;
    }
    particle->spin = (s32)(spark->turn * 256.0f);
}

/* Adapted from RAC1 effect_particle_updates.c; measured against RAC2 retail. */
/* Updates a lighter piece of fire: like part_update_splitting_spark, but it does not bounce, and it looks for hits only
   in one of three frames, at random. */
void part_update_fading_split_spark(Particle *particle)
{
    VecQuad next, from;
    HitInfo info;
    SplittingSpark *spark = (SplittingSpark *)particle->data;
    Particle *child;
    f32 spread, neg_spread, alpha, value;
    s32 hit;
    u8 flags;
    u8 *pictures;

    if ((particle->timer != 0) && FastDecTimer(&particle->timer)) {
        spark->flags |= SPLIT_HAS_SPLIT | SPLIT_DIES;
        spread = particle->size * 0.0000011111111f;
        particle->size *= 0.8f;
        neg_spread = -spread;
        func_00282D30_12(&next, spark, math_random_float_range(0.5f, 0.7f));
        from.f[0] = particle->position[0] + math_random_float_range(neg_spread, spread);
        from.f[1] = particle->position[1] + math_random_float_range(neg_spread, spread);
        from.f[2] = particle->position[2] + math_random_float_range(neg_spread, spread);
        next.f[0] += math_random_float_range(-spark->velocity[0] * 0.2f, spark->velocity[0] * 0.2f);
        next.f[1] += math_random_float_range(-spark->velocity[1] * 0.2f, spark->velocity[1] * 0.2f);
        next.f[2] += math_random_float_range(-spark->velocity[2] * 0.2f, 0.0f);
        child = part_spawn_smoke(&from, &next, (spark->flags & SPLIT_HITS_NOTHING) | SPLIT_HAS_SPLIT | SPLIT_DIES,
                                 spark->owner);
        if (child) {
            child->timer = 2;
            child->size = particle->size;
        }
        func_00282D30_12(spark, spark, math_random_float_range(0.5f, 0.7f));
        spark->velocity[0] += math_random_float_range(-spark->velocity[0] * 0.2f, spark->velocity[0] * 0.2f);
        spark->velocity[1] += math_random_float_range(-spark->velocity[1] * 0.2f, spark->velocity[1] * 0.2f);
        spark->velocity[2] += math_random_float_range(-spark->velocity[2] * 0.2f, 0.0f);
        particle->position[0] += math_random_float_range(neg_spread, spread);
        particle->position[1] += math_random_float_range(neg_spread, spread);
        particle->position[2] += math_random_float_range(neg_spread, spread);
    }
    pictures = g_part_tex_smoke_table;
    {
        int picture = particle->texture - pictures[0];

        particle->texture = pictures[(particle->timer + spark->dying_time + picture) & (SPLIT_PICTURES - 1)];
    }
    FastVecAdd(&next, particle->position, spark);
    hit = 0;
    if (spark->age > 3) {
        FastVecSub(&from, particle->position, spark);
    } else {
        from.q = *(TI128 *)particle->position;
    }
    /* BUG: info is not set yet; the frames that use it set its push below. */
    func_00282D30_12(&info, &info, 0.01f);
    flags = spark->flags;
    if (flags & SPLIT_DIES) {
        if (!(particle->color & PARTICLE_ALPHA)) {
            goto kill;
        }
        spark->flags = flags | SPLIT_DIES;
        if (!math_random_int_below(3) && !(spark->flags & SPLIT_HITS_NOTHING)) {
            hit = CollLine(&from, &next, 0, spark->owner, 0) != 0;
        }
    } else {
        info.source = spark->owner;
        info.damage = 1.0f;
        info.push.q = *(TI128 *)spark->velocity;
        info.flags = 1;
        info.has_push = 1;
        if (!math_random_int_below(3) && !(spark->flags & SPLIT_HITS_NOTHING)) {
            hit = CollLine(&from, &next, 0, spark->owner, &info) != 0;
        }
    }
    if (hit) {
        spark->flags |= SPLIT_DIES;
    } else {
        qcopy(particle->position, &next);
    }
    if (spark->flags & SPLIT_DIES) {
        spark->dying_time++;
        particle->size -= 18055.555f;
        if (particle->size <= 0.0f) {
kill:
            part_kill(particle);
            return;
        }
    } else {
        particle->size += 14444.444f;
    }
    alpha = func_00283CE0_2(spark->age) * 0.00024691358f + SPLIT_MAX_ALPHA;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    if (SPLIT_MAX_ALPHA < alpha) {
        alpha = SPLIT_MAX_ALPHA;
    }
    if (spark->flags & SPLIT_DIES) {
        alpha /= (f32)spark->dying_time * 0.14285715f + 1.0f;
    }
    particle->color = (particle->color & PARTICLE_RGB) | (FloatToInt(alpha * 256.0f) << 24);
    spark->velocity[2] += 0.008f;
    if ((spark->age > 25) || (spark->flags & SPLIT_DIES)) {
        spark->velocity[0] *= 0.95f;
        spark->velocity[1] *= 0.95f;
    }
    {
        u8 turn_flags = spark->flags;

        /* The direction it turns in. */
        value = -1.0f;
        if (turn_flags & SPLIT_TURNS_FORWARD) {
            value = 1.0f;
        }
        if (turn_flags & SPLIT_DIES) {
            spark->velocity[2] += 0.008f;
            spark->turn += value * (-0.01f) / func_00283CE0_2(spark->dying_time);
        } else {
            spark->turn += value * (-0.01f);
        }
    }
    if (1.0f < spark->turn) {
        spark->turn -= 1.0f;
    }
    if (spark->turn < 0.0f) {
        spark->turn += 1.0f;
    }
    particle->spin = (s32)(spark->turn * 256.0f);
}

/* ---- Clouds, rings, lights and smoke ---- */

/* Updates a cloud: it drifts and slows down, moves along with what the hero stands on, and gets clearer until its time
   is over. */
void part_update_color_packed(Particle *particle)
{
    float velocity[4];
    float up[4];
    DriftingCloud *cloud;
    float max_alpha;
    float life;
    unsigned int color;

    if (func_00282978_9(&particle->timer)) {
        func_002B9180_13(particle);
        return;
    }
    cloud = (DriftingCloud *)particle->data;
    max_alpha = func_00283CE0_2(cloud->max_alpha);
    life = func_00283CE0_2(cloud->life);
    color = func_00283CF0_6(max_alpha * ((float)particle->timer / life));
    color = color << 24;
    color = color | (cloud->blue << 16);
    color = color | (cloud->green << 8);
    color = color | cloud->red;
    particle->color = color;
    velocity[3] = 0.0f;
    velocity[0] = cloud->velocity[0];
    velocity[1] = cloud->velocity[1];
    velocity[2] = cloud->velocity[2];
    func_00282CC0_17(particle->position, particle->position, velocity);
    if (particle->position[3] != 0.0f) {
        if (particle->position[3] == CARRIED_FROM_NOW) {
            func_00300190_4(particle->position, particle->position);
        }
        particle->position[3] = CARRIED_FROM_NOW;
    }
    func_00282D30_12(up, g_hero_up_vector, cloud->up_speed);
    func_00282CC0_17(velocity, velocity, up);
    func_00282D30_12(velocity, velocity, cloud->velocity_scale);
    cloud->velocity[0] = velocity[0];
    cloud->velocity[1] = velocity[1];
    cloud->velocity[2] = velocity[2];
    particle->spin += cloud->spin_speed;
    particle->size += cloud->size_step;
}

/* PARTICLE_BOUNDED_FADE: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ f32 size_step;
    /* 0x14 */ void *surface_z; /* a height it goes to when it is near (rac1-decomp's meaning, assumed) */
} Ripple;

/* Creates a flat ring at a position that drifts slowly in a random direction. Color -1: a faint grey. */
void *part_spawn_drifting(void *position, float size, void *surface_z, float size_step, int color)
{
    Particle *particle = part_alloc(PARTICLE_BOUNDED_FADE);
    Ripple *ripple;
    float angle;
    float speed;
    int own_color;

    if (particle) {
        qcopy(particle->position, position);
        if (color == -1) {
            own_color = ((math_random_int_below(6) + 20) << 24) | 0x808080;
        } else {
            own_color = color;
        }
        ripple = (Ripple *)particle->data;
        particle->color = own_color;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.25f, 2);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 1;
        particle->texture = *g_part_tex_drifting;
        particle->spin = func_001163B0();
        particle->timer = 4;
        particle->size = size * PARTICLE_SIZE_ONE;
        angle = math_random_angle();
        speed = math_random_float_range(0.0015f, 0.0025f);
        ripple->velocity[0] = math_fast_sin_or_cos_a(angle) * speed;
        ripple->velocity[1] = math_fast_sin_or_cos_b(angle) * speed;
        ripple->surface_z = surface_z;
        ripple->size_step = size_step;
        *(int *)&ripple->velocity[2] = 0;
    }
    return particle;
}

/* PARTICLE_SPINNING_SPARK: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 turn; /* Particle.spin as a float */
    /* 0x14 */ f32 turn_speed;
    /* 0x18 */ f32 *surface_z; /* may be 0 */
} SplashMotion;

/* Moves a splash: it grows, spins slower and slower, sticks to a water surface when it is near one, and fades out from
   the end of its timer on. */
void part_update_spinning_spark(Particle *particle)
{
    SplashMotion *splash = (SplashMotion *)particle->data;

    func_00282CC0_17(particle->position, particle->position, splash);
    particle->size += 5880.0f;
    splash->turn_speed *= 0.98f;
    splash->turn += splash->turn_speed;
    particle->spin = func_00283CF0_6(splash->turn);
    if (splash->surface_z) {
        if (math_fabs(particle->position[2] - *splash->surface_z) < 0.2f) {
            particle->position[2] = *splash->surface_z + 0.02f;
        }
    }
    if (--particle->timer == 0) {
        particle->color -= ONE_ALPHA;
        particle->timer = 1;
    }
    if (((u32)particle->color & PARTICLE_ALPHA) == 0) {
        part_kill(particle);
    }
}

/* PARTICLE_SLOWING_FADE: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ u8 spin_speed;
} SlowingFade;

/* Slows a particle a little each frame, grows it, and fades it out until it disappears. */
void part_update_slowing_fade(Particle *particle)
{
    SlowingFade *motion = (SlowingFade *)particle->data;
    int color;

    func_00282D30_fa(motion, motion, 0.975f);
    FastVecAdd(particle->position, particle->position, motion);
    particle->size += 14700.0f;
    particle->spin += motion->spin_speed;
    color = particle->color + 0xFE000000; /* 2 of 255 less alpha */
    particle->color = color;
    if (color < 0) {
        part_kill(particle);
    }
}

/* PARTICLE_COLOR_TWEEN: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 inv_half_life; /* 2 / its life */
    /* 0x14 */ s32 end_color; /* it starts and ends with this one */
    /* 0x18 */ s32 middle_color;
    /* 0x1C */ u8 spin_speed;
} ColorTween;

/* Moves and spins a particle and blends its color to a middle one and back over its lifetime. */
void part_update_color_tween(Particle *particle)
{
    ColorTween *tween = (ColorTween *)particle->data;

    particle->spin += tween->spin_speed;
    FastVecAdd(particle->position, particle->position, tween);
    particle->color = FastTweenColor(tween->middle_color, tween->end_color,
                                     math_fabs(IntToFloat(particle->timer) * tween->inv_half_life - 1.0f));
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}

/* Slows a particle, lets it rise slowly, and fades it out until it is clear or its timer ends. */
void part_update_drifting_fade(Particle *particle)
{
    float scratch[4]; /* the helpers write here what nothing reads */
    f32 *velocity;
    int color;

    velocity = (f32 *)particle->data;
    Fa2a84657_FUN_00282D48(scratch, velocity, 0.95f);
    velocity[2] += 0.0013888889f;
    Fa2a84657_FUN_00282CD8(scratch, particle->position, velocity);

    color = particle->color - 2 * ONE_ALPHA;
    particle->color = color;
    /* No alpha is left, or it went below 0: it never starts with more than 0x5F. */
    if ((((unsigned)(color & PARTICLE_ALPHA) - 1) > 0x5EFFFFFFu) || Fa2a84657_FUN_00282978(&particle->timer)) {
        Fa2a84657_FUN_002B9180(particle);
    } else {
        particle->size += (PARTICLE_SIZE_ONE - particle->size) * 0.07f;
        particle->spin++;
    }
}

/* PARTICLE_SIZE_TWEEN: Particle.data. */
typedef struct {
    /* 0x00 */ f32 size_start;
    /* 0x04 */ f32 size_end;
    /* 0x08 */ s32 color_start;
    /* 0x0C */ s32 color_end;
    /* 0x10 */ f32 inv_life; /* 1 / its life */
} SizeTween;

/* Goes from one size and color to another over the lifetime of the particle. */
void part_update_size_tween(Particle *particle)
{
    if (func_00282978_12(&particle->timer)) {
        func_002B9180_19(particle);
    } else {
        SizeTween *tween = (SizeTween *)particle->data;
        float left = func_00283CE0_5(particle->timer) * tween->inv_life;

        particle->color = func_00283D38_6(tween->color_end, tween->color_start, left);
        particle->size = ((tween->size_start - tween->size_end) * left + tween->size_end) * PARTICLE_SIZE_ONE;
    }
}

/* Moves a particle under gravity and animates it: over the first 6 frames its size goes halfway
   to the end size and its alpha drops to half, then it reaches the end size while fading out. It
   is removed when it leaves the world or its timer ends. */
void part_update_size_alpha_tween(Particle *particle)
{
    SizeAlphaTween *tween = (SizeAlphaTween *)particle->data;
    float velocity[4] __attribute__((aligned(16)));
    float progress;
    int alpha;

    particle->spin += tween->spin_speed;
    if (tween->life - particle->timer < 6) {
        progress = (float)(tween->life - particle->timer) * 0.2f;
        particle->size = tween->start_size
                         + ((tween->end_size + tween->start_size) * 0.5f - tween->start_size) * progress;
        {
            int half_alpha = tween->max_alpha >> 1;
            int max_alpha = tween->max_alpha;

            alpha = FloatToInt((float)max_alpha + (float)(half_alpha - max_alpha) * progress);
        }
    } else {
        progress = func_00283CE0_2(tween->life - 6);
        progress = (float)particle->timer / progress;
        particle->size = tween->end_size
                         + ((tween->end_size + tween->start_size) * 0.5f - tween->end_size) * progress;
        alpha = FloatToInt((float)(tween->max_alpha >> 1) * progress);
    }
    particle->color = (alpha << 24) | (particle->color & PARTICLE_RGB);
    particle_copy_xyz(velocity, tween->velocity);
    FastVecAdd(particle->position, particle->position, velocity);
    tween->velocity[2] -= tween->gravity;
    if (particle->position[3] != 0.0f) {
        if (particle->position[3] == CARRIED_FROM_NOW) {
            func_00300190_2(particle->position, particle->position);
        }
        particle->position[3] = CARRIED_FROM_NOW;
    }
    if (IS_OUTSIDE_WORLD(particle->position)) {
        part_kill(particle);
        return;
    }
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}

/* PARTICLE_TRAIL_EMITTER: Particle.data. */
typedef struct {
    /* 0x00 */ void *path;
    /* 0x04 */ f32 distance; /* along the path */
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 spacing; /* of the points of the path (assumed) */
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ Moby *owner; /* not hit by it */
} PathFire;

/* Moves fire along a path, fades it out in its last 7 frames, and hits the mobys near it. */
void part_update_trail_emitter(Particle *particle)
{
    PathFire *fire = (PathFire *)particle->data;
    TI128 place[2]; /* the first is only written */
    int point; /* not used, as along */
    float along;
    int count;

    place[0] = *(TI128 *)particle->position;
    fire->distance += fire->speed;
    anim_sample_key_track(fire->distance, fire->spacing, fire->path, &point, &along, particle->position);

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }

    {
        int frames = particle->timer;

        if ((float)frames < 7.5f) {
            particle->color = gfx_pack_color_floats(0.7f, 0.7f, 0.7f, IntToFloat(frames) * 0.010666667f);
        }
    }

    count = coll_process_hit(0.15f, particle->position, 16, fire->owner, 0);
    place[1] = *(TI128 *)particle->position;
    moby_queue_knockback_for_nodes(fire->owner, &place[1], g_nearby_mobys, count, 0, 0x810001, 2, 1, 2.0f, 1.0f, 1.0f);
}

/* Slows a particle, grows it, and dims its grey until it disappears. Particle.data is its velocity. */
void part_update_growing_dim(Particle *particle)
{
    int grey;
    int green;
    int blue;

    F15a8b7f0_FUN_00282D30(particle->data, particle->data, 0.975f);
    F15a8b7f0_FUN_00282CC0(particle->position, particle->position, particle->data);
    particle->size += 6300.0f;
    grey = *(u8 *)&particle->color - 4;
    if (grey <= 0) {
        F15a8b7f0_FUN_002B9180(particle);
    } else {
        green = (grey << 8) | 0x60000000;
        blue = (grey << 16) | green;
        particle->color = blue | grey;
    }
}

/* Moves a puff of smoke: it grows and spins slower and slower. It gets denser until 64 frames are left and then fades
   out. */
void part_update_drifting_spark(Particle *particle)
{
    SplashMotion *motion = (SplashMotion *)particle->data;

    FastVecAdd(particle->position, particle->position, motion);
    particle->size += 5880.0f;
    motion->turn_speed *= 0.98f;
    motion->turn += motion->turn_speed;
    particle->spin = FloatToInt(motion->turn);
    if (--particle->timer <= 0) {
        part_kill(particle);
    }
    if (particle->timer > 64) {
        particle->color = ((128 - particle->timer) << 24) | 0x808080;
    } else {
        particle->color = (particle->timer << 24) | 0x808080;
    }
}

/* ---- Burning ground, glows and dots ---- */

#define FIRE_PICTURES 8

/* Updates a spot of burning ground, or one of its flames: a glow, then a fire that throws flames and hurts the hero
   when he is close. */
void part_update_burst_effect(Particle *particle)
{
    BurstEffect *burst = (BurstEffect *)particle->data;
    VecQuad place;
    int i;
    float progress, life, speed;

    switch (burst->phase) {
    case BURST_FLASH: {
        float flash_frames = func_00283CE0_2(burst->flash_frames);

        particle->color = FastTweenColor(0xFF4080FF, 0,
                                         (flash_frames - func_00283CE0_2(particle->timer)) / flash_frames);
        if (FastDecTimer(&particle->timer)) {
            if (burst->mode == BURST_ONLY_FLASHES) {
                part_kill(particle);
            } else {
                burst->phase = BURST_THROW;
                particle->timer = burst->burst_frames;
            }
        }
        break;
    }
    case BURST_THROW:
        for (i = 0; i < burst->piece_count; i++) {
            qcopy(&place, particle->position);
            vec_add_random_offset(&place, 0.05f);
            /* The fire gets lower in its last 10 frames. */
            speed = 1.0f;
            if (particle->timer < 10) {
                speed = func_00283CE0_2(particle->timer) * 0.1f;
            }
            part_spawn_debris(&place, BURST_IS_PIECE, burst->flash_frames, burst->burst_frames, burst->piece_count,
                              burst->piece_life, burst->hit_kind, burst->hit_strength, speed);
        }
        if (FastDecTimer(&particle->timer)) {
            part_kill(particle);
        }
        {
            f32 *hero_position = g_hero_position;
            HeroState *hero;

            if (vec_distance_xy(particle->position, hero_position) < 0.3f) {
                hero = (HeroState *)((char *)hero_position - 0x80);
                if (hero->position[2] < particle->position[2] + 1.2f) {
                    FastVecSub(&place, hero_position, particle->position);
                    vec_scale_to_length(&place, &place, 1.0f);
                    place.f[2] = 1.0f;
                    part_queue_impact_effect(hero->moby, burst->hit_kind, 1, particle->position, &place,
                                             burst->hit_strength);
                }
            }
        }
        break;
    case BURST_PIECE:
        FastVecAdd(particle->position, particle->position, burst);
        life = func_00283CE0_2(burst->piece_life);
        progress = (life - func_00283CE0_2(particle->timer)) / life;
        particle->color = FastTweenColor((burst->alpha << 24) | 0x4060, 0x8FAFFF, progress);
        if (progress < 0.6f) {
            particle->size += 9030.0f;
        } else {
            particle->size -= 16800.0f;
        }
        particle->texture = g_part_tex_burst_ember_table[func_001163B0() & (FIRE_PICTURES - 1)];
        /* Every second particle of the pool turns the other way. */
        if ((((char *)particle - g_particle_pool_base[0]) >> 6) & 1) {
            particle->spin++;
        } else {
            particle->spin--;
        }
        if (FastDecTimer(&particle->timer)) {
            part_kill(particle);
        }
        break;
    }
}

/* PARTICLE_VIEW_ANCHORED: Particle.data. */
typedef struct {
    /* 0x00 */ f32 offset[4]; /* from the hero */
    /* 0x10 */ s32 follows_hero;
} TimedPicture;

/* rac1-decomp src/overlays/shared/alpha_fade_particle_updates.c: func_002C2FD8 */
/* Creates a picture that stays for a number of frames and goes with the hero if it has to. The picture is the first one
   of another particle type. */
Particle *part_spawn_fading(float size, void *position, int color, u8 spin, int texture_type, int blends, int life,
                            int follows_hero)
{
    Particle *particle = r1_func_00218928(PARTICLE_VIEW_ANCHORED);

    if (particle != 0) {
        TimedPicture *picture = (TimedPicture *)particle->data;

        picture->follows_hero = follows_hero;
        if (follows_hero == 1) {
            r1_func_001F9BF0(picture, position, g_hero_position);
        }
        qcopy(particle->position, position);
        particle->color = color;
        particle->draw_range = r1_func_001FA898(1.0f) + (2 << 4); /* PARTICLE_DRAW_RANGE(0.25f, 2) */
        if (blends != 0) {
            particle->blend = PARTICLE_BLENDS;
        } else {
            particle->blend = PARTICLE_ADDS;
        }
        particle->spin = spin;
        particle->shape = 0;
        particle->size = size * PARTICLE_SIZE_ONE;
        particle->texture = *r1_D_L00_001B2400[texture_type];
        particle->timer = life;
    }
    return particle;
}

/* Keeps a picture at the hero if it follows him, and removes it when its timer ends. */
void part_update_view_anchored(Particle *particle)
{
    TimedPicture *picture = (TimedPicture *)particle->data;

    if (picture->follows_hero == 1) {
        FastVecAdd(particle->position, g_hero_position, picture);
    }
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}

/* Moves a light in a straight line, along with the hero if it follows him, and fades it out. It is also removed when it
   leaves the world. */
void part_update_size_fade(Particle *particle)
{
    FlyingGlow *glow = (FlyingGlow *)particle->data;
    int clear_color;
    float left;

    if (glow->follows_hero == 1) {
        HeroState *hero = &g_hero_state_basis_view;

        particle->position[0] = hero->position[0] + glow->hero_offset[0];
        particle->position[1] = hero->position[1] + glow->hero_offset[1];
        particle->position[2] = hero->position[2] + glow->hero_offset[2];
        func_00282CC0_19(particle->position, particle->position, glow);
        glow->hero_offset[0] = particle->position[0] - hero->position[0];
        glow->hero_offset[1] = particle->position[1] - hero->position[1];
        glow->hero_offset[2] = particle->position[2] - hero->position[2];
    } else {
        func_00282CC0_19(particle->position, particle->position, glow);
    }

    if (IS_OUTSIDE_WORLD(particle->position)) {
        func_002B9180_15(particle);
        return;
    }

    if (func_00282978_11(&particle->timer)) {
        func_002B9180_15(particle);
        return;
    }

    clear_color = particle->color & PARTICLE_RGB;
    left = func_00283CE0_4(particle->timer - 1);
    /* KEPT: one statement: retail has no line label between the second call and the division, so no
       division padding (docs/build/compiler-notes.md). */
    particle->color = func_00283D38_3(clear_color, particle->color, left / func_00283CE0_4(particle->timer));
}

/* PARTICLE_STEP_FADE: Particle.data. */
typedef struct {
    /* 0x00 */ s16 alpha_step;
    /* 0x02 */ u8 mode; /* DOT_* */
    /* 0x03 */ u8 is_carried; /* it moves along with what the hero stands on (assumed) */
    /* 0x04 */ Moby *owner;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 offset[3]; /* from the owner */
} Dot;

/* Dot.mode. Another value: it stays where it is and fades. */
#define DOT_NEVER_FADES 1
#define DOT_ON_MOBY 2

/* Fades a dot by a fixed step each frame, at a place next to a moby if it has one, and removes it when it is clear. */
void part_update_step_fade(Particle *particle)
{
    Dot *dot = (Dot *)particle->data;
    int color;
    int alpha;

    switch (dot->mode) {
    case DOT_ON_MOBY:
        particle->position[0] = dot->owner->position[0] + dot->offset[0];
        particle->position[1] = dot->owner->position[1] + dot->offset[1];
        particle->position[2] = dot->owner->position[2] + dot->offset[2];
        break;
    case DOT_NEVER_FADES:
        goto carry;
    }
    color = particle->color;
    alpha = (color >> 24);
    alpha = alpha - dot->alpha_step;
    if (alpha <= 0) {
        Fccb147a4_FUN_002B9180(particle, dot);
        return;
    }
    particle->color = (color & PARTICLE_RGB) | (alpha << 24);
carry:
    if (dot->is_carried != 0) {
        Fccb147a4_FUN_00300190(particle->position, particle->position);
    }
}

/* ---- Sparks, splats and lights on mobys ---- */

/* PARTICLE_COLLIDING_SPARK: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 gravity; /* 0: the usual one */
    /* 0x10 */ f32 red;
    /* 0x14 */ f32 green;
    /* 0x18 */ f32 blue;
    /* 0x1C */ f32 alpha;
} WhiteSpark;

/* Moves a spark that shrinks and goes from white to red. Where it hits something it stays, twice as big. */
void UpdateCollidingSpark(Particle *particle)
{
    float next[4];
    WhiteSpark *spark;

    if (!particle) {
        return;
    }
    spark = (WhiteSpark *)particle->data;
    particle->size += -100.0f;
    FastVecAdd(next, particle->position, spark);
    if ((spark->velocity[0] != 0) || (spark->velocity[1] != 0) || (spark->velocity[2] != 0)) {
        if (CollLine(particle->position, next, 2, particle, 0)) {
            *(TI128 *)particle->position = *(TI128 *)g_coll_hit_position;
            vec_clear_128(spark);
            particle->size += particle->size;
        } else {
            *(TI128 *)particle->position = *(TI128 *)next;
            if (spark->gravity != 0) {
                spark->velocity[2] += spark->gravity;
            } else {
                spark->velocity[2] += -0.0063f;
            }
        }
    }
    if ((spark->alpha <= 0) || FastDecTimer(&particle->timer) || (particle->size < 0) || (next[0] < 0.01f) ||
        (next[1] < 0.01f) || (next[2] < 0.01f)) {
        part_kill(particle);
        return;
    }
    spark->red += -0.01f;
    if (spark->red < 0) {
        spark->red = 0;
    }
    spark->green += -0.03001f;
    if (spark->green < 0) {
        spark->green = 0;
    }
    spark->blue += -0.05f;
    if (spark->blue < 0) {
        spark->blue = 0;
    }
    if (spark->alpha < 0) {
        spark->alpha = 0;
    }
    particle->color = gfx_pack_color_floats(spark->red, spark->green, spark->blue, spark->alpha);
    particle->spin--;
}

/* Moves a splat, grows it, and takes 1 of 255 off its alpha every 2 frames until it is clear. */
void part_update_growing_step_fade(Particle *particle)
{
    GrowingSplat *splat = (GrowingSplat *)particle->data;

    Fa03721e9_FUN_00282CC0(particle->position, particle->position, splat);
    particle->size += splat->size_step;
    particle->spin++;
    if (--particle->timer == 0) {
        particle->color += 0xFF000000; /* 1 of 255 less alpha */
        particle->timer = 2;
    }
    if (((u32)particle->color & PARTICLE_ALPHA) == 0) {
        Fa03721e9_FUN_002B9180(particle);
    }
}

#define COLOR_ALPHA(particle) (((s8 *)&(particle)->color)[3]) /* signed */

/* Updates a light that goes around its owner and leaves a tail. The head circles the x axis of the owner at 2.25 from
   its middle, and that place in a circle of 0.28; a piece of the tail only fades. */
void part_update_attached_spark_emitter(Particle *particle)
{
    OrbitSpark *spark = (OrbitSpark *)particle->data;
    float offset[4], circle[4], angles[4], matrix[16];
    Particle *tail;

    if (spark->kind == ORBIT_SPARK_TAIL) {
        if (moby_decrement_top_byte(&particle->color, spark->alpha_step)) {
            part_kill(particle);
            return;
        }
        if (spark->owner) {
            offset[0] = spark->offset[0];
            offset[1] = spark->offset[1];
            offset[2] = spark->offset[2];
            FastVecScale(offset, offset, func_00283CE0_2(spark->number));
            FastVecAdd(particle->position, spark->owner->position, offset);
        }
        return;
    }
    if (FastDecTimer(&particle->timer) ||
        ((particle->timer < 10) && moby_decrement_top_byte(&particle->color, 16))) {
        part_kill(particle);
        return;
    }
    if (spark->kind == ORBIT_SPARK_HEAD) {
        part_spawn_owned_spark(0, particle->position, 0, 0, 10, ORBIT_SPARK_TAIL, COLOR_ALPHA(particle), 0);
    } else {
        offset[0] = spark->offset[0];
        offset[1] = spark->offset[1];
        offset[2] = spark->offset[2];
        tail = part_spawn_owned_spark(spark->owner, particle->position, 0, 0, 10, ORBIT_SPARK_TAIL,
                                      COLOR_ALPHA(particle), offset);
        if (tail) {
            ((OrbitSpark *)tail->data)->number = spark->number;
        }
    }
    if (spark->kind == ORBIT_SPARK_HEAD) {
        qcopy(particle->position, spark->owner->position);
        offset[0] = math_fast_sin_or_cos_a(spark->yaw) * 2.25f;
        offset[1] = math_fast_sin_or_cos_b(spark->yaw) * 2.25f;
        offset[2] = offset[0];
        offset[0] = 0;
        circle[0] = math_fast_sin_or_cos_a(spark->angle) * 0.28f;
        circle[1] = math_fast_sin_or_cos_b(spark->angle) * 0.28f;
        circle[2] = circle[0];
        circle[0] = 0;
        vec_clear_128(angles);
        angles[1] = spark->yaw;
        euler_to_matrix(matrix, angles);
        transform_vector(circle, circle, matrix);
        FastVecAdd(offset, offset, circle);
        matrix_mul_vec3(offset, offset, spark->owner->rot_rows);
        FastVecAdd(particle->position, particle->position, offset);
        spark->yaw = FastAddRotations(spark->yaw, 0.015998853f);
        spark->angle = FastAddRotations(spark->angle, 0.07272206f);
    }
}

/* PARTICLE_ATTACHED_ROTATING: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 inv_life; /* 1 / its life */
    /* 0x14 */ s16 max_alpha;
    /* 0x16 */ s16 mode; /* FLICKER_* */
    /* 0x18 */ s32 rgb;
    /* 0x1C */ Moby *owner;
} Flicker;

/* Flicker.mode: where it is. 1 to 3 are places in the pvars of the owner. */
#define FLICKER_FLIES 0
#define FLICKER_AT_PVARS_C0 1
#define FLICKER_AT_PVARS_1E0 2
#define FLICKER_AT_PVARS_D0 3
#define FLICKER_OVER_OWNER 4

/* Keeps a light on its moby (a point from the moby's pvars in modes 1 to 3, 0.2 above the
   moby in mode 4) or moves it by its velocity, turns it by a random step and sets its alpha from
   the time left. It is removed when it leaves the world or its timer ends. */
void part_update_attached_rotating(Particle *particle)
{
    Flicker *flicker = (Flicker *)particle->data;
    int spin;
    float alpha;

    if (IS_OUTSIDE_WORLD(particle->position)) {
        goto destroy;
    }
    if (flicker->mode == FLICKER_AT_PVARS_C0) {
        qcopy(particle->position, (char *)flicker->owner->pvars + 0xC0);
    } else if (flicker->mode == FLICKER_AT_PVARS_D0) {
        qcopy(particle->position, (char *)flicker->owner->pvars + 0xD0);
    } else if (flicker->mode == FLICKER_AT_PVARS_1E0) {
        qcopy(particle->position, (char *)flicker->owner->pvars + 0x1E0);
    } else if (flicker->mode == FLICKER_OVER_OWNER) {
        /* BUG: 0.2 is added to its own height, not the owner's, so it rises by that each frame. */
        float z = particle->position[2];

        qcopy(particle->position, flicker->owner->position);
        particle->position[2] = z + 0.2f;
    } else {
        FastVecAdd(particle->position, particle->position, flicker);
    }
    if (IS_OUTSIDE_WORLD(particle->position)) {
        goto destroy;
    }
    spin = particle->spin;
    spin += FloatToInt(math_random_signed_float_range(0.0f, 64.0f));
    if (spin > 255) {
        spin -= 255;
    }
    particle->spin = spin;
    if (FastDecTimer(&particle->timer)) {
destroy:
        part_kill(particle);
        return;
    }
    alpha = IntToFloat(particle->timer);
    {
        float max_alpha = IntToFloat(flicker->max_alpha);

        alpha = alpha * flicker->inv_life * max_alpha;
    }
    particle->color = (FloatToInt(alpha) << 24) | flicker->rgb;
}

/* Takes 1 of 255 off the alpha of a particle every 2 frames and removes it when it is clear. */
void part_step_fade_timer(Particle *particle)
{
    s16 *timer = &particle->timer;

    if (--*timer == 0) {
        particle->color += 0xFF000000; /* 1 of 255 less alpha */
        *timer = 2;
    }
    if ((particle->color & PARTICLE_ALPHA) == 0) {
        func_002B9180_7(particle);
    }
}

/* PARTICLE_ATTRACTED: Particle.data. */
typedef struct {
    /* 0x00 */ s32 velocity_start; /* packed (vec_pack_direction) */
    /* 0x04 */ s32 velocity_end; /* the same */
    /* 0x08 */ s32 color_far; /* its colour depends on how near the hero is */
    /* 0x0C */ s32 color_near;
    /* 0x10 */ s16 in_time; /* length of the first phase in frames; 0 when it is over */
    /* 0x12 */ s16 middle_time; /* the same of the second phase */
    /* 0x14 */ s16 out_time;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ f32 *target; /* a place that pulls it, unless its height is 0 */
} Attracted;

/* Updates a particle with up to three timed movement phases, colored by its distance to the
   hero's target point, and within 5 units of that point it is pulled toward its target. The first
   phase fades it in, the second blends one velocity into another, the last fades it out and then
   removes it. */
void part_update_attracted(Particle *particle)
{
    Attracted *motion = (Attracted *)particle->data;
    float velocity[4], start_velocity[4], end_velocity[4];
    float distance;

    if (g_game_time[0] & 1) {
        particle->spin++;
    }
    distance = fast_vec_dist(particle->position, g_hero_target_point);
    if ((distance < 5.0f) && (motion->target[2] > 0.0f)) {
        f32 *to_target = start_velocity;

        FastVecSub(to_target, motion->target, particle->position);
        if (FastVecLength(to_target) > 0.5f) {
            vec_scale_to_length(to_target, to_target, 0.1f / distance);
            FastVecAdd(particle->position, particle->position, to_target);
        } else {
            vec_scale_to_length(to_target, to_target, 0.005f);
            vec_pack_direction(to_target, &motion->velocity_end);
        }
    }
    /* From here on `distance` is how near it is: 1 up to 0.5 units, 0 from 3 units on. */
    distance = (2.5f - (distance - 0.5f)) * 0.4f;
    if (distance > 1.0f) {
        distance = 1.0f;
    } else if (distance < 0.0f) {
        distance = 0.0f;
    }
    particle->color = FastTweenColor(motion->color_far, motion->color_near, distance);
    if (motion->in_time) {
        /* KEPT: retail clears timer 0 of the machine here. */
        T0_COUNT = 0;
        vec_decode_byte_color(velocity, &motion->velocity_start);
        FastVecAdd(particle->position, particle->position, velocity);
        distance = func_00283CE0_2(particle->timer) / func_00283CE0_2(motion->in_time);
        particle->color = FastTweenColor(particle->color & PARTICLE_RGB, particle->color, 1.0f - distance);
        if (FastDecTimer(&particle->timer)) {
            motion->in_time = 0;
            particle->timer = motion->middle_time;
        }
    } else if (motion->middle_time) {
        vec_decode_byte_color(start_velocity, &motion->velocity_start);
        vec_decode_byte_color(end_velocity, &motion->velocity_end);
        lerp_vector(velocity, end_velocity, start_velocity,
                    func_00283CE0_2(particle->timer) / func_00283CE0_2(motion->middle_time));
        FastVecAdd(particle->position, particle->position, velocity);
        if (FastDecTimer(&particle->timer)) {
            motion->middle_time = 0;
            particle->timer = motion->out_time;
        }
    } else {
        int clear_color;

        vec_decode_byte_color(velocity, &motion->velocity_end);
        FastVecAdd(particle->position, particle->position, velocity);
        clear_color = particle->color & PARTICLE_RGB;
        particle->color = FastTweenColor(clear_color, particle->color,
                                         func_00283CE0_2(particle->timer) / func_00283CE0_2(motion->out_time));
        if (FastDecTimer(&particle->timer)) {
            part_kill(particle);
        }
    }
}

/* PARTICLE_SPINNING_FRAME: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[3]; /* nothing here reads what stands before spin_speed */
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 spin_speed;
} SpinningFrame;

/* Spins a particle and removes it when its size reaches zero. */
void part_update_spinning_frame(Particle *particle)
{
    f32 size = particle->size;

    particle->spin += ((SpinningFrame *)particle->data)->spin_speed;
    if (size <= 0.0f) {
        particle->size = 0.0f;
        part_kill(particle);
    }
}

/* PARTICLE_DRAGGED_FALLING: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ u8 unk_10[2];
    /* 0x12 */ u8 spin_speed;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ f32 size_step; /* used twice each frame */
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 alpha_step; /* each frame, after its timer */
} DraggedFalling;

/* Moves a particle with gravity and drag, keeps its size above a minimum while its timer runs, and then fades it
   out. */
void part_update_dragged_falling(Particle *particle)
{
    DraggedFalling *motion = (DraggedFalling *)particle->data;
    float speed;
    float value;

    particle->spin += motion->spin_speed;
    func_00282CC0_17(particle->position, particle->position, motion);
    motion->velocity[2] -= 0.003f;
    speed = vec_length_xy(motion);
    /* KEPT: rounding means that subtracting and adding 1.0f cannot be left out. */
    value = speed * 0.97f - 1.0f + 1.0f;
    value = value / speed;
    motion->velocity[0] *= value;
    motion->velocity[1] *= value;
    if (!FastDecTimer(&particle->timer)) {
        value = particle->size + motion->size_step * 2.0f;
        particle->size = value;
        if (value < 15000.0f) {
            particle->size = 15000.0f;
        }
    } else {
        if (moby_decrement_top_byte(&particle->color, motion->alpha_step)) {
            *(int *)&particle->size = 0;
            part_kill(particle);
        }
    }
}

/* Moves a grey particle and turns it back and clear as its time runs out. The fourth float of its velocity, at
   Particle.data, is its life. */
void part_update_scaled_color(Particle *particle)
{
    VecQuad velocity;
    float life;
    float left;
    int value;

    velocity.q = *(TI128 *)particle->data;
    life = velocity.f[3];
    velocity.f[3] = 0.0f;
    left = func_00283CE0_2(particle->timer) / life;
    value = func_00283CF0_6(left * 38.0f);
    particle->color = (value << 24) | 0x808080;
    value = func_00283CF0_6(left * 33.0f);
    particle->spin = value;
    func_00282CC0_17(particle->position, particle->position, &velocity);
    if (func_00282978_9(&particle->timer)) {
        func_002B9180_13(particle);
    }
}

/* The colours a jet trail ends with. */
#define JET_LIGHT_END 0x30FFFFFF
#define JET_FIRE_END 0x603F1008

/* Shrinks a piece of a trail and changes its color until it leaves the world or its timer ends. Particle.data is 1
   for a light trail and 0 for a fiery one. */
void part_update_shrinking_fade(Particle *particle)
{

    if (IS_OUTSIDE_WORLD(particle->position) || F7cacd225_FUN_00282978(&particle->timer)) {
        F7cacd225_FUN_002B9180(particle);
        return;
    }
    if (*(s32 *)particle->data != 0) {
        particle->size *= 0.99f;
        particle->color =
            F7cacd225_FUN_00283D38(JET_LIGHT_END, particle->color,
                                   F7cacd225_FUN_00283CE0(particle->timer - 1)
                                       / F7cacd225_FUN_00283CE0(particle->timer));
    } else {
        particle->size *= 0.95f;
        particle->color =
            F7cacd225_FUN_00283D38(JET_FIRE_END, particle->color,
                                   F7cacd225_FUN_00283CE0(particle->timer - 1)
                                       / F7cacd225_FUN_00283CE0(particle->timer));
    }
}

/* Updates a fire on the ground, or one of its flames: the fire makes flames and hits what is near it in one of every 10
   frames. */
void part_update_burst_ember(Particle *particle)
{
    BurstEmber *ember = (BurstEmber *)particle->data;
    VecQuad place;
    HitInfo info;
    int i;
    float progress, life, speed;

    switch (ember->phase) {
    case EMBER_THROWS:
        for (i = 0; i < ember->piece_count; i++) {
            qcopy(&place, particle->position);
            vec_add_random_offset(&place, 0.05f);
            /* The fire gets lower in its last 10 frames. */
            speed = 1.0f;
            if (particle->timer < 10) {
                speed = func_00283CE0_2(particle->timer) * 0.1f;
            }
            part_spawn_debris_two_mode(&place, 0, EMBER_IS_PIECE, ember->burst_frames, ember->piece_count,
                                       ember->piece_life, ember->hit_kind, ember->hit_strength, speed);
        }
        if (FastDecTimer(&particle->timer)) {
            part_kill(particle);
        }
        vec_clear_128(&info);
        {
            HeroState *hero = &g_hero_state;

            info.source = hero->moby;
            info.flags = HIT_FROM_MOBY;
            info.kind = 2;
            info.source_class = MOBY_CLASS_FIREBOOT_WEAPON;
            info.strength = 1;
            info.damage = 1.0f;
            info.has_push = 0;
        }
        if ((g_game_time[0] + ember->hit_frame) % 10 == 0) {
            coll_process_hit(0.2f, particle->position, 16, info.source, &info);
        }
        break;
    case EMBER_IS_PIECE:
        FastVecAdd(particle->position, particle->position, ember);
        life = func_00283CE0_2(ember->piece_life);
        progress = (life - func_00283CE0_2(particle->timer)) / life;
        particle->color = FastTweenColor((ember->alpha << 24) | 0x4060, 0x8FAFFF, progress);
        if (progress < 0.6f) {
            particle->size += 9030.0f;
        } else {
            particle->size -= 16800.0f;
        }
        particle->texture = g_part_tex_burst_ember_table[func_001163B0() & (FIRE_PICTURES - 1)];
        /* Every second particle of the pool turns the other way. */
        if ((((char *)particle - g_particle_pool_base[0]) >> 6) & 1) {
            particle->spin++;
        } else {
            particle->spin--;
        }
        if (FastDecTimer(&particle->timer)) {
            part_kill(particle);
        }
        break;
    }
}

/* ---- More fire, falling pieces and lights that follow ---- */

/* Adapted from RAC1 effect_particle_updates.c; measured against RAC2 retail. */
/* Updates a piece of fire like part_update_fading_split_spark, but it hardly rises, uses other pictures and does not
   have SPLIT_HITS_NOTHING. */
void part_update_split_spark_low_gravity(Particle *particle)
{
    VecQuad next, from;
    HitInfo info;
    SplittingSpark *spark = (SplittingSpark *)particle->data;
    Particle *child;
    f32 spread, neg_spread, alpha, value;
    s32 hit;
    u8 flags;
    u8 *pictures;

    if ((particle->timer != 0) && FastDecTimer(&particle->timer)) {
        spark->flags |= SPLIT_HAS_SPLIT | SPLIT_DIES;
        spread = particle->size * 0.0000011111111f;
        particle->size *= 0.8f;
        neg_spread = -spread;
        func_00282D30_12(&next, spark, math_random_float_range(0.5f, 0.7f));
        from.f[0] = particle->position[0] + math_random_float_range(neg_spread, spread);
        from.f[1] = particle->position[1] + math_random_float_range(neg_spread, spread);
        from.f[2] = particle->position[2] + math_random_float_range(neg_spread, spread);
        next.f[0] += math_random_float_range(-spark->velocity[0] * 0.2f, spark->velocity[0] * 0.2f);
        next.f[1] += math_random_float_range(-spark->velocity[1] * 0.2f, spark->velocity[1] * 0.2f);
        next.f[2] += math_random_float_range(-spark->velocity[2] * 0.2f, 0.0f);
        child = part_spawn_smoke_alt(&from, &next, SPLIT_HAS_SPLIT | SPLIT_DIES, spark->owner);
        if (child) {
            child->timer = 2;
            child->size = particle->size;
        }
        func_00282D30_12(spark, spark, math_random_float_range(0.5f, 0.7f));
        spark->velocity[0] += math_random_float_range(-spark->velocity[0] * 0.2f, spark->velocity[0] * 0.2f);
        spark->velocity[1] += math_random_float_range(-spark->velocity[1] * 0.2f, spark->velocity[1] * 0.2f);
        spark->velocity[2] += math_random_float_range(-spark->velocity[2] * 0.2f, 0.0f);
        particle->position[0] += math_random_float_range(neg_spread, spread);
        particle->position[1] += math_random_float_range(neg_spread, spread);
        particle->position[2] += math_random_float_range(neg_spread, spread);
    }
    pictures = g_part_tex_split_spark_low_table;
    {
        int picture = particle->texture - pictures[0];

        particle->texture = pictures[(particle->timer + spark->dying_time + picture) & (SPLIT_PICTURES - 1)];
    }
    FastVecAdd(&next, particle->position, spark);
    hit = 0;
    if (spark->age > 3) {
        FastVecSub(&from, particle->position, spark);
    } else {
        from.q = *(TI128 *)particle->position;
    }
    /* BUG: info is not set yet; the frames that use it set its push below. */
    func_00282D30_12(&info, &info, 0.01f);
    flags = spark->flags;
    if (flags & SPLIT_DIES) {
        if (!(particle->color & PARTICLE_ALPHA)) {
            goto kill;
        }
        spark->flags = flags | SPLIT_DIES;
        if (!math_random_int_below(3)) {
            hit = CollLine(&from, &next, 0, spark->owner, 0) != 0;
        }
    } else {
        info.source = spark->owner;
        info.damage = 1.0f;
        info.push.q = *(TI128 *)spark->velocity;
        info.flags = 1;
        info.has_push = 1;
        if (!math_random_int_below(3)) {
            hit = CollLine(&from, &next, 0, spark->owner, &info) != 0;
        }
    }
    if (hit) {
        spark->flags |= SPLIT_DIES;
    } else {
        qcopy(particle->position, &next);
    }
    if (spark->flags & SPLIT_DIES) {
        spark->dying_time++;
        particle->size -= 18055.555f;
        if (particle->size <= 0.0f) {
kill:
            part_kill(particle);
            return;
        }
    } else {
        particle->size += 14444.444f;
    }
    alpha = func_00283CE0_2(spark->age) * 0.00024691358f + SPLIT_MAX_ALPHA;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    if (SPLIT_MAX_ALPHA < alpha) {
        alpha = SPLIT_MAX_ALPHA;
    }
    if (spark->flags & SPLIT_DIES) {
        alpha /= (f32)spark->dying_time * 0.14285715f + 1.0f;
    }
    particle->color = (particle->color & PARTICLE_RGB) | (FloatToInt(alpha * 256.0f) << 24);
    spark->velocity[2] += 0.0002f;
    if ((spark->age > 25) || (spark->flags & SPLIT_DIES)) {
        spark->velocity[0] *= 0.95f;
        spark->velocity[1] *= 0.95f;
    }
    {
        u8 turn_flags = spark->flags;

        /* The direction it turns in. */
        value = -1.0f;
        if (turn_flags & SPLIT_TURNS_FORWARD) {
            value = 1.0f;
        }
        if (turn_flags & SPLIT_DIES) {
            spark->velocity[2] += 0.0002f;
            spark->turn += value * (-0.01f) / func_00283CE0_2(spark->dying_time);
        } else {
            spark->turn += value * (-0.01f);
        }
    }
    if (1.0f < spark->turn) {
        spark->turn -= 1.0f;
    }
    if (spark->turn < 0.0f) {
        spark->turn += 1.0f;
    }
    particle->spin = (s32)(spark->turn * 256.0f);
}

/* PARTICLE_PULSING_2: Particle.data. */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 timer; /* this type does not use Particle.timer */
    /* 0x06 */ s16 life; /* what the timer started with */
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 max_alpha;
} TwoPulses;

/* Makes a particle bright and dark twice over its lifetime. */
void part_update_pulsing_2(Particle *particle)
{
    float left;
    float wave;
    TwoPulses *pulse;

    if (particle == 0) {
        return;
    }
    pulse = (TwoPulses *)particle->data;
    if (FastDecTimer(&pulse->timer)) {
        part_kill(particle);
        return;
    }
    left = IntToFloat(pulse->timer) / IntToFloat(pulse->life);
    wave = math_fast_sin_or_cos_b(left * 6.283186f /* 360 degrees */);
    particle->color = (particle->color & PARTICLE_RGB)
                      + (FloatToInt(math_fabs(IntToFloat(pulse->max_alpha) * wave)) << 24);
}

/* PARTICLE_SPIN_FALLING: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 gravity;
    /* 0x10 */ f32 size_step;
    /* 0x14 */ u8 alpha_step; /* added each frame */
    /* 0x15 */ u8 spin_speed;
} SpinFalling;

/* Moves a falling particle that spins and changes its alpha and its size by a step each frame. */
void part_update_spin_falling(Particle *particle)
{
    float velocity[4] __attribute__((aligned(16)));
    SpinFalling *motion;
    f32 *position;
    int color;

    if (func_00282978_6(&particle->timer)) {
        func_002B9180_10(particle);
        return;
    }

    color = particle->color;
    motion = (SpinFalling *)particle->data;
    particle->color = (color & PARTICLE_RGB) | (((color >> 24) + motion->alpha_step) << 24);

    position = particle->position;
    velocity[0] = motion->velocity[0];
    velocity[1] = motion->velocity[1];
    velocity[2] = motion->velocity[2];
    velocity[3] = 0.0f;
    func_00282CC0_21(position, position, velocity);

    motion->velocity[2] -= motion->gravity;

    if (particle->position[3] != 0.0f) {
        if (particle->position[3] == CARRIED_FROM_NOW) {
            func_00300190_2(position, position);
        }
        particle->position[3] = CARRIED_FROM_NOW;
    }

    particle->spin += motion->spin_speed;
    particle->size += motion->size_step;
}

/* What many keyframed particles share: a colour and a size at each of a number of times. */
typedef struct {
    s32 *colors;
    s16 *sizes; /* in thousands */
    s16 *times; /* in frames */
    s16 last_index;
    s16 unk_0E;
    s16 life;
    s16 unk_12;
    f32 velocity_scale; /* each frame */
} ParticleKeyframes;

/* PARTICLE_KEYFRAMED: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ ParticleKeyframes *keyframes;
    /* 0x14 */ s16 index; /* the keyframe it goes on from */
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 spin_speed;
} Keyframed;

/* Moves a particle and steps through color and size keyframes over its lifetime. */
void part_update_keyframed(Particle *particle)
{
    Keyframed *motion = (Keyframed *)particle->data;
    ParticleKeyframes *keys = motion->keyframes;
    s16 elapsed;
    float duration, progress;

    func_00282D30_12(motion, motion, (keys->velocity_scale - 1.0f) + 1.0f);
    func_00282CC0_17(particle->position, particle->position, motion);
    particle->spin += motion->spin_speed;
    elapsed = keys->life - particle->timer;
    if ((keys->times[motion->index + 1] < elapsed) && (motion->index < keys->last_index)) {
        ++motion->index;
    }
    duration = func_00283CE0_2(keys->times[motion->index + 1] - keys->times[motion->index]);
    progress = (float)(elapsed - keys->times[motion->index]) / duration;
    particle->color =
        moby_forward_two_values_and_amount(keys->colors[motion->index], keys->colors[motion->index + 1], progress);
    particle->size = ((float)keys->sizes[motion->index]
                      + progress * (float)(keys->sizes[motion->index + 1] - keys->sizes[motion->index])) * 1000.0f;
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}

/* PARTICLE_MOBY_FOLLOWING_EMITTER: Particle.data. */
typedef struct {
    /* 0x00 */ Moby *target;
    /* 0x04 */ u8 unk_04[2];
    /* 0x06 */ s16 joint; /* of the target, -1: its position */
    /* 0x08 */ u8 unk_08[3];
    /* 0x0B */ s8 max_alpha;
} FollowingGlow;

#define MOBY_FLAG_2 2 /* Moby.flags: it is hidden (assumed) */

/* Follows the target of a light, or one of its joints, a little towards the camera. The alpha fades towards its limit
   while the target is shown and out otherwise. When the target is missing or gone the light fades out and is freed. */
void part_update_moby_following_emitter(Particle *particle)
{
    float joint[4];
    float to_camera[4];
    Moby *target;
    int alpha;
    int max_alpha;
    FollowingGlow *glow;

    if (particle == 0) {
        return;
    }
    particle->spin++;
    glow = (FollowingGlow *)particle->data;
    target = glow->target;
    if ((target == 0) || (target->state == MOBY_FREE) || (target->state == MOBY_DELETED)) {
        if (moby_decrement_top_byte(&particle->color, 4)) {
            part_kill(particle);
        }
        return;
    }
    alpha = particle->color >> 24;
    max_alpha = glow->max_alpha;
    if ((target->in_view != 0) && !(target->flags & MOBY_FLAG_2)) {
        if (alpha < max_alpha) {
            alpha += 4;
            if (max_alpha < alpha) {
                alpha = max_alpha;
            }
        }
    } else {
        alpha -= 4;
        if (alpha < 0) {
            alpha = 0;
        }
    }
    particle->color = (particle->color & PARTICLE_RGB) | (alpha << 24);
    if (glow->joint == -1) {
        qcopy(particle->position, glow->target->position);
        return;
    }
    moby_transform_joint_to_world(glow->target, glow->joint, joint);
    FastVecSub(to_camera, g_camera_eye_state, joint);
    vec_scale_to_length(to_camera, to_camera, 0.4f);
    FastVecAdd(particle->position, joint, to_camera);
}

/* Creates a spark that draws a streak behind it, from a start point, a velocity, a life and a gravity. */
Particle *part_spawn_trail_2(void *origin, void *velocity, int life, float gravity)
{
    float step[4] __attribute__((aligned(16)));
    Particle *particle;
    int near;
    SparkMotion *motion;

    particle = part_alloc(PARTICLE_SPARK_TRAIL);
    if (particle != 0) {
        particle->color = 0x7FFFFFFF;
        *(s32 *)&particle->size = 0x7FFFFFFF; /* the colour of the tail */
        near = func_00283CF0_6(2.0f);
        particle->draw_range = near + (2 << 4); /* PARTICLE_DRAW_RANGE(0.5f, 2) */
        particle->blend = PARTICLE_ADDS;
        particle->shape = 3; /* a line between two places (assumed) */
        particle->texture = *g_part_tex_spark_trail_table;
        motion = &((SparkTrail *)particle->data)->motion;
        qcopy_nc(motion, velocity);
        motion->gravity = gravity;
        qcopy_nc(particle->position, origin);
        vec_scale_to_length(step, motion, 0.9f);
        FastVecSub(((SparkTrail *)particle->data)->tail, origin, step);
        particle->timer = life;
        particle->position[3] = 0.05f;
        particle->spin = *(u8 *)&particle->timer - 15; /* how long it fades out */
        ((SparkTrail *)particle->data)->tail[3] = 2.0f;
    }
    return particle;
}

/* PARTICLE_DELAYED_SIZE_ALPHA: Particle.data. It begins like SizeAlphaTween. */
typedef struct {
    /* 0x00 */ f32 end_size;
    /* 0x04 */ f32 start_size;
    /* 0x08 */ s16 life; /* what the timer started with */
    /* 0x0A */ u8 spin_speed;
    /* 0x0B */ u8 max_alpha;
    /* 0x0C */ f32 velocity[3];
    /* 0x18 */ s32 delay; /* frames before it starts */
    /* 0x1C */ u8 unk_1C[2];
    /* 0x1E */ s16 first_part; /* frames */
} DelayedSizeAlpha;

/* Like the size and alpha tween, but the particle does not move, change or count down until its
   delay timer has fired. It is removed when it leaves the world or its timer ends. */
void part_update_delayed_size_alpha(Particle *particle)
{
    DelayedSizeAlpha *tween = (DelayedSizeAlpha *)particle->data;
    float velocity[4] __attribute__((aligned(16)));
    float progress;
    int elapsed, alpha;

    particle->spin += tween->spin_speed;
    if (math_fast_float_d(&tween->delay)) {
        elapsed = tween->life - particle->timer;
        if (elapsed < tween->first_part) {
            progress = (float)elapsed * 0.2f;
            particle->size = tween->start_size
                             + ((tween->end_size + tween->start_size) * 0.5f - tween->start_size) * progress;
            {
                int half_alpha = tween->max_alpha >> 1;
                int max_alpha = tween->max_alpha;

                alpha = FloatToInt((float)max_alpha + (float)(half_alpha - max_alpha) * progress);
            }
        } else {
            progress = func_00283CE0_2(tween->life - 6);
            progress = (float)particle->timer / progress;
            particle->size = tween->end_size
                             + ((tween->end_size + tween->start_size) * 0.5f - tween->end_size) * progress;
            alpha = FloatToInt((float)(tween->max_alpha >> 1) * progress);
        }
        particle->color = (alpha << 24) | (particle->color & PARTICLE_RGB);
        particle_copy_xyz(velocity, tween->velocity);
        FastVecAdd(particle->position, particle->position, velocity);
        if (IS_OUTSIDE_WORLD(particle->position)) {
            part_kill(particle);
            return;
        }
        if (FastDecTimer(&particle->timer)) {
            part_kill(particle);
            return;
        }
    }
    if (particle->position[3] != 0.0f) {
        if (particle->position[3] == CARRIED_FROM_NOW) {
            func_00300190_2(particle->position, particle->position);
        }
        particle->position[3] = CARRIED_FROM_NOW;
    }
}

/* PARTICLE_GROWING_FALLING: Particle.data. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 growth; /* of its size, more each frame */
    /* 0x14 */ f32 size;
    /* 0x18 */ u8 spin_speed;
} GrowingFalling;

/* Grows a particle and lets it fall, fading its color, until its timer ends. */
void part_update_growing_falling(Particle *particle)
{
    VecQuad velocity;
    GrowingFalling *motion = (GrowingFalling *)particle->data;
    float growth;

    growth = motion->growth + 0.001f;
    motion->growth = growth;
    motion->velocity[2] -= 0.003f;
    particle->size = motion->size * growth * PARTICLE_SIZE_ONE;
    velocity.q = *(TI128 *)motion;
    Fc3cb9262_FUN_00282CC0(particle->position, particle->position, &velocity);
    particle->color = (Fc3cb9262_FUN_00283CF0((float)particle->timer) << 24) | 0x00FFD2D2;
    particle->spin += motion->spin_speed;
    if (Fc3cb9262_FUN_00282978(&particle->timer)) {
        Fc3cb9262_FUN_002B9180(particle);
    }
}
