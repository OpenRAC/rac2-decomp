#include "common.h"
extern char *moby_get_hit(char *, unsigned int, int);
extern int moby_class_id_to_table_index(int);
extern float g_shot_reach_table[] SDATA(D_L05_001AFB68);
extern int g_burst_kind_table[] SDATA(D_L05_001AFB80);
extern int g_burst_inner_count_table[] SDATA(D_L05_001AFB98);
extern int g_burst_particle_count_table[] SDATA(D_L05_001AFBB0);
extern int g_burst_outer_count_table[] SDATA(D_L05_001AFBC8);
extern float g_burst_speed_size __attribute__((sda));
extern float g_burst_offset_length __attribute__((sda));
extern float g_burst_angle_rate __attribute__((sda));
extern float g_burst_spread_scale __attribute__((sda));
extern char g_camera_l05_position[];
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int math_random_int_below(int);
extern float math_random_angle(void);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern float math_random_signed_float_range(float, float);
extern char *space_debris_spawn_piece(char *, void *, int);
extern void vec_build_spherical_offset(void *, float, float, float);
extern int math_random_int_range(int, int);
extern int func_001163B0(void);
extern char *SpawnSpinningSparkParticle(void *, int, float, float, float, float, void *, int, int);
/* Spawns three particle bursts at obj when func_002A9640 returns a record, unless the record is
   type 1 and obj is class 0x956. Returns 1 if it spawned them. */
/* Spawns flying pieces and sparks when the object is hit, and tells if a hit happened. */
int space_debris_emit_on_hit(char *moby)
{
    float spawn_position[4], base_velocity[4], deflection[4], offset_vector[4], spark_velocity[4];
    unsigned char *hit_record;
    char *particle, *particle_data;
    int kind_index, i, j, k, big_class;
    float spread_radius, piece_speed, spark_speed, spark_count, spark_size, scatter_speed, angle_a, angle_b;
    int full_alpha;

    hit_record = moby_get_hit(moby, 0x230000, 0);
    full_alpha = 255;
    *(unsigned char *)(moby + 0xa8) = full_alpha;
    if (hit_record) {
        unsigned short id = *(unsigned short *)(moby + 0xaa);

        if ((unsigned char)hit_record[0x28] != 1 || (short)id != 0x956) {
            kind_index = moby_class_id_to_table_index((short)id);
            {
                int piece_class = g_burst_kind_table[kind_index];

                spread_radius = g_shot_reach_table[kind_index] * 0.5f;
                piece_speed = g_burst_speed_size * 0.01666666753590107f;
                if ((unsigned char)hit_record[0x28] == 0)
                    piece_speed *= 3.0f;
                vec_scale_to_length(base_velocity, hit_record + 0x10, piece_speed);
                if ((unsigned char)hit_record[0x28] != 0 && math_random_int_below(4) == 0) {
                    FastVecSub(deflection, moby + 0x10, g_camera_l05_position);
                    FastVecCross(offset_vector, deflection, g_camera_l05_position + 0x250);
                    math_apply_axis_rotation_to_quat(deflection, offset_vector, deflection, math_random_angle());
                    vec_scale_to_length(deflection, deflection, g_burst_offset_length * 0.01666666753590107f);
                    FastVecAdd(base_velocity, base_velocity, deflection);
                }
                for (i = 0; i < g_burst_outer_count_table[kind_index]; i++) {
                    char *particle, *particle_data;
                    float scatter_speed, angle_a, angle_b;

                    spawn_position[0] = *(float *)(moby + 0x10) + math_random_signed_float_range(0.0f, spread_radius);
                    spawn_position[1] = *(float *)(moby + 0x14) + math_random_signed_float_range(0.0f, spread_radius);
                    spawn_position[2] = *(float *)(moby + 0x18) + math_random_signed_float_range(0.0f, spread_radius);
                    particle = space_debris_spawn_piece(moby, spawn_position, piece_class);
                    if (particle) {
                        particle_data = *(char **)(particle + 0x68);
                        scatter_speed = g_burst_speed_size * 0.008333333767950535f;
                        angle_a = math_random_angle();
                        angle_b = math_random_angle();
                        vec_build_spherical_offset(offset_vector, scatter_speed, angle_a, angle_b);
                        FastVecAdd(particle_data + 0x10, base_velocity, offset_vector);
                        particle[0x20] = 2;
                    }
                }
            }
            {
                int piece_class = 0x955;

                scatter_speed = g_burst_speed_size * 0.008333333767950535f;
                if (*(short *)(moby + 0xaa) == 0x956) {
                    scatter_speed += scatter_speed;
                    piece_class = 0x971;
                }
                for (j = 0; j < g_burst_inner_count_table[kind_index]; j++) {
                    spawn_position[0] = *(float *)(moby + 0x10) + math_random_signed_float_range(0.0f, spread_radius);
                    spawn_position[1] = *(float *)(moby + 0x14) + math_random_signed_float_range(0.0f, spread_radius);
                    spawn_position[2] = *(float *)(moby + 0x18) + math_random_signed_float_range(0.0f, spread_radius);
                    particle = space_debris_spawn_piece(moby, spawn_position, piece_class);
                    big_class = 0x956;
                    if (particle) {
                        particle_data = *(char **)(particle + 0x68);
                        if (*(short *)(moby + 0xaa) == big_class) {
                            FastVecSub(offset_vector, spawn_position, moby + 0x10);
                            vec_scale_to_length(offset_vector, offset_vector, scatter_speed);
                        } else {
                            angle_a = math_random_angle();
                            angle_b = math_random_angle();
                            vec_build_spherical_offset(offset_vector, scatter_speed, angle_a, angle_b);
                        }
                        FastVecAdd(particle_data + 0x10, base_velocity, offset_vector);
                        particle[0x20] = 3;
                    }
                }
            }
            spark_size = g_shot_reach_table[kind_index] * g_burst_spread_scale;
            spark_speed = g_burst_angle_rate * 0.01666666753590107f;
            spark_count = (float)g_burst_particle_count_table[kind_index];
            qcopy(offset_vector, moby + 0x10);
            if ((unsigned char)hit_record[0x28] == 0) {
                vec_scale_to_length(base_velocity, g_camera_l05_position + 0x230, piece_speed * 0.5f);
                vec_scale_to_length(spark_velocity, g_camera_l05_position + 0x230, 0.5f);
                FastVecAdd(offset_vector, offset_vector, spark_velocity);
                spark_speed = 0.05000000447034836f;
                if (*(short *)(moby + 0xaa) == 0x955) {
                    spark_count = 40.0f;
                    spread_radius = 0.1f;
                    spark_speed = 0.03333333507180214f;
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
                    particle = SpawnSpinningSparkParticle(spawn_position, spin, 0.0f, 1.0f, 1.0f, spark_size * 210000.0f, spark_velocity, color, 0);
                    if (particle) {
                        *(short *)(particle + 0xa) = 120;
                        particle_data = particle + 0x20;
                        particle[8] = math_random_int_below(255);
                        if ((unsigned short)(*(unsigned short *)(moby + 0xaa) - 0x953) < 3)
                            particle[3] = (func_001163B0() & 1) ? 0x44 : 0x48;
                        else
                            particle[3] = 0x44;
                        *(int *)(particle_data + 4) = 2;
                        particle_data[0xa] = 127;
                        particle_data[0xb] = particle[0xa];
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}
