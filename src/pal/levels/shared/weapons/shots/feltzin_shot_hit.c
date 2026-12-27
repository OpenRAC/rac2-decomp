#include "common.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"

#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/particles.h"
extern float g_hit_damage_b __attribute__((sda));
extern float g_hit_damage_a __attribute__((sda));
extern CollisionHit g_collision_hit_l05;
extern char *part_spawn_spinning_spark_pal(void *, int, float, float, float, void *, int, int, float);

/* Applies damage to the thing a shot hit and makes a small spray of sparks when the target is a special one (PAL). */
void feltzin_shot_hit_pal(Moby *obj, char *input, float *output)
{
    HitInfo hit __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    int i;
    CollisionHit *table;
    hit.flags = 0x810000;
    hit.source = obj;
    if (*(int *)(input + 0x24))
        hit.damage = g_hit_damage_b;
    else
        hit.damage = g_hit_damage_a;
    hit.has_push = 1;
    qcopy(hit.push.f, input);
    vec_scale_to_length(&hit, &hit, 1.0f);
    table = &g_collision_hit_l05;
    hit.push.f[3] = HIT_PUSH_MARK;
    hit.kind = 3;
    hit.strength = 2;
    hit.source_class = (u16)obj->oclass;
    if (table->moby)
        QueueMobyImpact(table->moby, &hit);
    space_explosion_allocate_slot(obj->position, 0, 0);
    if ((char *)table->moby && table->moby->oclass == MOBY_CLASS_SPACE_DEBRIS_PIECE_3) {
        float count = 20.0f, scale = 3.0f, spread = 2.0f;
        qcopy(pos, obj->position);
        for (i = 0; (float)i < count; i++) {
            float yaw, pitch;
            Particle *particle;
            output[0] = pos[0] + math_random_signed_float_range(0.0f, spread);
            output[1] = pos[1] + math_random_signed_float_range(0.0f, spread);
            output[2] = pos[2] + math_random_signed_float_range(0.0f, spread);
            yaw = math_random_angle();
            pitch = math_random_angle();
            vec_build_spherical_offset(vel, 0.060000002f, yaw, pitch);
            particle = part_spawn_spinning_spark_pal(output, math_random_int_range(-3, 3), 0.0f, 1.0f, 1.0f, vel, 0x7FFFFFFF, 0, scale * 210000.0f);
            if (particle) {
                char *particle_data = particle->data;
                particle->timer = 100;
                particle->spin = math_random_int_below(255);
                particle->blend = 0x44;
                *(int *)(particle_data + 4) = 2;
                particle_data[0xA] = 127;
                particle_data[0xB] = *(unsigned char *)((char *)particle + 0xA);
            }
        }
    }
}

extern float g_particle_params_first[] SDATA(D_L05_001AFC60);
extern float g_particle_params_second[] SDATA(D_L05_001AFC70);
extern float g_particle_params_third[] SDATA(D_L05_001AFC80);

/* For each of two points in the object's frame, either side of it in Y, makes three copies of the
   point and passes each to part_spawn_object_relative_particle with a random speed. */
void feltzin_enemy_spawn_exhaust_pal(Moby *moby)
{
    float left_offset[4] __attribute__((aligned(16)));
    float speed[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float point_1[4] __attribute__((aligned(16)));
    float point_2[4] __attribute__((aligned(16)));
    float point_3[4] __attribute__((aligned(16)));
    float right_offset[4] __attribute__((aligned(16)));
    float factor;
    float y;

    *(VecQuad *)left_offset = 0;
    left_offset[0] = -0.21f;
    left_offset[1] = 0.061f;
    *(VecQuad *)speed = 0;
    left_offset[2] = 0.045f;
    left_offset[3] = 1.0f;
    matrix_mul_vec3(point, left_offset, moby->rot_rows);
    factor = 0.4f;
    FastVecAdd(point, point, moby->position);
    point[3] = 0;
    qcopy(point_1, point);
    qcopy(point_2, point);
    qcopy(point_3, point);
    vec_add_random_offset(point, 0.1f);
    vec_add_random_offset(point_1, 0.1f);
    vec_add_random_offset(point_2, 0.1f);
    vec_add_random_offset(point_3, 0.1f);
    speed[0] = -(math_random_float_range(30.0f, 40.0f) * (0.020000001f)) * factor;
    part_spawn_object_relative_particle(moby, point_1, speed, g_particle_params_first, 1);
    speed[0] = -(math_random_float_range(30.0f, 40.0f) * (0.020000001f)) * factor;
    part_spawn_object_relative_particle(moby, point_2, speed, g_particle_params_second, 1);
    speed[0] = -(math_random_float_range(30.0f, 40.0f) * (0.020000001f)) * factor;
    part_spawn_object_relative_particle(moby, point_3, speed, g_particle_params_third, 1);
    y = -0.061f;
    *(VecQuad *)right_offset = 0;
    right_offset[0] = -0.21f;
    right_offset[1] = y;
    right_offset[2] = 0.045f;
    right_offset[3] = 1.0f;
    matrix_mul_vec3(point, right_offset, moby->rot_rows);
    FastVecAdd(point, point, moby->position);
    point[3] = 0;
    qcopy(point_1, point);
    qcopy(point_2, point);
    qcopy(point_3, point);
    vec_add_random_offset(point, 0.1f);
    vec_add_random_offset(point_1, 0.1f);
    vec_add_random_offset(point_2, 0.1f);
    vec_add_random_offset(point_3, 0.1f);
    speed[0] = -(math_random_float_range(30.0f, 40.0f) * (0.020000001f)) * factor;
    part_spawn_object_relative_particle(moby, point_1, speed, g_particle_params_first, 1);
    speed[0] = -(math_random_float_range(30.0f, 40.0f) * (0.020000001f)) * factor;
    part_spawn_object_relative_particle(moby, point_2, speed, g_particle_params_second, 1);
    speed[0] = -(math_random_float_range(30.0f, 40.0f) * (0.020000001f)) * factor;
    part_spawn_object_relative_particle(moby, point_3, speed, g_particle_params_third, 1);
}
