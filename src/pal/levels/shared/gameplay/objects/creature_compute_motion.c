#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/moby.h"

extern void math_approach_target_with_braking(void *value, float target, float accel, float brake, float limit);
extern void vec_clamp_length(void *vector, float max_length);
extern float vec_get_horizontal_offset_length(void *object, void *vector, void *matrix);
extern float vec_get_vertical_offset(void *object, void *vector, void *matrix);

#include "structs/vector.h"
#include "pal_units.h"

extern float creature_turn_toward_target_pal(char *, char *, char *, int);
extern void moby_build_forward_vector(char *, float *, float);
extern void vec_transform_and_set_height(char *, char *, char *, float, char *);
extern Moby *g_moby_pool_start_l13 __attribute__((section(".sdata")));

/* Works out how a creature moves this frame: slows down near its target, accelerates its
 * velocity toward the wanted one and keeps it on the ground (PAL). */
void creature_compute_motion_pal(Moby *object, MoveController *data, void *target, VecQuad *input, void *unused0, void *unused1, char *transform) {
    Vec4 desired, change;
    float vertical;
    float heading, distance, speed, height, drop;
    if (!((unsigned int)data->flags & 0x10))
        creature_turn_toward_target_pal(object, data, input, (int)transform);
    heading = 0.0f;
    if (!(data->flags & 0x10))
        heading = moby_measure_step_angle(object, input, transform);
    if (data->walk_angle < heading) {
        vec_clear_128(&desired.q);
    } else {
        float gap;
        distance = fast_vec_dist(object->position, target);
        data->target_distance = distance;
        gap = data->arrive_distance;
        if (distance <= gap) {
            qzero(&desired);
        } else {
            gap = distance - gap;
            speed = square_root((gap + gap) * data->braking);
            if (data->max_speed < speed)
                speed = data->max_speed;
            moby_build_forward_vector(object, desired.f, speed);
        }
    }
    FastVecSub(change.f, desired.f, data->velocity);
    vec_transform_and_set_height(object, (char *)&change, (char *)&change, 0.0f, transform);
    if (FastVecDot(&desired, data->velocity) > 0.0f)
        vec_clamp_length(change.f, data->accel);
    else
        vec_clamp_length(change.f, data->braking);
    FastVecAdd(data->velocity, data->velocity, &change);
    data->speed = vec_get_horizontal_offset_length(object, data->velocity, transform);
    if (!(data->flags & 4)) {
        height = gravity_get_center_distance(object->position);
        if (data->ground_height < height) {
            moby_mix_on_inner_data(object, data->velocity, data->velocity, data->gravity);
            if (data->ground_frames == 0)
                data->result |= 0x20;
        } else {
            vertical = vec_get_vertical_offset(object, data->velocity, transform);
            drop = vertical;
            if (data->ground_height - height < drop)
                vertical = data->ground_height - height;
            else if (vertical < 0.0f)
                vertical = 0.0f;
            math_approach_target_with_braking(&vertical, data->ground_height - height, PAL_ACCEL(PER_SEC_SQ(40)), PAL_ACCEL(PER_SEC_SQ(40)), 1.0f);
            vec_transform_and_set_height(object, data->velocity, data->velocity, vertical, transform);
        }
    }
}
