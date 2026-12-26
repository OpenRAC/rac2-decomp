#include "names.h"
#include "structs/moby.h"
/* func_L22_003E87B8 (120 bytes): spawns into the caller's object, paints a font-mode
   string and arms its animation, like func_L22_003D4320. func_002E5DA0 returns a value;
   declaring it void reorders the argument setup of its call. */
#include "common.h"

extern void *moby_get_hit(void *, int, int);
extern s32 math_random_int_below(int);
extern int snd_play_from_class_bank(char *, int, void *, int);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern void DeleteMoby(void *object);

/* Shows a text message at the object and starts its effect. Does nothing if the object has no target. */
void text_show_message_at_moby(u8 *moby, int unused_a, int unused_b) {
    Moby *moby_copy = moby;
    void *target;
    target = moby_get_hit(moby, -1, 0);
    if (target == 0)
        return;
    snd_play_from_class_bank(0xC + math_random_int_below(3), 0, moby_copy, 0xE0B);
    part_spawn_explosion_with_sparks(moby_copy, moby_copy->position, -1, 2.0f, 13.0f);
    DeleteMoby(moby_copy);
}
