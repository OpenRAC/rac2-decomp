/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/particles/moby_attached.h"
#include "vector_math.h"


extern u8 *g_particle_picture_list_pointer; /* the pictures of the type; this is the linker's name for them */

/* Spawns a particle that stays at an offset from a moby or one of its joints, or at the offset itself when there is no
   moby. to_camera draws it that far towards the camera, and a draw distance above 0 is used instead of the moby's. */
Particle *part_spawn_object_following_effect(VecQuad *offset, Moby *moby, int color, int joint, int picture, int life,
                                             int fades_by_facing, int draw_dist, f32 size, f32 to_camera)
{
    Particle *particle = part_alloc(PARTICLE_MOBY_ATTACHED);

    if (particle != 0) {
        f32 near = 4.0f; /* KEPT: PARTICLE_DRAW_RANGE's 1.0f; the object keeps it for the two uses below. */

        particle->color = color;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->size = size;
        particle->shape = 0;
        particle->blend = PARTICLE_ADDS;
        particle->spin = math_random_int_below(255);
        particle->texture = g_particle_picture_list_pointer[picture];
        particle->timer = life;
        ((Attachment *)particle->data)->moby = moby;
        {
            Attachment *attachment = (Attachment *)particle->data;

            attachment->joint = joint;
            attachment->to_camera = to_camera;
            attachment->fades_by_facing = fades_by_facing;
            *(VecQuad *)attachment->offset = *offset;
            if (picture == 0) {
                attachment->spins_with_view = 1;
            }
        }
        if (moby != 0) {
            vec_copy(particle->position, moby->position);
            FastVecAdd(particle->position, particle->position, ((Attachment *)particle->data)->offset);
            if (draw_dist > 0) {
                particle->draw_range = ((draw_dist >> 5) << 4) + FloatToInt(near);
            } else {
                particle->draw_range = ((moby->draw_dist >> 5) << 4) + FloatToInt(near);
            }
        } else {
            *(VecQuad *)particle->position = *offset;
        }
    }
    return particle;
}
