#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/audio.h"
/* mothership_fire_weapon_pal, the PAL copy of mothership_fire_weapon: the same C, where rename directed_shot_create becomes directed_shot_create_pal; rename mothership_turn_joints becomes mothership_turn_joints_pal; rename flying_shot_create_child becomes flying_shot_create_child_pal; rename SpawnExplosion becomes SpawnExplosion_pal. */
/* mothership_fire_weapon_pal: Damosel effect trigger. Kind 0xF objects spawn the burst at
   g_mothership_shot_origin along the object's state direction and play sound 0x21; kinds 0x10 and
   0xC, once the timer threshold is reached and the blink mask is full, aim it at target_pos and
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


extern char *directed_shot_create_pal(char *, char *, float *);

extern unsigned char *flying_shot_create_child_pal(char *, char *, char *, int, float);


extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int, float, float, int, int, int, char *);

extern void mothership_turn_joints_pal(char *, float, float);

int mothership_fire_weapon_pal(Moby *boss, char *target_pos) {
    MothershipVars *state = boss->pvars;
    float shot_scale;
    float shot_vel[4];
    int kind = boss->state;

    if (kind != 0xF) {
        if (kind == 0x10 || kind == 0xC) {
            if (g_mothership_line_clear == 0)
                return 0;
        } else
            return 0;
    } else {
        if ((boss->state_time & 3) != 2)
            return 1;
        do {
            vec_scale_to_length((char *)shot_vel, g_mothership_aim_direction, state->aim_speed * PAL_SPEED(PER_SEC(1)));
            shot_scale = state->damage * 1.5f;
            directed_shot_create_pal(g_mothership_shot_origin, (char *)shot_vel, &shot_scale);
        } while (0);
        snd_start_in_slot(0x21, 0, 0);
        return 1;
    }
    if (!(g_mothership_aim_dot >= g_mothership_fire_threshold))
        return 1;
    mothership_turn_joints_pal(boss, 2.0f, 2.0f);
    if (boss->state == 0x10) {
        int blink_level = state->blink_level_336;
        if ((boss->state_time & ((1 << (9 - blink_level)) - 1)) != ((1 << (9 - blink_level)) - 1))
            return 1;
        FastVecSub((char *)shot_vel, target_pos, g_mothership_shot_origin);
        vec_scale_to_length((char *)shot_vel, (char *)shot_vel, state->push_speed * PAL_SPEED(PER_SEC(1)));
        flying_shot_create_child_pal(boss, (char *)shot_vel, g_mothership_shot_origin, 0, state->shot_damage);
        SpawnExplosion_pal(g_mothership_shot_origin, 0, 2, 3, 2, 2, 0xA, 0, 0.5f, 20.0f, 1, 1, 0, 0);
        snd_start_in_slot(0x1A, 0, 0);
    } else {
        int blink_level = state->blink_level_334;
        if ((boss->state_time & ((1 << (9 - blink_level)) - 1)) != ((1 << (9 - blink_level)) - 1))
            return 1;
        FastVecSub((char *)shot_vel, target_pos, g_mothership_aim_direction);
        vec_scale_to_length((char *)shot_vel, (char *)shot_vel, state->aim_speed * PAL_SPEED(PER_SEC(1)));
        directed_shot_create_pal(g_mothership_shot_origin, (char *)shot_vel, &state->damage);
        snd_start_in_slot(0x21, 0, 0);
    }
    return 1;
}
