#include "common.h"
#include "units.h"
#include "pvars/yeedil_trooper.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"


/* SpawnHealthThresholdEffects sheds damage effects as health falls below each threshold (compare
   part_spawn_damage_debris). Its unit is built with -g: retail has the two nops -g leaves before the
   div.s. The final copy uses qcopy (the retail materialises both transfer addresses). */

extern void *cam_moby_create(void *, int, int, int, void *, void *, void *, float, float, int);
extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void moby_fade_out_update(unsigned char *);
extern char g_camera_l20_state[];

/* Drops pieces off the trooper as its health falls, and removes its parts when it is out of health. */
void SpawnHealthThresholdEffects(Moby *self) {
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
        global = g_camera_l20_state;
        callback = moby_fade_out_update;
        for (i = 0; i < 10; i++) {
            if ((unsigned int)(i - 4) < 2) continue;
            if (i == 7) continue;
            bit = 1 << i;
            if ((state->child_254->parts_left & bit) == 0) continue;
            if (threshold >= *(unsigned char *)((char *)state + i + 0x270)) continue;
            angle = FastAddRotations(math_random_signed_float_range(90.0f, 120.0f) * DEG(1), *(float *)(global + 0x158));
            speed = math_random_float_range(2.0f, 4.0f) * PER_SEC(1);
            buf[0] = FastCos(angle) * speed;
            buf[1] = FastSin(angle) * speed;
            buf[2] = 0.0f;
            buf[2] = math_random_float_range(5.0f, 8.0f) * PER_SEC(1);
            effect = cam_moby_create((void *)state->child_254, 1,
                state->child_254->oclass, i,
                state->child_254->position, state->child_254->rot,
                buf, 90.0f, 15.0f, 255);
            if (effect) *(void (**)(unsigned char *))(effect + 0x64) = callback;
            state->child_254->parts_left &= ~bit;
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
            SpawnExplosion(buf, 0.5f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1, 0, 0, 0, 20.0f);
        }
    }
}
