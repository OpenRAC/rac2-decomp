#ifndef GAME_COLLISION_H
#define GAME_COLLISION_H

/* Collision tests, the ground and gravity. */

#include "common.h"

struct Moby;

extern int CollideSweptSphere(void *sphere);
extern int coll_apply_push_to_object(struct Moby *rider, struct Moby *carrier, void *local_position,
    void *local_rotation, void *out_position, void *out_rotation);
extern void coll_clear_map_bits_around_pos(void *position);
extern float coll_get_ground_distance_below(void *position, void *owner, void *output);
extern float coll_get_ground_height_at_position(void *position, void *direction);
extern float coll_get_ground_height_under_object(void *object);
extern float coll_get_heightmap_height(void *position);
extern int coll_is_point_inside_unit_sphere(void *point, int index);
extern int coll_point_inside_record_volume(void *transform, int index);
extern int coll_point_inside_region(void *pos, int index);
extern float coll_probe_ground_height_below(void *object, int mode, float amount);
extern int coll_process_triangles(void *, float);
extern f32 coll_project_point_on_segment(void *result, void *point, void *seg_start, void *seg_end);
extern void coll_push_vector_from_negative_axes(void *basis, void *vec);
extern int coll_test_point(void *, int, void *, float);
extern int coll_test_point_against_shapes(void *, int, int, int, int);
extern int coll_update_controller(struct Moby *object, void *target, void *input);
extern float gravity_get_center_distance(void *position);
extern void gravity_get_dir_at_object(void *, void *, int);
extern void gravity_get_up_direction(void *origin, void *out_dir, int flag);
extern void gravity_offset_position(void *position, void *result, void *base, float distance);

#endif /* GAME_COLLISION_H */
