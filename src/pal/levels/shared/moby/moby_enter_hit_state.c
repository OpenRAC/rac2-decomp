#include "common.h"
#include "structs/moby.h"

extern char g_explosion_effect_desc[] __attribute__((sda));
extern void moby_set_state(u8 *, u8, s32);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern int snd_play_from_class_bank(int, int, char *, int);

/* Enters the hit state once, optionally spawning the impact effect and sound. */
s32 moby_enter_hit_state_pal(Moby *self, s32 effect) {
    if (self->state != 2) {
        moby_set_state(self, 2, -1);
        *(s32 *)(self->pvars + 0x28) = effect;
        if (effect) {
            SpawnExplosionEffects_pal(self, g_explosion_effect_desc, self->position, 0.0f, 0.0f, 5, 3, 8,
                          5.0f, 4.900000095367432f, 32.0f, 2.0f, -1, 0.0f, 1, 1, -1, 0, 0x810001);
            snd_play_from_class_bank(1, 0, (char *)self, 0x1152);
        }
        return 0;
    }
    return 1;
}

