/* func_L00_0038E880: impact burst (shards, splash, ring and sparks).
 * Spill slots follow gcse's PRE hash-bucket order, S = (insns at gcse / 2) | 1;
 * retail's order of the &random/&shard reaching registers (0xC8/0xCC) needs
 * S = 253. The set-once constant locals and per-site copies of object, data,
 * normal, velocity, scale, height and the colour channels each add one insn at
 * gcse and leave the final code unchanged (cprop folds them).
 */
#include "common.h"
typedef int BurstQuad __attribute__((mode(TI)));
typedef union { BurstQuad q; float f[4]; } BurstVector;
typedef struct { BurstQuad q[5]; } BurstTemplate __attribute__((aligned(16)));
typedef struct { unsigned char pad[4]; unsigned char enabled; unsigned char rest[0xDB]; } BurstWeapon;
typedef struct { char pad[0x160]; float shake; int unused; int duration, timer; } BurstCamera;
typedef struct { char pad[0x2C]; unsigned char *texture; } BurstParticles;

extern BurstTemplate g_particle_packet_template;
extern unsigned char g_item_slot_to_record[];
extern BurstWeapon g_weapon_l00_table[];
extern char g_camera_l00_position[];
extern BurstCamera g_scalar_transition_state;
extern BurstParticles g_effect_definitions;
extern float IntToFloat(int);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern float FastVecDot(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float math_random_float_range(float, float);
extern int math_random_int_range(int, int);
extern void *part_spawn_spinning_debris(void *, void *, int, int, int);
extern float coll_get_ground_height_at_position(char *, char *);
extern void *part_spawn_bubble(char *, char *, float, float);
extern int snd_play_from_class_bank(int, int, void *, int);
extern float coll_probe_ground_height_below(void *, int, float);
extern float coll_get_ground_height_under_object(void *);
extern float math_random_angle(void);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern void *SpawnDistanceFadedParticle(void *, void *, unsigned int, float, float, int, float, int, int);
extern int math_lerp_int_fraction(int, int, float);
extern void *part_spawn_spark(void *, void *, int, int, float, int, int, int, int, int);
extern void *moby_spawn_template_effect(void *, void *, int, void *);
extern void moby_mark_spawned(void *);

/* Makes the big burst when a shot lands: flying shards, splash, glowing sparks, sound and camera shake. Then removes the object. */
void part_l00_spawn_impact_burst(char *object, BurstVector *velocity, BurstVector *normal)
{
    int *object_pvars = *(int **)(object + 0x68);
    BurstTemplate tmpl;
    BurstVector delta, projected, shard, random, drift, point;
    float scale, distance, height, ground;
    int shade_color;
    BurstWeapon *weapon;
    char *raised_object, *lowered_object, *probe_object, *flagged_object, *sound_object, *center_object;
    int *pvars;
    int sound_index, sound_value, sound_kind;

    tmpl = g_particle_packet_template;
    scale = 1.0f + IntToFloat(((BurstWeapon *)(g_item_slot_to_record[12] * 224 + (int)g_weapon_l00_table))->enabled != 0);
    FastVecScale(velocity, velocity, scale);
    FastVecSub(&delta, g_camera_l00_position, object + 0x10);
    distance = FastVecLength(&delta);
    raised_object = object;
    lowered_object = object;
    probe_object = object;
    {
        int i;
        int lifetime_min = 60, lifetime_max = 120, debris_mode = 0;
        BurstVector *normal_a = normal, *normal_b = normal, *normal_c = normal, *base_velocity = velocity;
        char *shard_object = object;
        float shard_scale = scale;
        for (i = 9; i >= 0; --i) {
            int lifetime;
            random.q = 0;
            random.f[0] = math_random_float_range(-1.0f, 1.0f);
            random.f[1] = math_random_float_range(-1.0f, 1.0f);
            shard.q = random.q;
            vec_scale_to_length(&projected, normal_a, FastVecDot(&shard, normal_b));
            FastVecSub(&shard, &shard, &projected);
            vec_scale_to_length(&projected, normal_c, math_random_float_range(0.0f, 1.0f));
            FastVecAdd(&shard, &shard, &projected);
            vec_scale_to_length(&shard, &shard, shard_scale * math_random_float_range(3.5f, 6.5f) * (1.0f / 60.0f));
            FastVecAdd(&shard, &shard, base_velocity);
            lifetime = math_random_int_range(lifetime_min, lifetime_max);
            weapon = &g_weapon_l00_table[g_item_slot_to_record[12]];
            part_spawn_spinning_debris(shard_object + 0x10, &shard, lifetime, debris_mode,
            weapon->enabled != 0);
        }
    }
    *(float *)(raised_object + 0x18) += 1.0f;
    height = coll_get_ground_height_at_position(probe_object + 0x10, (char *)&shard);
    *(float *)(lowered_object + 0x18) -= 1.0f;
    flagged_object = object;
    sound_object = object;
    center_object = object;
    pvars = object_pvars;
    sound_index = 22;
    sound_value = 0;
    sound_kind = 0;
    {
        int i;
        char *bubble_object = object;
        float bubble_floor = height, bubble_scale = scale;
        for (i = 149; i >= 0; --i) {
            drift.q = 0;
            drift.f[0] = math_random_float_range(-1.0f, 1.0f);
            drift.f[1] = math_random_float_range(-1.0f, 1.0f);
            drift.f[2] = math_random_float_range(-0.5f, 2.0f);
            random.q = drift.q;
            vec_scale_to_length(&random, &random, bubble_scale * math_random_float_range(4.0f / 60.0f, 8.0f / 60.0f));
            part_spawn_bubble(bubble_object + 0x10, (char *)&random, math_random_float_range(0.05f, 0.1f) * 210000.0f, bubble_floor);
        }
    }
    pvars[0] = 0;
    flagged_object[0xBC] = 0;
    snd_play_from_class_bank(sound_index, sound_value, sound_object, sound_kind);
    {
    short red = 0x60;
    short green = 0x60;
    short blue = 0x7F;
    int delay = 0;

    random.q = *(BurstQuad *)(center_object + 0x10);
    random.f[2] += 3.5f;
    height = coll_probe_ground_height_below(&random, 0, 0.5f);
    ground = coll_get_ground_height_under_object(&random);
    if (height != ground && height - ground < 1.2f) {
        {
            int i;
            int count = 100, alpha = 0x16, on = 1;
            char *ring_object = object;
            float ring_height = height, ring_floor = height;
            short blue_a = blue, blue_b = blue, green_a = green, green_b = green, red_a = red, red_b = red;
            for (i = 0; i < count; i++) {
                float radius, angle, half;
                int start_color, end_color;
                point.q = 0;
                point.f[0] = math_random_float_range(-0.012500001f, 0.012500001f);
                point.f[1] = math_random_float_range(-0.012500001f, 0.012500001f);
                point.f[2] = math_random_float_range(4.0f / 60.0f, 14.0f * (1.0f / 60.0f));
                drift.q = point.q;
                radius = math_random_float_range(0.0f, 0.35f);
                half = 0.5f;
                angle = math_random_angle();
                point.f[0] = math_fast_sin_or_cos_a(angle) * radius;
                point.f[1] = math_fast_sin_or_cos_b(angle) * radius;
                point.f[2] = 0.0f;
                FastVecAdd(&point, &point, ring_object + 0x10);
                radius *= 8.0f / 60.0f;
                point.f[2] = ring_height + half;
                drift.f[2] -= radius;
                start_color = (alpha << 24) | (blue_a << 16) | (green_a << 8);
                end_color = (blue_b << 16) | (green_b << 8);
                SpawnDistanceFadedParticle(&point, &drift, delay, math_random_float_range(0.25f, 1.0f), ring_floor,
                start_color | red_a, 1.0f / 180.0f, end_color | red_b, on);
            }
        }
        shade_color = (0x7F << 24) | (blue << 16) | (green << 8);
        {
            int i;
            int count = 20, bright_base_color = 0x7F000000, dark_base_color = 0, frames_min = 90, frames_max = 150, one = 1, ntex = -1, zero = 0;
            char *spark_object = object;
            int glow_base_color = shade_color;
            short spark_red = red;
            float spark_floor = height;
            for (i = 0; i < count; i++) {
                int spark_color, spark_end_color;
                float life;
                spark_color = math_lerp_int_fraction(bright_base_color, glow_base_color | spark_red, math_random_float_range(0.25f, 1.0f));
                spark_end_color = math_lerp_int_fraction(dark_base_color, ((blue / 2) << 16) | ((green / 2) << 8) | (red / 2), math_random_float_range(0.5f, 1.0f));
                point.f[0] = math_random_float_range(-3.0f, 3.0f);
                point.f[1] = math_random_float_range(-3.0f, 3.0f);
                point.f[2] = math_random_float_range(4.0f / 60.0f, 14.0f * (1.0f / 60.0f));
                vec_scale_to_length(&point, &point, math_random_float_range(1.5f, 3.0f) * (1.0f / 60.0f));
                point.f[2] = math_random_float_range(3.0f, 6.0f) * (1.0f / 60.0f);
                drift.q = *(BurstQuad *)(spark_object + 0x10);
                drift.f[2] = spark_floor;
                life = math_random_float_range(31500.001953125f, 52500.0f);
                part_spawn_spark(&drift, &point, spark_color, spark_end_color, life, math_random_int_range(frames_min, frames_max),
                one, *g_effect_definitions.texture, ntex, zero);
            }
        }
    }
    }
    {
        BurstCamera *camera = &g_scalar_transition_state;
        if (distance < 20.0f)
            camera->shake = 0.4f - distance * 0.0175f;
        else
            camera->shake = 0.050000011920928955f;
    }
    g_scalar_transition_state.duration = 25;
    g_scalar_transition_state.timer = 0;
    moby_spawn_template_effect(&tmpl, object + 0x10, 0, 0);
    moby_mark_spawned(object);
}
