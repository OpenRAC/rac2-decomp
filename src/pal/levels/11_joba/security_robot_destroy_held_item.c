#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SecurityRobotPalVars {
    /* 0x00 */ u8 pad_00[0x354];
    /* 0x354 */ void *unk_354;
} SecurityRobotPalVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SecurityRobot3Vars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x21];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 pad_57[0x13];
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x1D];
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 pad_8A[0x166];
    /* 0x1F0 */ f32 thresholds[4];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 pad_204[0x150];
    /* 0x354 */ void *unk_354;
    /* 0x358 */ u8 pad_358[0xE];
    /* 0x366 */ s16 unk_366;
    /* 0x368 */ u8 pad_368[0x4];
    /* 0x36C */ s16 mode;
    /* 0x36E */ s16 active;
} SecurityRobot3Vars;

typedef int TI128 __attribute__((mode(TI)));
extern void vec_random_direction(char *, float, float);
extern void FastVecAdd(void *, void *, void *);
extern char *part_spawn_flying_fragment_pal(char *, int, char *, char *, int, int, float *, void *, void *, float);
extern void DeleteMoby(char *);
extern char g_zero_l02_vector[] __attribute__((sda));

/* Drops the item the robot holds: spawns a debris effect at it (when visible), marks it spawned
   and clears the held-item pointer (PAL copy of security_robot_destroy_held_item). */
void security_robot_destroy_held_item_pal(Moby *self, TI128 *pos) {
    SecurityRobotPalVars *state = self->pvars;
    float copy[4];
    float vec[4];

    *(TI128 *)copy = *pos;
    if (self->in_view != 0) {
        vec_random_direction((char *)vec, 0.120000005f, 0.20000002f);
        FastVecAdd(vec, vec, g_zero_l02_vector);
        part_spawn_flying_fragment_pal(self, 0x9D8, ((char *)state->unk_354) + 0x10, ((char *)state->unk_354) + 0xF0,
                    0, 0, vec, g_zero_l02_vector, g_zero_l02_vector, 0.004f);
    }
    DeleteMoby(state->unk_354);
    state->unk_354 = 0;
}


extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void anim_start_blended_pal(char *, int, int, int);
extern void moby_set_state(char *, int, int);
extern void func_PAL_002A0F68(char *);
extern void set_moby_color(char *, int, int, int);
extern int part_spawn_damage_debris_pal(char *, char *, char *);
extern int moby_spawn_linked(char *, int, float, float);
extern void get_moby_color(char *, int *, int *, int *);
extern u16 *g_group_id_lists[];
extern u8 *g_moby_l11_table __attribute__((sda));

/* func_L11_00449330 is in L11_00449330.c: PAL's level 11 has other code at its place,
   so the calls to it from this unit go through its symbol. */

/* Resets the security robot to a fresh active state: health, speed limits, animation and
   state, its held item and debris colours (PAL copy of security_robot_init). */
void security_robot_init_pal(Moby *object, int mode, int active) {
    SecurityRobot3Vars *state = object->pvars;
    int colors[4];
    int green, blue;

    state->unk_88 = 0;
    state->unk_366 = 0;
    state->health = state->unk_24;
    state->active = active;
    moby_set_controller_speed_limits(object, 0.008f, 0.124000005f,
                  0.005026549f, 0.5026549f);
    state->unk_6A = 0;
    state->unk_2E = 1;
    object->unk_7F = 0;
    object->flags = (object->flags | MOBY_IS_TARGET) & ~(MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    object->collision = object->pclass->collision;
    if (state->active != 0) {
        moby_set_state(object, 4, 2);
        object->flags |= MOBY_OWN_MATRIX;
        anim_start_blended_pal(object, 0, 0, 0);
        func_PAL_002A0F68(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        if (object->next_seq != 0)
            anim_start_blended_pal(object, 0, 0, 8);
        moby_set_state(object, 3, 1);
        object->in_view = 1;
        object->flags &= ~(MOBY_HIDDEN | MOBY_OWN_MATRIX);
    }
    security_robot_spawn_held_item(object);
    state->mode = mode;
    state->unk_200 = 0;
    part_spawn_damage_debris_pal(object, state->thresholds, &state->health);
    if (state->unk_50 != 0) {
        state->unk_50 = 0;
        set_moby_color(object, state->unk_54, state->unk_55,
                      state->unk_56);
        state->unk_52 = 1;
    }
    if (state->unk_354 != 0) {
        get_moby_color(object, &colors[0], &colors[1], &colors[2]);
        green = colors[1];
        blue = colors[2];
        set_moby_color(state->unk_354, colors[0], green, blue);
    }
}

