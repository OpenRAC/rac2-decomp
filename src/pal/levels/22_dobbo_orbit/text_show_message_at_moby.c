#include "common.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"

/* text_show_message_at_moby (120 bytes): spawns into the caller's object, paints a font-mode
   string and arms its animation, like moby_explode. snd_play_from_class_bank returns a value;
   declaring it void reorders the argument setup of its call. */

extern Impact *moby_get_hit(void *, int, int);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern void DeleteMoby(void *object);

/* Shows a text message at the object and starts its effect. Does nothing if the object has no target. */
void text_show_message_at_moby_pal(u8 *moby, int unused_a, int unused_b) {
    Moby *moby_copy = moby;
    Impact *target;
    target = moby_get_hit(moby, -1, 0);
    if ((void *)target == 0)
        return;
    snd_play_from_class_bank(0xC + math_random_int_below(3), 0, moby_copy, 0xE0B);
    part_spawn_explosion_with_sparks_pal(moby_copy, moby_copy->position, -1, 2.0f, 13.0f);
    DeleteMoby(moby_copy);
}
