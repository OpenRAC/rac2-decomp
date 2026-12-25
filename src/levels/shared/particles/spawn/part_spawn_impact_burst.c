#include "structs/camera_view.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "vector_math.h"

/* KEPT: the values that are set once, and the many copies of the moby, its data, the normal, the velocity, the scale,
   the height and the colours. The compiler drops them, but without them it puts other values on the stack. */

#define WEAPON_SLOT 12 /* the item that this shot comes from (assumed) */

typedef int Quad __attribute__((mode(TI)));
typedef union {
    Quad q;
    float f[4];
} Vector4;

/* What moby_spawn_template_effect makes a flash of light from. */
typedef struct {
    Quad q[5];
} EffectTemplate __attribute__((aligned(16)));

typedef struct {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ unsigned char is_upgraded; /* (assumed) */
    /* 0x05 */ unsigned char unk_05[0xDB];
} WeaponRecord;

extern EffectTemplate g_particle_packet_template;
extern unsigned char g_item_slot_to_record[];
extern WeaponRecord g_weapon_l00_table[];
extern char g_camera_l00_position[];
extern CameraShake g_scalar_transition_state; /* the camera */
extern u8 *g_effect_definitions[PARTICLE_FIREWORK + 1]; /* the pictures of each PARTICLE_* type */

extern Moby *part_spawn_spinning_debris(void *position, void *velocity, int life, int mode, int flag);
extern float coll_get_ground_height_at_position(void *position, void *unk_vector);
extern Particle *part_spawn_bubble(void *position, void *velocity, float size, float surface_z);
extern int snd_play_from_class_bank(int index, int value, void *moby, int kind);
extern float coll_probe_ground_height_below(void *position, int unk_mode, float unk_range);
extern float coll_get_ground_height_under_object(void *position);
/* Its other parameters are (assumed); its update was not read. */
extern Particle *SpawnDistanceFadedParticle(void *position, void *velocity, unsigned int timer, float size,
                                            float floor_z, int color, float gravity, int color_2, int adds);
extern int math_lerp_int_fraction(int from, int to, float amount);
extern Particle *part_spawn_spark(void *position, void *velocity, int color, int end_color, float size, int life,
                                  int has_trail, int texture, int blend, int position_w);
extern Moby *moby_spawn_template_effect(void *effect_template, void *position, int value, void *origin);
extern void moby_mark_spawned(void *moby);

/* Ends a shot with a big impact: debris, bubbles, a splash, a sound, a flash of light and a camera shake that is
   stronger nearby. It also makes the caller's velocity twice as long for an upgraded weapon. */
