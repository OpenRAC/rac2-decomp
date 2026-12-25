#include "structs/particle.h"
#include "vector_math.h"

#define ANGLE_60 1.0471977f /* 60 degrees */
#define SPARK_LIFE 60 /* frames */
#define SPARK_ALPHA 0x7F000000
#define WHITE 0x7F7F7F7F

/* The parts of the records that this file reads. */
typedef struct {
    u8 unk_00[4];
    u8 has_blue_sparks;
    u8 unk_05[0xE0 - 5];
} Weapon;
typedef struct {
    u8 unk_00[0x16];
    u8 slot; /* the record of item 0x16 (assumed) */
} ItemSlots;

extern char g_camera_l00_position[];
extern char g_camera_position[]; /* the middle of a round world (assumed) */
extern Weapon g_weapon_l00_table[];
extern ItemSlots g_item_slot_to_record;
extern int g_hero_locked_flag MACRO_ADDR; /* set on a round world (assumed) */
extern float g_hit_l00_sparks_size_min __attribute__((sda));
extern float g_hit_l00_sparks_size_max __attribute__((sda));
extern float g_hit_l00_sparks_speed_min __attribute__((sda)); /* speeds are in units a second */
extern float g_hit_l00_sparks_speed_max __attribute__((sda));
extern float g_hit_l00_sparks_velocity_z_min __attribute__((sda));
extern float g_hit_l00_sparks_velocity_z_max __attribute__((sda));
extern float g_hit_l00_sparks_ground_param __attribute__((sda)); /* the gravity */
extern Particle *part_spawn_ground_effect(void *position, int life, unsigned int color, float end_size,
                                          float start_size, int turn, int spin_speed, void *velocity, int carry,
                                          float gravity);

/* Throws count pairs of sparks up and towards the camera, a coloured one and a smaller white one that spins the other
   way. The colour depends on the weapon and the mode. The caller's position moves a little with each pair. */
void part_l00_spawn_hit_sparks(float *position, int count, int mode)
{
    float velocity[4] __attribute__((aligned(16)));
    float unused_copy[4] __attribute__((aligned(16)));
    float to_camera[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float size, angle;
    int side;
    unsigned int color;
    Particle *particle;

    /* The way to the camera without its part along the axis, which is up (assumed). */
    FastVecSub(to_camera, g_camera_l00_position, position);
    if (g_hero_locked_flag == 0) {
        to_camera[2] = 0.0f;
        axis[0] = 0.0f;
        axis[1] = 0.0f;
        axis[2] = 1.0f;
        axis[3] = 1.0f;
    } else {
        FastVecSub(offset, position, g_camera_position);
        vec_scale_to_length(axis, offset, 1.0f);
        FastVecScale(offset, axis, FastVecDot(axis, to_camera));
        FastVecSub(to_camera, to_camera, offset);
    }
    if (count <= 0) {
        return;
    }
    do {
        size = math_random_float_range(g_hit_l00_sparks_size_min, g_hit_l00_sparks_size_max);
        side = math_random_int_below(2);
        if (side == 0) {
            side--;
        }
        angle = math_random_float_range(-ANGLE_60, ANGLE_60);
        math_apply_axis_rotation_to_quat(velocity, to_camera, axis, angle);
        vec_scale_to_length(velocity, velocity,
                            math_random_float_range(g_hit_l00_sparks_speed_min, g_hit_l00_sparks_speed_max)
                                * 0.016666668f /* 1 / 60 */);
        velocity[2] = math_random_float_range(g_hit_l00_sparks_velocity_z_min, g_hit_l00_sparks_velocity_z_max)
                      * 0.016666668f;
        /* BUG: the position is saved, but the sparks and the next pair use the moved one. */
        qcopy(unused_copy, position);
        position[0] += math_random_signed_float_range(0.0f, 0.15f);
        position[1] += math_random_signed_float_range(0.0f, 0.15f);
        position[2] += math_random_signed_float_range(0.0f, 0.15f);
        /* KEPT: the offset comes first in the sum. */
        if (((Weapon *)(g_item_slot_to_record.slot * sizeof(Weapon) + (unsigned int)g_weapon_l00_table))
                ->has_blue_sparks) {
            color = mode ? 0x802080 : 0x802020;
        } else {
            color = 0x202080;
        }
        particle = part_spawn_ground_effect(position, SPARK_LIFE, color | SPARK_ALPHA, size * 0.1f, size, 0, side,
                                            velocity, 1, g_hit_l00_sparks_ground_param);
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
        particle = part_spawn_ground_effect(position, SPARK_LIFE, WHITE, size * 0.07f, size * 0.7f, 1, -side,
                                            velocity, 1, g_hit_l00_sparks_ground_param);
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    } while (--count);
}
