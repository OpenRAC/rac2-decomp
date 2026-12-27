#include "common.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
/* shot_spawn_impact_bursts_pal, the PAL copy of space_debris_emit_on_hit: the same C, where rename SpawnSpinningSparkParticle becomes SpawnSpinningSparkParticle_pal. */
#include "structs/moby.h"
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
extern char *SpawnSpinningSparkParticle_pal(void *, int, float, float, float, float, void *, int, int);
/* Spawns three particle bursts at obj when moby_get_hit returns a record, unless the record is
   type 1 and obj is class 0x956. Returns 1 if it spawned them. */
int shot_spawn_impact_bursts_pal(Moby *moby)
{
    float pos[4], base[4], offset[4], center[4], vel[4];
    Impact *hit_record;
    char *particle, *particle_data;
    int index, i, j, k, big;
    float radius, speed, angle, count, spread, size, angle_a, angle_b;
    int full;

    hit_record = moby_get_hit(moby, 0x230000, 0);
    full = 255;
    moby->hit_slot = full;
    if (hit_record) {
        unsigned short id = (u16)moby->oclass;

        if ((unsigned char)hit_record->kind != 1 || (short)id != MOBY_CLASS_SPACE_DEBRIS_PIECE_3) {
            index = moby_class_id_to_table_index((short)id);
            {
                int kind = g_burst_kind_table[index];

                radius = g_shot_reach_table[index] * 0.5f;
                speed = g_burst_speed_size * 0.020000001f;
                if ((unsigned char)hit_record->kind == 0)
                    speed *= 3.0f;
                vec_scale_to_length(base, hit_record->push, speed);
                if ((unsigned char)hit_record->kind != 0 && math_random_int_below(4) == 0) {
                    FastVecSub(offset, moby->position, g_camera_l05.pos);
                    FastVecCross(center, offset, g_camera_l05.matrix[2]);
                    math_apply_axis_rotation_to_quat(offset, center, offset, math_random_angle());
                    vec_scale_to_length(offset, offset, g_burst_offset_length * 0.020000001f);
                    FastVecAdd(base, base, offset);
                }
                for (i = 0; i < g_burst_outer_count_table[index]; i++) {
                    Moby *particle;
                    char *particle_data;
                    float size, angle_a, angle_b;

                    pos[0] = moby->position[0] + math_random_signed_float_range(0.0f, radius);
                    pos[1] = moby->position[1] + math_random_signed_float_range(0.0f, radius);
                    pos[2] = moby->position[2] + math_random_signed_float_range(0.0f, radius);
                    particle = space_debris_spawn_piece(moby, pos, kind);
                    if (particle) {
                        particle_data = particle->pvars;
                        size = g_burst_speed_size * 0.010000001f;
                        angle_a = math_random_angle();
                        angle_b = math_random_angle();
                        vec_build_spherical_offset(center, size, angle_a, angle_b);
                        FastVecAdd(particle_data + 0x10, base, center);
                        particle->state = 2;
                    }
                }
            }
            {
                int kind = 0x955;

                size = g_burst_speed_size * 0.010000001f;
                if (moby->oclass == MOBY_CLASS_SPACE_DEBRIS_PIECE_3) {
                    size += size;
                    kind = 0x971;
                }
                for (j = 0; j < g_burst_inner_count_table[index]; j++) {
                    pos[0] = moby->position[0] + math_random_signed_float_range(0.0f, radius);
                    pos[1] = moby->position[1] + math_random_signed_float_range(0.0f, radius);
                    pos[2] = moby->position[2] + math_random_signed_float_range(0.0f, radius);
                    particle = space_debris_spawn_piece(moby, pos, kind);
                    big = 0x956;
                    if (particle) {
                        particle_data = *(char **)((u8 *)particle + 0x68);
                        if (moby->oclass == big) {
                            FastVecSub(center, pos, moby->position);
                            vec_scale_to_length(center, center, size);
                        } else {
                            angle_a = math_random_angle();
                            angle_b = math_random_angle();
                            vec_build_spherical_offset(center, size, angle_a, angle_b);
                        }
                        FastVecAdd(particle_data + 0x10, base, center);
                        ((u8 *)particle)[0x20] = 3;
                    }
                }
            }
            spread = g_shot_reach_table[index] * g_burst_spread_scale;
            angle = g_burst_angle_rate * 0.020000001f;
            count = (float)g_burst_particle_count_table[index];
            qcopy(center, moby->position);
            if ((unsigned char)hit_record->kind == 0) {
                vec_scale_to_length(base, g_camera_l05.matrix[0], speed * 0.5f);
                vec_scale_to_length(vel, g_camera_l05.matrix[0], 0.5f);
                FastVecAdd(center, center, vel);
                angle = 0.060000002f;
                if (moby->oclass == MOBY_CLASS_SPACE_DEBRIS_PIECE_2) {
                    count = 40.0f;
                    radius = 0.1f;
                    angle = 0.040000003f;
                    spread *= 3.0f;
                }
            } else
                qzero(base);
            {
                int color = full | 0x7fffff00;

                for (k = 0; (float)k < count; k++) {
                    int spin;

                    pos[0] = center[0] + math_random_signed_float_range(0.0f, radius);
                    pos[1] = center[1] + math_random_signed_float_range(0.0f, radius);
                    pos[2] = center[2] + math_random_signed_float_range(0.0f, radius);
                    angle_a = math_random_angle();
                    angle_b = math_random_angle();
                    vec_build_spherical_offset(vel, angle, angle_a, angle_b);
                    FastVecAdd(vel, vel, base);
                    spin = math_random_int_range(-3, 3);
                    particle = SpawnSpinningSparkParticle_pal(pos, spin, 0.0f, 1.0f, 1.0f, spread * 210000.0f, vel, color, 0);
                    if (particle) {
                        *(short *)(particle + 0xa) = 100;
                        particle_data = particle + 0x20;
                        particle[8] = math_random_int_below(255);
                        if ((unsigned short)((u16)moby->oclass - 0x953) < 3)
                            particle[3] = (rand() & 1) ? 0x44 : 0x48;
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
