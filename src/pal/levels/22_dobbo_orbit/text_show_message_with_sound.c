#include "common.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"

#include "structs/hero.h"
extern Impact *moby_get_hit(void *a0, s32 a1, s32 a2);
extern void part_spawn_explosion_with_sparks_pal(u8 *a0, void *a1, s32 a2, f32 f12, f32 f13);
extern void part_spawn_masked_debris_pal(char *a0, s32 a1, f32 *a2, u8 a3, f32 f12, f32 f13, f32 f14,
                        f32 f15);
extern void DeleteMoby(char *a0);
extern void DeleteMoby(char *a0);

/* Shows a text message with a sound at the object and starts its effect. Does nothing if the object has no target. */
void text_show_message_with_sound_pal(s32 moby_addr, s32 unused1, s32 unused2)
{
    Moby *moby = moby_addr;
    Impact *target = moby_get_hit(moby, -1, 0);
    char offset[0x10];

    if (target == 0)
        return;
    snd_play_from_class_bank(math_random_int_below(3) + 0xC, 0, moby, 0xE0B);
    part_spawn_explosion_with_sparks_pal((u8 *)moby, moby->position, -1, 2.0f, 13.0f);
    PlayMobySound(0, 0, moby);
    vec_scale_to_length(offset, target->push, 0.3f);
    part_spawn_masked_debris_pal(moby, 3, (f32 *)offset, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
    DeleteMoby(moby);
}
