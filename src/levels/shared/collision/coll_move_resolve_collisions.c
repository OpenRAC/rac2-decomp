#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "vector_math.h"

extern int fast_dec_word_timer(void *);
extern void vec_add_transformed_point(void *, void *, float, float, float);
extern float vec_get_horizontal_offset_length(void *object, void *vector, void *matrix);
extern float gravity_get_center_distance(void *position);
/* coll_move_resolve_collisions in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections). */
#include "structs/vector.h"

extern int coll_check_sphere_hit_l02(void *, void *);
/* Canonical pointer inputs and float return are explicit. */
extern void vec_transform_and_scale(char *, char *, char *, float, char *);
extern void vec_transform_and_set_height(char *, char *, char *, float, char *);

/* Moves an object by its velocity and pushes it out of any walls it touched, trying up to 8 times. It slows the object, keeps it above the ground and counts how long it has been touching. */
void coll_move_resolve_collisions(Moby *object, MoveController *data, void *originalPosition, void *scratch, char *transform) {
    VecQuad before;
    int hit, i;
    float speed, height;
    FastVecAdd(object->position, object->position, data->velocity);
    qcopy(&before, object->position);
    data->wall_moby = 0;
    qzero(data->wall_point);
    {
        int changed = 0;
        for (i = 0; i < 8; i++) {
            hit = coll_check_sphere_hit_l02(object, data);
            changed |= hit;
            if (!hit)
                break;
        }
        if (changed) {
            FastVecSub(data->velocity, object->position, originalPosition);
            speed = vec_get_horizontal_offset_length(object, data->velocity, transform);
            if (data->speed < speed)
                vec_transform_and_scale(object, data->velocity, data->velocity, data->speed, transform);
            else
                data->speed = speed;
            height = gravity_get_center_distance(object->position);
            if (height <= data->ground_height) {
                float zero = 0.0f;
                vec_add_transformed_point(object, object->position, zero, zero, data->ground_height - height);
                vec_transform_and_set_height(object, data->velocity, data->velocity, zero, transform);
            }
            if (data->speed < data->max_speed * 0.5f)
                data->blocked_frames += 1;
            else
                fast_dec_word_timer(&data->blocked_frames);
        } else {
            fast_dec_word_timer(&data->blocked_frames);
        }
        FastVecSub(data->last_step, object->position, &before);
    }
}
