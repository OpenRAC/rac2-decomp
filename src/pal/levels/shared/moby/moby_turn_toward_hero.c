#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

#include "structs/hero.h"
extern int moby_get_vars_state_word_any_3(void *);


/* Turns a moby toward the hero (PAL). */
void moby_turn_toward_hero_pal(Moby *object)
{
    char tmp[16];
    FastVecSub(tmp, g_hero.motion.pos, object->position);
    creature_turn_toward_target(object, (void *)moby_get_vars_state_word_any_3(object), tmp, 0);
}
