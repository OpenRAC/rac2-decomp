#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"

/* moby_step_controller is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt). Its two returns
   keep the final status load in the block of the calls: with one shared return the block would
   end in the calls, add_branch_dependences would tie the argument moves of moby_update_ground_contact and
   $a3 would be set last. moby_update_controller_velocity is passed the two scratch slots retail really sets. */

extern int g_level_frame_count __attribute__((sda));
extern void coll_check_ground_object_touch(void *, void *);
extern void moby_update_controller_velocity_pal(void *, void *, void *, void *, void *, float);
extern void coll_apply_velocity_and_resolve(void *, void *, void *, void *);
extern void moby_update_ground_contact_pal(void *, void *, void *, void *);
extern void anim_update_foot_tilt_angles(void *, void *, float);
extern void thread_accumulate_timer_ticks(void);


/* Runs one movement step for an object that has a movement controller: finds the ground, moves it toward the target, resolves collisions and returns the controller status. */
int moby_step_controller_pal(Moby *self, void *target, float amount)
{
    MoveController *data = moby_get_controller(self);
    VecQuad work[3];

    if (data == 0)
        return 8;
    if (g_level_frame_count == data->last_frame)
        return data->result;
    data->last_result = data->result;
    data->result = 0;
    if (!(data->flags & 0x100))
        coll_check_ground_object_touch(self, data);
    {
        VecQuad *src = (VecQuad *)self->position;
        work[0] = *src;
    }
    if (g_level_frame_count - data->last_frame >= 2 || data->last_frame == 0) {
        coll_find_ground_below_object(self, data, 0.0f);
        data->anim_before_turn = 0xFF;
        data->inner_flags &= ~2;
        data->turn_velocity = 0.0f;
        data->blocked_frames = 0;
        vec_clear_128(data->velocity);
    }
    data->last_frame = g_level_frame_count;
    moby_update_controller_velocity_pal(self, data, target, &work[1], &work[2], amount);
    coll_apply_velocity_and_resolve(self, data, work, &work[2]);
    moby_update_ground_contact_pal(self, data, target, work);
    anim_update_foot_tilt_angles(self, data, amount);
    thread_accumulate_timer_ticks();
    return data->result;
}
