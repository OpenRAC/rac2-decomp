#include "common.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "pvars/animated_point_light.h"
#include "structs/camera.h"
/* part_spawn_impact_burst_l00_pal: the PAL copy of part_spawn_impact_burst_l00 (part_spawn_impact_burst.c), the impact
 * burst (shards, splash, ring and sparks), with its frame counts and per-frame rates for 50 Hz.
 * The v1.01 notes:
 * Spill slots follow gcse's PRE hash-bucket order, S = (insns at gcse / 2) | 1;
 * retail's order of the &random/&shard reaching registers (0xC8/0xCC) needs
 * S = 253. The set-once constant locals and per-site copies of object, data,
 * normal, velocity, scale, height and the colour channels each add one insn at
 * gcse and leave the final code unchanged (cprop folds them).
 */
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "globals/part_tex_by_type.h"
#include "structs/particle.h"

#define WEAPON_SLOT 12 /* the item that this shot comes from (assumed) */
typedef struct { char pad[0x2C]; unsigned char *texture; } BurstParticles;

extern LightTemplate g_particle_packet_template;
extern CameraSystem g_camera_l00;
extern u8 *g_particle_texture_table_l00[PARTICLE_FIREWORK + 1]; /* the pictures of each PARTICLE_* type */
extern void *SpawnDistanceFadedParticle(void *, void *, unsigned int, float, float, int, float, int, int);
extern void *part_spawn_spark(void *, void *, int, int, float, int, int, int, int, int);

