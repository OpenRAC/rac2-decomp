/* Updates a bouncing explosive projectile: flight with a particle trail, bounces that lose speed,
   a fading slide after the fourth bounce, then an explosion that damages everything in range.
   Needs -g (pre-div.s nop pairs) and hazard labels (two branch targets). The length is stored
   to the member before it is scaled: that store is deleted after allocation, but until then it
   keeps the call result alive past the multiplication, which ties the product to the scale. */
#include "common.h"

typedef unsigned int QuadWord __attribute__((mode(TI)));
typedef union { QuadWord word; float v[4]; } Vector;
typedef struct {
    Vector impulse;
    int owner, flags;
    unsigned char enabled, kind;
    unsigned short object_class;
    float damage;
    int active;
} DamageRequest;

typedef struct { float r, g, b; } Color;
typedef struct {
    unsigned char pad[0x10];
    Vector velocity;
    int timer;
    char *owner;
    short particle_timer, bounces;
    float fade_scale;
} ProjectileState;
/* The hit pointer is outside the GP-relative displacement range. */
extern char *g_hit_l00_result NOT_SDA;
typedef struct {
    char pad[0x18];
    char *owner;
    int flags;
    Vector position, pad30, normal;
} Collision;
extern Collision g_collision_result;
extern int g_hero_locked_flag;
extern Vector g_default_vector __attribute__((sda)) NOT_SDA;
extern char *g_area_hit_targets[];
extern unsigned char g_kilonoid_weapon_index NOT_SDA;
typedef struct {
    unsigned char pad[0x74];
    float damage;
    unsigned char rest[0x68];
} DamageTableRow;
extern DamageTableRow g_weapon_l00_table[];
extern Color g_bouncing_explosive_color;
extern float g_bouncing_explosive_probe_radius __attribute__((sda));
extern int g_bouncing_explosive_timer __attribute__((sda));
extern float g_bouncing_explosive_min_time __attribute__((sda));
extern float g_bouncing_explosive_slowdown __attribute__((sda));
extern float g_bouncing_explosive_bounce_damping __attribute__((sda));
extern float g_bouncing_explosive_friction __attribute__((sda));
extern int coll_test_point(Vector *, int, char *, float);
extern int math_fast_float_d(int *);
extern int FastDecTimer(short *);
extern void FastVecAdd(Vector *, const Vector *, const Vector *);
extern void FastVecSub(Vector *, const Vector *, const Vector *);
extern void moby_forward_position_call(void *, void *, int);
extern void FastVecScale(Vector *, const Vector *, float);
extern float FastVecDot(const Vector *, const Vector *);
extern void LerpVector4(Vector *, const Vector *, const Vector *, float);
extern int math_random_int_below(int);
extern float IntToFloat(int);
extern char *SpawnSpinningSparkParticle(Vector *, float, float, float, int, const Vector *, float, int, int);
extern int CollLine(Vector *, Vector *, int, char *, int);
extern void vec_scale_to_length(Vector *, const Vector *, float);
extern void vec_fast_normalize(Vector *, const Vector *, const Vector *);
extern int PlayMobySound(int, int, char *);
extern void vec_fast_normalize_helper(Vector *, const Vector *, float);
extern float vec_length_xy(const Vector *);
extern void vec_add_transformed_or_copy(Vector *, const Vector *, const Vector *);
extern int FloatToInt(float);
extern void vec_transform_or_copy(void *, void *);
extern int snd_play_from_class_bank(int, int, char *, int);
extern void SpawnExplosionEffects(void *, float, void *, float, void *, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void part_init_effect_record(char *, int, int, float);
extern int coll_process_hit(Vector *, int, char *, DamageRequest *, float);
extern int weapon_start_health_drain(char *, int, int);
extern void moby_mark_spawned(void *);
extern float FastAddRotations(float, float);

/* Per-frame update of a bouncing explosive. The status byte at +0x20 selects the phase: 0 and 1
   in flight (1 becomes 0 once it starts to fall), 2 sliding along the ground and changing color,
   3 exploding, which damages everything within 6 units and removes it. Hitting something other
   than its owner, or the timer running out, sets phase 3. It also spins faster the faster it
   moves. */
void UpdateBouncingExplosive(char *object)
{
    union {
        DamageRequest request;
        Color color;
        struct { Vector end, normal, scaled; } motion;
    } scratch;
    Vector point, temporary, vertical, tangent;
    ProjectileState *state = *(ProjectileState **)(object + 0x68);
    char *particle;
    char **hit;
    int count, i, spin, crossed;
    int red, green, blue;
    float speed, fade, damage, dot, minimum;

    if (coll_test_point((Vector *)(object + 0x10), 0, object, 0.64999998f) != 0 &&
        g_hit_l00_result != 0 && g_hit_l00_result != state->owner)
        *(unsigned char *)(object + 0x20) = 3;
    if (math_fast_float_d(&state->timer) != 0)
        *(unsigned char *)(object + 0x20) = 3;
    switch (*(unsigned char *)(object + 0x20)) {
    case 0:
    case 1:
        FastVecAdd(&scratch.motion.end, (Vector *)(object + 0x10), (&state->velocity));
        moby_forward_position_call(object, &scratch.motion.normal, 0);
        FastVecScale(&scratch.motion.scaled, &scratch.motion.normal, state->velocity.v[3]);
        FastVecAdd((&state->velocity), (&state->velocity), &scratch.motion.scaled);
        if (g_hero_locked_flag != 0) {
            if (*(unsigned char *)(object + 0x20) == 1 && FastVecDot((&state->velocity), &scratch.motion.normal) > 0.0f)
                *(unsigned char *)(object + 0x20) = 0;
        } else if (*(unsigned char *)(object + 0x20) == 1) {
            if (state->velocity.v[2] < 0.0f)
                *(unsigned char *)(object + 0x20) = 0;
        }
        FastDecTimer(&state->particle_timer);
        if (state->particle_timer != 0) {
            for (i = 0; i < 3; ++i) {
                float third = 0.3333f;
                float life_range = 45000.0f;
                float one = 1.0f;
                float life_min = 5000.0f;
                float life;
                QuadWord copy = ((Vector *)(object + 0x10))->word;
                temporary.word = copy;
                LerpVector4(&point, &temporary, &scratch.motion.end, (float)i * third);
                spin = math_random_int_below(6);
                if (math_random_int_below(2) != 0) spin = -spin;
                fade = IntToFloat(g_bouncing_explosive_timer);
                life = (float)state->particle_timer;
                life /= fade;
                particle = SpawnSpinningSparkParticle(&point, 0.025f, one, one, spin, &g_default_vector,
                                        life * life_range + life_min, (int)0x80808080, 1);
                if (particle != 0) {
                    char *properties;
                    *(short *)(particle + 0xa) = 120;
                    properties = particle + 0x20;
                    *(int *)(properties + 4) = 2;
                    *(unsigned char *)(properties + 0xa) = 127;
                    *(unsigned char *)(properties + 0xb) = *(unsigned char *)(particle + 0xa);
                }
            }
        }
        if (CollLine((Vector *)(object + 0x10), &scratch.motion.end, 0, object, 0) != 0 &&
            (g_collision_result.owner == 0 || g_collision_result.owner != state->owner))
            qcopy((Vector *)(object + 0x10), &g_collision_result.position);
        else
            qcopy((Vector *)(object + 0x10), &scratch.motion.end);
        if (g_hero_locked_flag != 0) {
            FastVecSub(&point, (Vector *)(object + 0x10), &g_collision_result.position);
            crossed = FastVecDot(&point, &scratch.motion.normal) > 0.0f;
        } else {
            crossed = ((Vector *)(object + 0x10))->v[2] - g_collision_result.position.v[2] < 0.0f;
        }
        if (coll_test_point((Vector *)(object + 0x10), 0, object, g_bouncing_explosive_probe_radius) == 0) break;
        if (*(unsigned char *)(object + 0x20) != 0 && !crossed) break;
        if (g_collision_result.owner != 0 && g_collision_result.owner == state->owner) break;
        vec_scale_to_length(&point, &g_collision_result.normal, g_bouncing_explosive_probe_radius);
        FastVecAdd((Vector *)(object + 0x10), &g_collision_result.position, &point);
        vec_fast_normalize((&state->velocity), (&state->velocity), &g_collision_result.normal);
        PlayMobySound(1, 0, object);
        if (*(unsigned char *)(object + 0x20) == 0) {
            *(unsigned char *)(object + 0x20) = 3;
            ++state->bounces;
            if (state->bounces == 1) {
                vec_fast_normalize_helper((&state->velocity), (&state->velocity), g_bouncing_explosive_friction * 0.016666668f);
                if (g_hero_locked_flag != 0) {
                    dot = FastVecDot((&state->velocity), &scratch.motion.normal);
                    FastVecScale(&temporary, &scratch.motion.normal, -dot);
                    FastVecSub(&vertical, (&state->velocity), &temporary);
                    FastVecScale(&temporary, &temporary, g_bouncing_explosive_bounce_damping);
                    FastVecAdd((&state->velocity), &vertical, &temporary);
                } else {
                    state->velocity.v[2] *= g_bouncing_explosive_bounce_damping;
                }
                vec_add_transformed_or_copy((&state->velocity), (&state->velocity), (Vector *)(object + 0x10));
            } else {
                FastVecScale(&temporary, (&state->velocity), g_bouncing_explosive_bounce_damping);
                speed = vec_length_xy(&temporary);
                minimum = g_bouncing_explosive_min_time * 0.016666668f;
                if (speed < minimum) {
                    vec_fast_normalize_helper((&state->velocity), (&state->velocity), minimum);
                    if (g_hero_locked_flag != 0) {
                        dot = FastVecDot((&state->velocity), &scratch.motion.normal);
                        FastVecScale(&vertical, &scratch.motion.normal, -dot);
                        FastVecSub(&tangent, (&state->velocity), &vertical);
                        FastVecScale(&vertical, &vertical, g_bouncing_explosive_bounce_damping);
                        FastVecAdd((&state->velocity), &tangent, &vertical);
                    } else {
                        state->velocity.v[2] *= g_bouncing_explosive_bounce_damping;
                    }
                    vec_add_transformed_or_copy((&state->velocity), (&state->velocity), (Vector *)(object + 0x10));
                } else {
                    qcopy((&state->velocity), &temporary);
                }
            }
        }
        if (state->bounces >= 4) {
            *(unsigned char *)(object + 0x20) = 2;
            if (g_hero_locked_flag != 0) {
                dot = FastVecDot((&state->velocity), &scratch.motion.normal);
                FastVecScale(&temporary, &scratch.motion.normal, -dot);
                FastVecSub((&state->velocity), (&state->velocity), &temporary);
            } else state->velocity.v[2] = 0.0f;
            {
                float min;
                state->velocity.v[3] = vec_length_xy(&state->velocity);
                state->velocity.v[3] *= g_bouncing_explosive_bounce_damping;
                min = g_bouncing_explosive_min_time * 0.016666668f;
                if (state->velocity.v[3] < min)
                    state->velocity.v[3] = min;
            }
            vec_scale_to_length((&state->velocity), (&state->velocity), state->velocity.v[3]);
            vec_add_transformed_or_copy((&state->velocity), (&state->velocity), (Vector *)(object + 0x10));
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
            float slowdown = (g_bouncing_explosive_slowdown - 1.0f) + 1.0f;
            float min = g_bouncing_explosive_min_time * 0.016666668f;
            unsigned int packed = blue << 16;
            packed |= 0xff000000;
            packed |= green << 8;
            packed |= red;
            *(unsigned int *)(object + 0x78) = packed;
            state->velocity.v[3] *= slowdown;
            if (state->velocity.v[3] < min)
                state->velocity.v[3] = min;
        }
        vec_scale_to_length((&state->velocity), (&state->velocity), state->velocity.v[3]);
        FastVecAdd((Vector *)(object + 0x10), (Vector *)(object + 0x10), (&state->velocity));
        vec_transform_or_copy((Vector *)(object + 0x10), (Vector *)(object + 0x10));
        break;
    case 3:
        damage = ((DamageTableRow *)(g_kilonoid_weapon_index * 0xe0 + (int)g_weapon_l00_table))->damage;
        snd_play_from_class_bank(5, 0, object, 0xb02);
        SpawnExplosionEffects(object, 0.0f, (&state->velocity), 0.0f, (Vector *)(object + 0x10), 5, 2, 4,
                     6.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1, -1, 0, 0x810001);
        part_init_effect_record((char *)&scratch.request, (int)object, 0x810000, damage);
        scratch.request.enabled = 2;
        scratch.request.kind = 1;
        scratch.request.object_class = *(unsigned short *)(object + 0xaa);
        count = coll_process_hit((Vector *)(object + 0x10), 0x10, object, &scratch.request, 6.0f);
        if (count > 0) {
        int remaining = count;
        hit = g_area_hit_targets;
        do {
            weapon_start_health_drain(*hit, 61, *(int *)(object + 0xb8));
            ++hit;
            --remaining;
        } while (remaining != 0);
        }
        moby_mark_spawned(object);
        return;
    }
    if (*(unsigned char *)(object + 0x20) < 2) speed = vec_length_xy(&state->velocity);
    else if (*(unsigned char *)(object + 0x20) == 2) speed = state->velocity.v[3];
    else return;
    {
        float lo = 0.0033333336f;
        float hi = 0.10000001f;
        float ratio;
        if (speed < lo) speed = lo;
        if (speed > hi) speed = hi;
        speed -= lo;
        ratio = speed / (hi - lo);
        *(float *)(object + 0xf4) = FastAddRotations((ratio * 7.0f + 1.0f) * 0.017453294f,
                                               *(float *)(object + 0xf4));
    }
}
