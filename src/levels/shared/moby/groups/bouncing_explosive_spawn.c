#include "names.h"
/* Reconstructed from retail; standalone all-placement checks pass in all three releases.
 * The lead must still verify strict linked builds. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/bouncing_explosive.h"
#include "structs/vector.h"
extern void vec_add_transformed_or_copy(char *,char *,char *);
extern float fast_arc_tan(float,float);
extern void func_002A0F48(char *);
extern unsigned short g_bouncing_explosive_timer __attribute__((sda));
extern float g_bouncing_explosive_speed_scale __attribute__((sda));

/* Creates a bouncing explosive moby (class 3315) at the given position, with its throw
   velocity, owner and timer. */
char *bouncing_explosive_spawn(int owner, char *position, char *velocity, int value, float scale)
{
    Moby *object = CreateMoby(0xcf3 /* moby class 3315 */);
    BouncingExplosiveVars *state;
    float angle;
    unsigned short timer;
    if (object != 0) {
        state = object->pvars;
        object->update_dist = 0xff;
        object->draw_dist = 0xff;
        object->in_view = 1;
        object->state = 0;
        state->owner = owner;
        *(VecQuad *)object->position = *(VecQuad *)position;
        *(VecQuad *)state->velocity = *(VecQuad *)velocity;
        vec_add_transformed_or_copy(state->velocity, state->velocity, position);
        timer = g_bouncing_explosive_timer;
        state->velocity[3] = scale;
        state->unk_20 = value;
        state->timer = timer;
        state->unk_2A = 0;
        *(int *)object->rot = 0;
        *(int *)&object->rot[1] = 0;
        angle = fast_arc_tan(*(float *)velocity, *(float *)(velocity+4));
        object->scale *= g_bouncing_explosive_speed_scale;
        object->rot[2] = angle;
        func_002A0F48(object);
    }
    return object;
}
