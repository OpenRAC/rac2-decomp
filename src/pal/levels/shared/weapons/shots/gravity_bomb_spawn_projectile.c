#include "include_asm.h"

#include "common.h"
#include "pvars/gravity_bomb.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float math_random_float_range(float,float);
extern int part_alloc_effect_slot(char *,int,float,float,float);
extern void func_002A0F48(char *);

/* Creates a Gravity Bomb projectile at the given position with the given direction and random spin. */
char *gravity_bomb_spawn_projectile_pal(int owner, char *position, char *direction)
{
    Moby *object = CreateMoby(0xCE4);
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
        first = math_random_float_range(0.062831864f,0.12566373f);
        state->roll_speed = first;
        second = math_random_float_range(0.062831864f,0.12566373f);
        state->owner = owner;
        state->unk_18 = 0;
        state->pitch_speed = second;
        state->effect_slot = part_alloc_effect_slot(object,0,1.0f,1.0f,1.0f);
        func_002A0F48(object);
    }
    return object;
}