void part_l00_spawn_impact_burst(Moby *moby, Vector4 *velocity, Vector4 *normal)
{
    int *moby_vars = moby->pvars;
    EffectTemplate flash;
    Vector4 delta, projected, shard, random, drift, point;
    float scale, distance, height, ground;
    int splash_color;
    WeaponRecord *weapon;
    Moby *raised_moby, *lowered_moby, *probe_moby, *flagged_moby, *sound_moby, *center_moby;
    int *vars;
    int sound_index, sound_value, sound_kind;

    flash = g_particle_packet_template;
    scale = 1.0f + IntToFloat(((WeaponRecord *)(g_item_slot_to_record[WEAPON_SLOT] * sizeof(WeaponRecord)
                                                + (int)g_weapon_l00_table))->is_upgraded != 0);
    FastVecScale(velocity, velocity, scale);
    FastVecSub(&delta, g_camera_l00_position, moby->position);
    distance = FastVecLength(&delta);
    raised_moby = moby;
    lowered_moby = moby;
    probe_moby = moby;

    /* Ten pieces of debris that fly along the surface and away from it. */
    {
        int i;
        int life_min = 60, life_max = 120, mode = 0;
        Vector4 *normal_a = normal, *normal_b = normal, *normal_c = normal, *base_velocity = velocity;
        Moby *shard_moby = moby;
        float shard_scale = scale;

        for (i = 9; i >= 0; --i) {
            int life;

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
            life = math_random_int_range(life_min, life_max);
            weapon = &g_weapon_l00_table[g_item_slot_to_record[WEAPON_SLOT]];
            part_spawn_spinning_debris(shard_moby->position, &shard, life, mode, weapon->is_upgraded != 0);
        }
    }

    /* The height is looked up from one unit above the moby. */
    raised_moby->position[2] += 1.0f;
    height = coll_get_ground_height_at_position(probe_moby->position, &shard);
    lowered_moby->position[2] -= 1.0f;
    flagged_moby = moby;
    sound_moby = moby;
    center_moby = moby;
    vars = moby_vars;
    sound_index = 22;
    sound_value = 0;
    sound_kind = 0;

    /* 150 bubbles that rise to that height. */
    {
        int i;
        Moby *bubble_moby = moby;
        float surface_z = height, bubble_scale = scale;

        for (i = 149; i >= 0; --i) {
            drift.q = 0;
            drift.f[0] = math_random_float_range(-1.0f, 1.0f);
            drift.f[1] = math_random_float_range(-1.0f, 1.0f);
            drift.f[2] = math_random_float_range(-0.5f, 2.0f);
            random.q = drift.q;
            vec_scale_to_length(&random, &random,
                                bubble_scale * math_random_float_range(4.0f / 60.0f, 8.0f / 60.0f));
            part_spawn_bubble(bubble_moby->position, &random,
                              math_random_float_range(0.05f, 0.1f) * PARTICLE_SIZE_ONE, surface_z);
        }
    }
    vars[0] = 0;
    flagged_moby->unk_BC = 0;
    snd_play_from_class_bank(sound_index, sound_value, sound_moby, sound_kind);
    {
        /* The colour of the splash, a light blue. */
        short red = 96;
        short green = 96;
        short blue = 127;
        int timer = 0;

        random.q = *(Quad *)center_moby->position;
        random.f[2] += 3.5f;
        height = coll_probe_ground_height_below(&random, 0, 0.5f);
        ground = coll_get_ground_height_under_object(&random);
        /* The splash only comes in shallow water (assumed). */
        if ((height != ground) && (height - ground < 1.2f)) {
            /* 100 drops that fly up in a narrow column. */
            {
                int i;
                int count = 100, alpha = 22, adds = 1;
                Moby *drop_moby = moby;
                float start_z = height, floor_z = height;
                short blue_a = blue, blue_b = blue, green_a = green, green_b = green, red_a = red, red_b = red;

                for (i = 0; i < count; i++) {
                    float radius, angle, half;
                    int color, color_2;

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
                    FastVecAdd(&point, &point, drop_moby->position);
                    /* Slower further from the middle. */
                    radius *= 8.0f / 60.0f;
                    point.f[2] = start_z + half;
                    drift.f[2] -= radius;
                    color = (alpha << 24) | (blue_a << 16) | (green_a << 8);
                    color_2 = (blue_b << 16) | (green_b << 8);
                    SpawnDistanceFadedParticle(&point, &drift, timer, math_random_float_range(0.25f, 1.0f),
                                               floor_z, color | red_a, 1.0f / 180.0f, color_2 | red_b, adds);
                }
            }
            splash_color = (127 << 24) | (blue << 16) | (green << 8);
            /* 20 sparks that fly out from its foot. */
            {
                int i;
                int count = 20, black = 0x7F000000, clear_black = 0, life_min = 90, life_max = 150;
                int has_trail = 1, blend = -1, position_w = 0;
                Moby *spark_moby = moby;
                int spark_base_color = splash_color;
                short spark_red = red;
                float spark_z = height;

                for (i = 0; i < count; i++) {
                    int color, end_color;
                    float size;

                    color = math_lerp_int_fraction(black, spark_base_color | spark_red,
                                                   math_random_float_range(0.25f, 1.0f));
                    end_color = math_lerp_int_fraction(clear_black,
                                                       ((blue / 2) << 16) | ((green / 2) << 8) | (red / 2),
                                                       math_random_float_range(0.5f, 1.0f));
                    point.f[0] = math_random_float_range(-3.0f, 3.0f);
                    point.f[1] = math_random_float_range(-3.0f, 3.0f);
                    point.f[2] = math_random_float_range(4.0f / 60.0f, 14.0f * (1.0f / 60.0f));
                    vec_scale_to_length(&point, &point, math_random_float_range(1.5f, 3.0f) * (1.0f / 60.0f));
                    point.f[2] = math_random_float_range(3.0f, 6.0f) * (1.0f / 60.0f);
                    drift.q = *(Quad *)spark_moby->position;
                    drift.f[2] = spark_z;
                    size = math_random_float_range(0.15f * PARTICLE_SIZE_ONE, 0.25f * PARTICLE_SIZE_ONE);
                    part_spawn_spark(&drift, &point, color, end_color, size,
                                     math_random_int_range(life_min, life_max), has_trail,
                                     *g_effect_definitions[PARTICLE_FIREWORK], blend, position_w);
                }
            }
        }
    }
    {
        CameraShake *camera = &g_scalar_transition_state;

        if (distance < 20.0f) {
            camera->shake = 0.4f - distance * 0.0175f;
        } else {
            camera->shake = 0.050000012f; /* KEPT: the next float above 0.05f */
        }
    }
    g_scalar_transition_state.shake_duration = 25;
    g_scalar_transition_state.shake_timer = 0;
    moby_spawn_template_effect(&flash, moby->position, 0, 0);
    moby_mark_spawned(moby);
}
