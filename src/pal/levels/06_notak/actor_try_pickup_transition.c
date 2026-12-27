#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
extern void anim_start_blended_pal(char *, int, int, int);
extern int coll_process_hit(void *, float, int, char *, void *);
extern CollisionHit g_collision_hit_l06;

/* Runs the shared pickup test: when the object is in the given state and the draw is inside the window, aims at the target and, on a hit with the expected tag, hands over to the next state. */
void actor_try_pickup_transition_pal(Moby *obj, float anim_min, Moby *self, float anim_max, int kind, int anim_id, float hit_speed, float hit_power, float hit_radius,
                       int next_anim, int anim_arg, int next_state, void *target)
{
    float impulse[4] __attribute__((aligned(16)));
    char hit_desc[0x30] __attribute__((aligned(16)));
    float hit_point[4] __attribute__((aligned(16)));
    float anim_value = moby_get_anim_value(obj);
    char *velocity;

    if (obj->state == kind && obj->seq == anim_id && anim_min < anim_value && anim_value < anim_max) {
        velocity = self->rot_rows[0];
        vec_scale_to_length(impulse, velocity, hit_speed);
        impulse[2] = 1.0f;
        make_hit_descriptor(hit_desc, obj, 1, impulse, hit_power);
        moby_transform_joint_to_world(obj, 0, hit_point);
        if (coll_process_hit(hit_point, hit_radius, 0x21, obj, hit_desc) != 0 && (void *)g_collision_hit_l06.moby == target) {
            FastVecScale(velocity, velocity, -1.0f);
            self->rot_rows[0][2] = -PAL_SPEED(0.05f);
            if (obj->next_seq != next_anim)
                anim_start_blended_pal(obj, next_anim, anim_arg, 5);
            obj->state = next_state;
        }
    }
}
