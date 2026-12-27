#include "common.h"
#include "structs/particle.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/vehicles.h"
extern float g_shot_reach_table[] SDATA(D_L05_001AFB68);
extern int g_burst_kind_table[] SDATA(D_L05_001AFB80);
extern int g_burst_inner_count_table[] SDATA(D_L05_001AFB98);
extern int g_burst_particle_count_table[] SDATA(D_L05_001AFBB0);
extern int g_burst_outer_count_table[] SDATA(D_L05_001AFBC8);
extern float g_burst_speed_size __attribute__((sda));
extern float g_burst_offset_length __attribute__((sda));
extern float g_burst_angle_rate __attribute__((sda));
extern float g_burst_spread_scale __attribute__((sda));
extern CameraSystem g_camera_l05;
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);
typedef struct {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 pad_0C[0x5C];
    /* 0x68 */ u8 *particle_data;
} SpaceDebrisEmitOnHitParticle;

/* Spawns flying pieces and sparks when the object is hit, and tells if a hit happened. */
int space_debris_emit_on_hit(Moby *moby)
{
    float spawn_position[4], base_velocity[4], deflection[4], offset_vector[4], spark_velocity[4];
    Impact *hit_record;
    SpaceDebrisEmitOnHitParticle *particle;
    char *particle_data;
    int kind_index, i, j, k, big_class;
    float spread_radius, piece_speed, spark_speed, spark_count, spark_size, scatter_speed, angle_a, angle_b;
    int full_alpha;

    hit_record = moby_get_hit(moby, 0x230000, 0);
    full_alpha = 255;
    moby->hit_slot = full_alpha;
    if (hit_record) {
        unsigned short id = (u16)moby->oclass;

        if ((unsigned char)hit_record->kind != 1 || (short)id != MOBY_CLASS_SPACE_DEBRIS_PIECE_3) {
            kind_index = moby_class_id_to_table_index((short)id);
            {
                int piece_class = g_burst_kind_table[kind_index];

                spread_radius = g_shot_reach_table[kind_index] * 0.5f;
                piece_speed = g_burst_speed_size * PER_SEC(1);
                if ((unsigned char)hit_record->kind == 0)
                    piece_speed *= 3.0f;
                vec_scale_to_length(base_velocity, hit_record->push, piece_speed);
                if ((unsigned char)hit_record->kind != 0 && math_random_int_below(4) == 0) {
                    FastVecSub(deflection, moby->position, g_camera_l05.pos);
                    FastVecCross(offset_vector, deflection, g_camera_l05.matrix[2]);
                    math_apply_axis_rotation_to_quat(deflection, offset_vector, deflection, math_random_angle());
                    vec_scale_to_length(deflection, deflection, g_burst_offset_length * PER_SEC(1));
                    FastVecAdd(base_velocity, base_velocity, deflection);
                }
                for (i = 0; i < g_burst_outer_count_table[kind_index]; i++) {
                    Moby *particle;
                    char *particle_data;
                    float scatter_speed, angle_a, angle_b;

                    spawn_position[0] = moby->position[0] + math_random_signed_float_range(0.0f, spread_radius);
                    spawn_position[1] = moby->position[1] + math_random_signed_float_range(0.0f, spread_radius);
                    spawn_position[2] = moby->position[2] + math_random_signed_float_range(0.0f, spread_radius);
                    particle = space_debris_spawn_piece(moby, spawn_position, piece_class);
                    if (particle) {
                        particle_data = particle->pvars;
                        scatter_speed = g_burst_speed_size * PER_SEC_SQ(30);
                        angle_a = math_random_angle();
                        angle_b = math_random_angle();
                        vec_build_spherical_offset(offset_vector, scatter_speed, angle_a, angle_b);
                        FastVecAdd(particle_data + 0x10, base_velocity, offset_vector);
                        particle->state = 2;
                    }
                }
            }
            {
                int piece_class = 0x955;

                scatter_speed = g_burst_speed_size * PER_SEC_SQ(30);
                if (moby->oclass == MOBY_CLASS_SPACE_DEBRIS_PIECE_3) {
                    scatter_speed += scatter_speed;
                    piece_class = 0x971;
                }
                for (j = 0; j < g_burst_inner_count_table[kind_index]; j++) {
                    spawn_position[0] = moby->position[0] + math_random_signed_float_range(0.0f, spread_radius);
                    spawn_position[1] = moby->position[1] + math_random_signed_float_range(0.0f, spread_radius);
                    spawn_position[2] = moby->position[2] + math_random_signed_float_range(0.0f, spread_radius);
                    particle = space_debris_spawn_piece(moby, spawn_position, piece_class);
                    big_class = 0x956;
                    if (particle) {
                        particle_data = particle->particle_data;
                        if (moby->oclass == big_class) {
                            FastVecSub(offset_vector, spawn_position, moby->position);
                            vec_scale_to_length(offset_vector, offset_vector, scatter_speed);
                        } else {
                            angle_a = math_random_angle();
                            angle_b = math_random_angle();
                            vec_build_spherical_offset(offset_vector, scatter_speed, angle_a, angle_b);
                        }
                        FastVecAdd(particle_data + 0x10, base_velocity, offset_vector);
                        ((u8 *)particle)[0x20] = 3;
                    }
                }
            }
            spark_size = g_shot_reach_table[kind_index] * g_burst_spread_scale;
            spark_speed = g_burst_angle_rate * PER_SEC(1);
            spark_count = (float)g_burst_particle_count_table[kind_index];
            qcopy(offset_vector, moby->position);
            if ((unsigned char)hit_record->kind == 0) {
                vec_scale_to_length(base_velocity, g_camera_l05.matrix[0], piece_speed * 0.5f);
                vec_scale_to_length(spark_velocity, g_camera_l05.matrix[0], 0.5f);
                FastVecAdd(offset_vector, offset_vector, spark_velocity);
                spark_speed = PER_SEC(3);
                if (moby->oclass == MOBY_CLASS_SPACE_DEBRIS_PIECE_2) {
                    spark_count = 40.0f;
                    spread_radius = 0.1f;
                    spark_speed = PER_SEC(2);
                    spark_size *= 3.0f;
                }
            } else
                qzero(base_velocity);
            {
                int color = full_alpha | 0x7fffff00;

                for (k = 0; (float)k < spark_count; k++) {
                    int spin;

                    spawn_position[0] = offset_vector[0] + math_random_signed_float_range(0.0f, spread_radius);
                    spawn_position[1] = offset_vector[1] + math_random_signed_float_range(0.0f, spread_radius);
                    spawn_position[2] = offset_vector[2] + math_random_signed_float_range(0.0f, spread_radius);
                    angle_a = math_random_angle();
                    angle_b = math_random_angle();
                    vec_build_spherical_offset(spark_velocity, spark_speed, angle_a, angle_b);
                    FastVecAdd(spark_velocity, spark_velocity, base_velocity);
                    spin = math_random_int_range(-3, 3);
                    particle = SpawnSpinningSparkParticle(spawn_position, 0.0f, 1.0f, 1.0f, spin, spark_velocity, spark_size * 210000.0f, color, 0);
                    if (particle) {
                        particle->unk_0A = 120;
                        particle_data = (u8 *)particle + 0x20;
                        ((u8 *)particle)[8] = math_random_int_below(255);
                        if ((unsigned short)((u16)moby->oclass - 0x953) < 3)
                            ((u8 *)particle)[3] = (rand() & 1) ? 0x44 : 0x48;
                        else
                            ((u8 *)particle)[3] = 0x44;
                        *(int *)(particle_data + 4) = 2;
                        particle_data[0xa] = 127;
                        particle_data[0xb] = ((u8 *)particle)[0xa];
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}