/* Makes the big burst when a shot lands: flying shards, splash, glowing sparks, sound and camera shake. Then removes the object (PAL: 50 Hz timings). */
void part_spawn_impact_burst_l00_pal(Moby *moby, Vec4 *velocity, Vec4 *normal)
{
    int *moby_vars = moby->pvars;
    LightTemplate flash;
    Vec4 delta, projected, shard, random, drift, point;
    float scale, distance, height, ground;
    int splash_color;
    WeaponRow *weapon;
    Moby *raised_moby;
    Moby *lowered_moby;
    Moby *probe_moby;
    Moby *flagged_moby;
    Moby *sound_moby;
    Moby *center_moby;
    int *vars;
    int sound_index, sound_value, sound_kind;

    flash = g_particle_packet_template;
    scale = 1.0f + IntToFloat(g_weapon_table_l00[g_item_slot_to_record[WEAPON_SLOT]].level != 0);
    FastVecScale(velocity, velocity, scale);
    FastVecSub(&delta, g_camera_l00.pos, moby->position);
    distance = FastVecLength(&delta);
    raised_moby = moby;
    lowered_moby = moby;
    probe_moby = moby;
    {
        int i;
        int lo = 50, hi = 100;
        Vec4 *normal_a = normal, *normal_b = normal, *normal_c = normal, *base_velocity = velocity;
        Moby *shard_moby = moby;
        float shard_scale = scale;
        for (i = 9; i >= 0; --i) {
            int lifetime;
            random.q = 0;
            random.f[0] = math_random_float_range(-1.0f, 1.0f);
            random.f[1] = math_random_float_range(-1.0f, 1.0f);
            shard.q = (VecQuad)random.q;
            vec_scale_to_length(&projected, normal_a, FastVecDot(&shard, normal_b));
            FastVecSub(&shard, &shard, &projected);
            vec_scale_to_length(&projected, normal_c, math_random_float_range(0.0f, 1.0f));
            FastVecAdd(&shard, &shard, &projected);
            vec_scale_to_length(&shard, &shard, shard_scale * math_random_float_range(3.5f, 6.5f) * 0.020000001f);
            FastVecAdd(&shard, &shard, base_velocity);
            lifetime = math_random_int_range(lo, hi);
            weapon = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_BOMB_GLOVE]].is_weapon;
            part_spawn_spinning_debris((char *)shard_moby->position, &shard, lifetime, 0,
            weapon->level != 0);
        }
    }

    /* The height is looked up from one unit above the moby. */
    raised_moby->position[2] += 1.0f;
    height = coll_get_ground_height_at_position((char *)probe_moby->position, &shard);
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
            random.q = (VecQuad)drift.q;
            vec_scale_to_length(&random, &random, bubble_scale * math_random_float_range(0.080000006f, 0.16000001f));
            part_spawn_bubble((char *)bubble_moby->position, &random, math_random_float_range(0.05f, 0.1f) * 210000.0f, surface_z);
        }
    }
    vars[0] = 0;
    flagged_moby->command = 0;
    snd_play_from_class_bank(sound_index, sound_value, sound_moby, sound_kind);
    {
    short red = 0x60;
    short green = 0x60;
    short blue = 0x7F;
    int delay = 0;

    random.q = *(VecQuad *)center_moby->position;
    random.f[2] += 3.5f;
    height = coll_probe_ground_height_below(&random, 0, 0.5f);
    ground = coll_get_ground_height_under_object(&random);
    if (height != ground && height - ground < 1.2f) {
        {
            int i;
            int count = 100, alpha = 0x16, adds = 1;
            Moby *drop_moby = moby;
            float start_z = height, floor_z = height;
            short blue_a = blue, blue_b = blue, green_a = green, green_b = green, red_a = red, red_b = red;
            for (i = 0; i < count; i++) {
                float radius, angle, half;
                int color, color_2;
                point.q = 0;
                point.f[0] = math_random_float_range(-0.015000001f, 0.015000001f);
                point.f[1] = math_random_float_range(-0.015000001f, 0.015000001f);
                point.f[2] = math_random_float_range(0.080000006f, 0.28000003f);
                drift.q = (VecQuad)point.q;
                radius = math_random_float_range(0.0f, 0.35f);
                half = 0.5f;
                angle = math_random_angle();
                point.f[0] = FastCos(angle) * radius;
                point.f[1] = FastSin(angle) * radius;
                point.f[2] = 0.0f;
                FastVecAdd(&point, &point, drop_moby->position);
                radius *= 0.16000001f;
                point.f[2] = start_z + half;
                drift.f[2] -= radius;
                color = (alpha << 24) | (blue_a << 16) | (green_a << 8);
                color_2 = (blue_b << 16) | (green_b << 8);
                SpawnDistanceFadedParticle(&point, &drift, delay, math_random_float_range(0.25f, 1.0f), floor_z,
                color | red_a, 0.008f, color_2 | red_b, adds);
            }
        }
        splash_color = (0x7F << 24) | (blue << 16) | (green << 8);
        {
            int i;
            int count = 20, full = 0x7F000000, black = 0, lmin = 75, lmax = 125, one = 1, ntex = -1, zero = 0;
            Moby *spark_moby = moby;
            int spark_base_color = splash_color;
            short spark_red = red;
            float spark_z = height;
            for (i = 0; i < count; i++) {
                int color1, color2;
                float life;
                color1 = math_lerp_int_fraction(full, spark_base_color | spark_red, math_random_float_range(0.25f, 1.0f));
                color2 = math_lerp_int_fraction(black, ((blue / 2) << 16) | ((green / 2) << 8) | (red / 2), math_random_float_range(0.5f, 1.0f));
                point.f[0] = math_random_float_range(-3.0f, 3.0f);
                point.f[1] = math_random_float_range(-3.0f, 3.0f);
                point.f[2] = math_random_float_range(0.080000006f, 0.28000003f);
                vec_scale_to_length(&point, &point, math_random_float_range(1.5f, 3.0f) * 0.020000001f);
                point.f[2] = math_random_float_range(3.0f, 6.0f) * 0.020000001f;
                drift.q = *(VecQuad *)spark_moby->position;
                drift.f[2] = spark_z;
                life = math_random_float_range(31500.002f, 52500.0f);
                part_spawn_spark(&drift, &point, color1, color2, life, math_random_int_range(lmin, lmax),
                one, *((BurstParticles *)&g_particle_texture_table_l00)->texture, ntex, zero);
            }
        }
    }
    }
    {
        CameraSystem *camera = &g_camera_l00;
        if (distance < 20.0f)
            camera->shake[0].amplitude = 0.4f - distance * 0.0175f;
        else
            camera->shake[0].amplitude = 0.050000012f;
    }
    g_camera_l00.shake[0].frames = 21;
    g_camera_l00.shake[0].frames_max = 0;
    moby_spawn_template_effect(&flash, moby->position, 0, 0);
    DeleteMoby(moby);
}
