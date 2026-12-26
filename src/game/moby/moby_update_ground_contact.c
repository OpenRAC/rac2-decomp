#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"

/* func_002B5828 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */

typedef int Quadword __attribute__((mode(TI)));
extern void coll_find_ground_below_object(void *, void *, float);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern float vec_distance_xy(void *, void *);
extern int coll_check_object_inside_polygon(void *);
extern void anim_start_blended(void *, int, int, int);
extern int coll_is_object_well_above_ground(void *, void *);
extern void moby_queue_hit_default_push(void *, int, int, void *, float);



/* Checks the object against the ground after moving: marks falls, climbs and slopes, resets a bad position, and plays or changes animations to match. */
void moby_update_ground_contact(Moby *self, MoveController *ctl, void *target, void *newpos)
{
    int changed;
    float *position;
    float angle, dist, div, ratio;
    unsigned char b;

    coll_find_ground_below_object(self, ctl, 0.0f);
    changed = 0;
    if (self->position[2] < ctl->ground_height - ctl->max_step_up) {
        changed = 1;
        ctl->result |= 2;
    }
    if (((ctl->flags ^ 1) & 1) && ctl->air_frames < 5) {
        if (ctl->ground_height + ctl->max_step_down < self->position[2]) {
            changed = 1;
            ctl->result |= 1;
        }
    }
    if (ctl->ground_frames != 0) {
        angle = fast_arc_tan(ctl->ground_normal[2], vec_length_xy(ctl->ground_normal));
        if (ctl->max_slope < angle) {
            changed = 1;
            ctl->result |= 4;
        }
    }
    position = self->position;
    if (changed) {
        *(Quadword *)position = *(Quadword *)newpos;
        coll_find_ground_below_object(self, ctl, 0.0f);
    }
    if (self->position[2] <= ctl->ground_height) {
        if (ctl->ground_height <= self->position[2] - ctl->velocity[2])
            self->position[2] = ctl->ground_height;
        ctl->air_frames = 0;
        ctl->ground_frames++;
    } else {
        ctl->ground_frames = 0;
        ctl->air_frames++;
    }
    dist = vec_distance_xy(position, target);
    ctl->target_distance = dist;
    if (dist <= ctl->arrive_distance)
        ctl->result |= 0x80;
    if (ctl->inner_flags & 1) {
        if (coll_check_object_inside_polygon(self))
            ctl->inner_flags &= ~1;
        else
            ctl->result |= 0x100;
    }
    if (ctl->flags & 0x80) {
        if (self->next_seq == ctl->walk_anim || self->next_seq == ctl->run_anim) {
            div = ctl->anim_base_speed != 0.0f ? ctl->anim_base_speed : ctl->max_speed;
            ratio = ctl->speed / div;
            self->anim_speed = ratio;
            if (ctl->max_anim_speed < ratio)
                self->anim_speed = ctl->max_anim_speed;
            else if (ratio < 1.0f / ctl->max_anim_speed)
                self->anim_speed = 1.0f / ctl->max_anim_speed;
        }
    }
    if (ctl->flags & 0x40) {
        if ((ctl->inner_flags & 2) && ctl->turn_velocity != 0.0f) {
            if (self->next_seq == ctl->walk_anim || self->next_seq == ctl->run_anim) {
                ctl->anim_before_turn = self->next_seq;
                anim_start_blended(self, 0.0f < ctl->turn_velocity ? ctl->turn_left_anim : ctl->turn_right_anim, 0, 10);
            }
        } else {
            if (self->next_seq == ctl->turn_left_anim || self->next_seq == ctl->turn_right_anim) {
                if (ctl->anim_before_turn != 0xFF)
                    anim_start_blended(self, ctl->anim_before_turn, 0, 10);
            }
        }
    }
    if (ctl->flags & 0x200) {
        if (coll_is_object_well_above_ground(self, ctl))
            moby_queue_hit_default_push(self, 0, 0x10000, position, 255.0f);
    }
}
