#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/cloud_object.h"
#include "structs/moby.h"

extern char g_cloud_path_points[];
extern char g_cloud_target_pos[16] __attribute__((sda));
extern int cloud_check_object_blocked(void *);
extern char *moby_spawn_explosion_effect_pal(void *, int, int, int, int, int, int, int, float);
extern char *moby_spawn_large_explosion_pal(void *, int, int, int, int, int, int, int, int, int, int, float);
extern void cloud_object_bounce_velocity_pal(void *);
extern void cloud_drop_reward(char *, int);
extern char *cloud_spawn_object_pal(int);

/* Update of a cloud object spawned by cloud_spawn_object_pal. State 0 waits for the timer at
   work+0x1C; state 1 steers to its point in g_cloud_path_points (state 2 within 2 units); state 2
   steers to the 16-byte target g_cloud_target_pos and bursts there. Then the velocity at work+0
   moves the object and decays, the angles spin, and leaving the 2..1021 box (or
   cloud_check_object_blocked) bursts it as well; otherwise cloud_object_bounce_velocity_pal runs on a random half of the frames.
   -G16 for the $gp target; -frac2-gcse-unsplit-edges keeps the object+0x10 PRE copy in the
   dispatch block, as retail (the split edge of the state-0 timer test would get its own). */
void cloud_object_update_pal(Moby *object)
{
    CloudObjectVars *work = object->pvars;

    switch (object->state) {
    case 0:
        if (fast_dec_word_timer(&work->timer))
            moby_set_state(object, 1, -1);
        break;
    case 1: {
        float speed = math_random_float_range(2.0f, 4.0f) * PAL_SPEED(PER_SEC(1));
        vec_spring_to_target(object->position, g_cloud_path_points + work->path_point * 16, &work->speed,
                      PAL_ACCEL(PER_SEC_SQ(3)), PAL_ACCEL(PER_SEC_SQ(100)), speed);
        if (fast_vec_dist(object->position, g_cloud_path_points + work->path_point * 16) < 2.0f)
            moby_set_state(object, 2, -1);
        break;
    }
    case 2:
        vec_spring_to_target(object->position, g_cloud_target_pos, &work->speed, 0.0048f, 0.0048f,
                      PAL_SPEED(PER_SEC(8)));
        if (fast_vec_dist(object->position, g_cloud_target_pos) < 0.5f) {
            if (object->oclass == MOBY_CLASS_CLOUD_OBJECT)
                moby_spawn_explosion_effect_pal(object->position, 0, 0, 0, 0, 15, 0, 1, 0.7f);
            else
                moby_spawn_large_explosion_pal(object->position, 0, 0, 0, 0, 10, 20, 1, 1, 0, 0, 0.7f);
            cloud_spawn_object_pal(work->drop_chance);
            DeleteMoby(object);
            return;
        }
        break;
    }
    FastVecAdd(object->position, object->position, work);
    vec_scale_to_length(work, work, FastVecLength(work) * 0.9875f);
    object->rot[2] = FastAddRotations(object->rot[2], 0.03f);
    object->rot[0] = FastAddRotations(object->rot[0], 0.01f);
    object->rot[1] = FastAddRotations(object->rot[1], -0.02f);
    if (cloud_check_object_blocked(object) || object->position[0] < 2.0f || object->position[0] > 1021.0f ||
        object->position[1] < 2.0f || object->position[1] > 1021.0f ||
        object->position[2] < 2.0f || object->position[2] > 1021.0f) {
        cloud_drop_reward(object, 0);
        if (object->oclass == MOBY_CLASS_CLOUD_OBJECT)
            moby_spawn_explosion_effect_pal(object->position, 0, 0, 0, 0, 30, 0, 1, 0.7f);
        else
            moby_spawn_large_explosion_pal(object->position, 0, 0, 0, 0, 20, 40, 1, 1, 0, 0, 0.7f);
        cloud_spawn_object_pal(work->drop_chance);
        DeleteMoby(object);
    } else if (math_random_int_below(2)) {
        cloud_object_bounce_velocity_pal(object);
    }
}
