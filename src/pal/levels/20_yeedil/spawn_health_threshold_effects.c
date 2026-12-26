#include "include_asm.h"

#include "common.h"
#include "pvars/yeedil_trooper.h"
#include "structs/moby.h"

extern int FloatToInt(float);
extern float math_random_signed_float_range(float, float);
extern float FastAddRotations(float, float);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void *cam_moby_create_pal(void *, int, int, int, void *, void *, void *, float, float, int);
extern int snd_play_from_global_bank(int, int, int);
extern void DeleteMoby(void *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void moby_fade_out_update_pal(unsigned char *);
extern char g_hero_l20_extra_state[];

/* Drops pieces off the trooper as its health falls, and removes its parts when it is out of health. */
void SpawnHealthThresholdEffects_pal(Moby *self) {
    YeedilTrooperVars *state = self->pvars;
    float buf[4];
    int i;
    unsigned int threshold;
    int bit;
    float angle, speed;
    char *effect;
    char *global;
    void (*callback)(unsigned char *);

    if ((void *)state->child_254 == 0) return;
    {
        float health = state->info.health;
        float maximum = (float)state->info.max_health;
        float fraction;
        fraction = health / maximum;
        threshold = FloatToInt(fraction * 255.0f) & 0xFF;
        global = g_hero_l20_extra_state;
        callback = moby_fade_out_update_pal;
        for (i = 0; i < 10; i++) {
            if ((unsigned int)(i - 4) < 2) continue;
            if (i == 7) continue;
            bit = 1 << i;
            if ((*(unsigned short *)(((char *)(void *)state->child_254) + 0x7C) & bit) == 0) continue;
            if (threshold >= *(unsigned char *)((char *)state + i + 0x270)) continue;
            angle = FastAddRotations(math_random_signed_float_range(90.0f, 120.0f) * 0.017453294f, *(float *)(global + 0x158));
            speed = math_random_float_range(2.0f, 4.0f) * 0.020000001f;
            buf[0] = FastCos(angle) * speed;
            buf[1] = FastSin(angle) * speed;
            buf[2] = 0.0f;
            buf[2] = math_random_float_range(5.0f, 8.0f) * 0.020000001f;
            effect = cam_moby_create_pal((void *)state->child_254, 1,
                *(short *)(((char *)(void *)state->child_254) + 0xAA), i,
                ((char *)(void *)state->child_254) + 0x10, ((char *)(void *)state->child_254) + 0xF0,
                buf, 90.0f, 15.0f, 255);
            if (effect) *(void (**)(unsigned char *))(effect + 0x64) = callback;
            *(unsigned short *)(((char *)(void *)state->child_254) + 0x7C) &= ~bit;
            snd_play_from_global_bank(7, 0, 0);
        }
    }
    if (state->info.health <= 0.0f) {
        char **p = (char **)&state->child_258;
        int j;
        for (j = 1; j >= 0; j--, p++) {
            if (*p != 0) {
                DeleteMoby(*p);
                *p = 0;
            }
        }
        if ((void *)state->child_254 != 0) {
            DeleteMoby((void *)state->child_254);
            state->child_254 = 0;
            qcopy(buf, self->position);
            buf[2] += 1.0f;
            SpawnExplosion_pal(buf, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 0.5f, 20.0f, 1, 0, 0, 0);
        }
    }
}
