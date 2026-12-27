#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"

extern Vec4 g_zero_vector_l18 __attribute__((sda));
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);

/* Enters the hit state once, optionally spawning the impact effect and sound. */
s32 moby_enter_hit_state_pal(Moby *self, s32 effect) {
    if (self->state != 2) {
        moby_set_state(self, 2, -1);
        *(s32 *)(self->pvars + 0x28) = effect;
        if (effect) {
            SpawnExplosionEffects_pal(self, &g_zero_vector_l18, self->position, 0.0f, 0.0f, 5, 3, 8,
                          5.0f, 4.9f, 32.0f, 2.0f, -1, 0.0f, 1, 1, -1, 0, 0x810001);
            snd_play_from_class_bank(1, 0, self, 0x1152);
        }
        return 0;
    }
    return 1;
}
