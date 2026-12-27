#include "common.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "vector_math.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/factory_door.h"
extern void anim_start_blended_pal(u8 *, s32, s32, s32);
extern void door_spawn_debris_piece(u8 *, void *, void *, s32);

/* Updates a door (Factory Door and similar, moby class 4933 too). It opens and closes with animations and throws out small pieces of itself each time. The pieces fly off and are then removed. (PAL: 50 Hz piece velocities) */
void factory_door_update_pal(Moby *object)
{
    Vec4 position, velocity;
    f32 scale;
    u8 *vars;
    switch (object->state) {
    case 0:
        moby_set_state(object, FACTORY_DOOR_IS_SHUT, -1);
        break;
    case FACTORY_DOOR_IS_SHUT:
        if (moby_is_switched_on(object) != 0) {
            f32 initial;
            moby_set_state(object, FACTORY_DOOR_OPENS, -1);
            anim_start_immediate(object, 1, 0);
            object->collision = 0;
            initial = object->scale / object->pclass->scale;
            position.q = 0;
            position.f[2] = initial * 0.06953642f;
            door_spawn_debris_piece(object, object->position, &position, 0x32);
        }
        break;
    case FACTORY_DOOR_OPENS:
        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            moby_set_state(object, FACTORY_DOOR_IS_OPEN, -1);
            if (object->next_seq != 2)
                anim_start_blended_pal(object, 2, 0, 1);
        }
        break;
    case FACTORY_DOOR_IS_OPEN:
        if (moby_is_switched_on(object) == 0) {
            moby_set_state(object, FACTORY_DOOR_SHUTS, -1);
            anim_start_immediate(object, 3, 0);
            scale = object->scale / object->pclass->scale;
            position.q = 0;
            position.f[2] = scale * 3.5f;
            FastVecAdd(&position, &position, object->position);
            velocity.q = 0;
            scale *= 0.06953642f;
            velocity.f[2] = scale;
            door_spawn_debris_piece(object, &position, &velocity, 0x32);
            object->collision = object->pclass->collision;
        }
        break;
    case FACTORY_DOOR_SHUTS:
        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            moby_set_state(object, FACTORY_DOOR_IS_SHUT, -1);
            if (object->next_seq != 0)
                anim_start_blended_pal(object, 0, 0, 1);
        }
        break;
    case FACTORY_DOOR_FLIES_OFF:
        vars = object->pvars;
        FastVecAdd(object->position, object->position, vars);
        if (fast_dec_word_timer(vars + 0x10) != 0)
            DeleteMoby(object);
        break;
    }
}
