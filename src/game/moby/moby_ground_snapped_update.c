#include "common.h"
#include "pvars/nanotech_ball.h"
#include "structs/moby.h"

extern int moby_is_in_selected_zone(void *);
extern void moby_set_state(unsigned char *, unsigned char, int);
extern int coll_apply_push_to_object(void *, void *, void *, void *, void *, void *);
extern void gravity_offset_position(void *, float *, float *, float);
extern int CollLine(void *, void *, int, void *, int);
extern int moby_is_in_special_class_range(void *);
extern char *moby_get_private_value_2(char *);
extern int moby_get_attachment_rotation_angles(char *, char *, char *, char *, char *, char *);
/* Partial contact view; the external allocation remains incomplete. */
typedef struct { char prefix[0x18]; char *target; char reserved[0xC]; float height; } ContactView;
extern char g_ground_snap_collision_hit[];

/* Keeps an object on the floor. It finds the ground below, rides any moving platform, and falls with gravity when in the air. */
void moby_ground_snapped_update(Moby *object)
{
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    char scratch[16] __attribute__((aligned(16)));
    NanotechBallVars *data = object->pvars;
    float height;
    float gravity;
    int hit = 0;
    ContactView *contact;
    if (!moby_is_in_selected_zone(object->position)) {
        moby_set_state(object, 5, -1);
        return;
    }
    if ((void *)data->target) {
        qzero_nc(scratch);
        coll_apply_push_to_object(object, (void *)data->target, data->push_position,
                       scratch, object->position, scratch);
    }
    qcopy(start, object->position);
    gravity_offset_position(object->position, start, start, -0.5f);
    qcopy(end, start);
    gravity_offset_position(object->position, end, end, 1.5f);
    if (CollLine(start, end, 2, object, 0)) {
        hit = 1;
        height = *(float *)(g_ground_snap_collision_hit + 0x28);
    } else {
        height = end[2];
    }
    if (hit) {
        contact = (ContactView *)g_ground_snap_collision_hit;
        if (contact->target) {
            if (moby_is_in_special_class_range(contact->target)) {
                float x, y;
                x = *(float *)(contact->target + 0x10);
                data->gravity_offset[0] = x;
                object->position[0] = x;
                y = *(float *)(contact->target + 0x14);
                data->gravity_offset[1] = y;
                object->position[1] = y;
                object->position[2] = contact->height;
                qcopy(data->gravity_offset, object->position);
                gravity_offset_position(object->position, data->gravity_offset, data->gravity_offset, -0.5f);
            } else if (!(void *)data->target && moby_get_private_value_2(contact->target)) {
                char *target = contact->target;
                data->target = target;
                moby_get_attachment_rotation_angles((char *)object, target, object->position,
                               object->rot, data->push_position, scratch);
            }
        }
    }
    if (object->position[2] <= height) {
        object->position[2] = height;
        object->command = 0;
        data->gravity = 0;
    } else {
        object->command = 1;
        if ((void *)data->target)
            data->push_position[2] -= data->gravity;
        else
            object->position[2] -= data->gravity;
        gravity = data->gravity + 0.0027222223579883575f;
        data->gravity = gravity < 0.3f ? gravity : 0.3f;
    }
}
