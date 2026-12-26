#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern char *moby_get_hit(char *, int, int);
extern int fast_dec_word_timer(int *);
extern int PlayMobySound(int, int, char *);
extern void gfx_start_color_fade_pal(char *, char *);
extern void vec_add_random_offset(float *, float);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void gfx_update_color_fade_pal(char *, char *);

/* Checks whether something hit the object. It takes damage from each hit and bursts when its health runs out (PAL copy). */
void moby_apply_hit_damage_game_pal(Moby *object)
{
    char *state = object->pvars;
    char *hit = moby_get_hit(object, 0x30001, 0);
    float direction[4];

    fast_dec_word_timer((int *)(state + 0x28));
    fast_dec_word_timer((int *)(state + 0x2C));
    if (hit != 0 && (*(int *)(hit + 0x20) != *(int *)(state + 0x34) ||
                     *(int *)(state + 0x28) == 0)) {
        *(int *)(state + 0x34) = *(int *)(hit + 0x20);
        *(int *)(state + 0x28) = 25;
        if (*(int *)(state + 0x2C) == 0) {
            if (*(unsigned short *)(hit + 0x28) == 0x101 && *(int *)(state + 0x30) == 0) {
                *(int *)(state + 0x2C) = 83;
                *(int *)(state + 0x30) = 1;
            } else {
                *(int *)(state + 0x30) = 0;
            }
        }
        PlayMobySound(0, 0, object);
        *(float *)(state + 0x24) -= *(float *)(hit + 0x2C);
        gfx_start_color_fade_pal(object, state);
        if (*(float *)(state + 0x24) < 0.0f) {
            vec_add_random_offset(direction, 0.6f);
            SpawnExplosionEffects_pal(object, direction, 0, 0.0f, 0.0f, 0, 0, 0,
                         4.0f, 3.0f, 9.0f, 1.0f, 2, 12.0f, 1, 1, -1, 0, 0x810001);
            object->state = 6;
        }
    }
    ((unsigned char *)object)[0xA8] = 0xFF;
    gfx_update_color_fade_pal(object, state);
}


/* func_PAL_0030FCE8 is defined in 0030F2B0-spring.c. */

