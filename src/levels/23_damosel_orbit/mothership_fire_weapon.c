#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/audio.h"
/* mothership_fire_weapon: Damosel effect trigger. Kind 0xF objects spawn the burst at
   g_mothership_shot_origin along the object's state direction and play sound 0x21; kinds 0x10 and
   0xC, once the timer threshold is reached and the blink mask is full, aim it at arg1 and
   play sound 0x1A (with the explosion) or 0x21. Returns 1 when the object was handled.

   The kind 0xF arm groups its effect in a nonempty one-pass statement, as current RAC1 game
   C does (docs/build/compiler-notes.md, source methods shared with RAC1): its loop notes keep the
   `la` of D_L23_001B3850 ahead of the two frame-address arguments. snd_start_in_slot returns
   int, as its matched definition does. -mno-split-addresses keeps retail's adjacent
   lui/addiu pairs; g_mothership_shot_origin is MACRO_ADDR so each use rematerializes its address. */

#include "structs/moby.h"
#include "pvars/mothership.h"

extern float g_mothership_aim_dot __attribute__((sda));

extern float g_mothership_fire_threshold __attribute__((sda));

extern int g_mothership_line_clear;

extern char g_mothership_shot_origin[] MACRO_ADDR;

extern char g_mothership_aim_direction[];


extern char *directed_shot_create(char *, char *, float *);

extern unsigned char *flying_shot_create_child(char *, char *, char *, int, float);


extern char *SpawnExplosion(char *, float, int, int, int, int, int, int, int, int, int, int, char *, float);

extern void mothership_turn_joints(char *, float, float);

/* Fires the encounter weapon when it is ready: spawns the burst or the explosion shot and plays its sound. Returns 1 if the object was handled. */
int mothership_fire_weapon(Moby *moby, char *target_pos) {
    MothershipVars *state = moby->pvars;
    float tmp;
    float vec[4];
    int kind = moby->state;

    if (kind != 0xF) {
        if (kind == 0x10 || kind == 0xC) {
            if (g_mothership_line_clear == 0)
                return 0;
        } else
            return 0;
    } else {
        if ((moby->state_time & 3) != 2)
            return 1;
        do {
            vec_scale_to_length((char *)vec, g_mothership_aim_direction, state->aim_speed * PER_SEC(1));
            tmp = state->damage * 1.5f;
            directed_shot_create(g_mothership_shot_origin, (char *)vec, &tmp);
        } while (0);
        snd_start_in_slot(0x21, 0, 0);
        return 1;
    }
    if (!(g_mothership_aim_dot >= g_mothership_fire_threshold))
        return 1;
    mothership_turn_joints(moby, 2.0f, 2.0f);
    if (moby->state == 0x10) {
        int m = state->blink_level_336;
        if ((moby->state_time & ((1 << (9 - m)) - 1)) != ((1 << (9 - m)) - 1))
            return 1;
        FastVecSub((char *)vec, target_pos, g_mothership_shot_origin);
        vec_scale_to_length((char *)vec, (char *)vec, state->push_speed * PER_SEC(1));
        flying_shot_create_child(moby, (char *)vec, g_mothership_shot_origin, 0, state->shot_damage);
        SpawnExplosion(g_mothership_shot_origin, 0.5f, 0, 2, 3, 2, 2, 0xA, 0, 1, 1, 0, 0, 20.0f);
        snd_start_in_slot(0x1A, 0, 0);
    } else {
        int m = state->blink_level_334;
        if ((moby->state_time & ((1 << (9 - m)) - 1)) != ((1 << (9 - m)) - 1))
            return 1;
        FastVecSub((char *)vec, target_pos, g_mothership_aim_direction);
        vec_scale_to_length((char *)vec, (char *)vec, state->aim_speed * PER_SEC(1));
        directed_shot_create(g_mothership_shot_origin, (char *)vec, &state->damage);
        snd_start_in_slot(0x21, 0, 0);
    }
    return 1;
}
