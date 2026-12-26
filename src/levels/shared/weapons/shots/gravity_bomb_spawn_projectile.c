#include "names.h"
/* Reconstructed from retail; standalone all-placement checks pass in both USA releases (canonical name absent in PAL).
 * The lead must still verify strict linked builds. */
#include "common.h"
#include "pvars/gravity_bomb.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float math_random_float_range(float,float);
extern int part_alloc_effect_slot(char *,int,float,float,float);
extern void func_002A0F48(char *);

/* Creates a Gravity Bomb projectile at the given position with the given direction and random spin. */
char *gravity_bomb_spawn_projectile(int owner, char *position, char *direction)
{
    Moby *object = CreateMoby(0xce4 /* moby class 3300 */);
    GravityBombVars *state;
    float first,second;
    unsigned char stamp;
    if (object != 0) {
        state = object->pvars;
        stamp = 0xff;
        object->draw_dist = stamp;
        object->update_dist = stamp;
        object->state = 0;
        *(VecQuad *)object->position = *(VecQuad *)position;
        *(VecQuad *)state->velocity = *(VecQuad *)direction;
        object->scale = 0.01f;
        first = math_random_float_range(0.052359886f,0.10471977f);
        state->roll_speed = first;
        second = math_random_float_range(0.052359886f,0.10471977f);
        state->owner = owner;
        state->unk_18 = 0;
        state->pitch_speed = second;
        state->effect_slot = part_alloc_effect_slot(object,0,1.0f,1.0f,1.0f);
        func_002A0F48(object);
    }
    return object;
}
