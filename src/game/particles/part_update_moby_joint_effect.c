#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

typedef struct {
    Moby *moby;
    u8 joint;
    u8 length_variation; /* in percent */
    s16 oclass; /* of the moby, to notice that its slot was used again */
    f32 width;
    f32 length;
} JointLink;

/* The type's own data, at Particle.data. */
typedef struct {
    f32 end[4]; /* the far end of the line; end[3] is its width there (assumed) */
    JointLink link;
} JointLine;

extern void moby_transform_joint_point(void *moby, int joint, void *out_matrix);
extern void moby_transform_joint_to_world(void *moby, int joint, void *out);

/* Updates a line that comes out of a joint of a moby, with a length and a width that flicker.
   It disappears when the moby is gone. */
void part_update_moby_joint_effect(Particle *particle)
{
    float joint_matrix[16] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    JointLink *link = &((JointLine *)particle->data)->link;
    Moby *moby = link->moby;
    float width;
    float end_width;
    float variation;
    float random;

    if ((moby == 0) || (moby->oclass != link->oclass) || (moby->state == MOBY_FREE)
        || (moby->state == MOBY_DELETED)) {
        part_kill(particle);
        return;
    }
    width = link->width * math_random_float_range(0.05f, 1.0f);
    end_width = ((JointLine *)particle->data)->end[3];
    moby_transform_joint_to_world(((JointLine *)particle->data)->link.moby, link->joint, particle->position);
    moby_transform_joint_point(((JointLine *)particle->data)->link.moby, link->joint, joint_matrix);
    variation = IntToFloat(link->length_variation);
    random = math_random_float_range(-variation, variation);
    vec_scale_to_length(offset, joint_matrix, (random * 0.01f - 1.0f) * link->length);
    FastVecAdd(((JointLine *)particle->data)->end, particle->position, offset);
    particle->position[3] = width;
    ((JointLine *)particle->data)->end[3] = end_width;
}
