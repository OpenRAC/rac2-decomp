#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/joba_flamethrower_robot.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaFlamethrowerRobotPalVars {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0x1E4];
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 pad_2C8[0xA];
    /* 0x2D2 */ s16 unk_2D2;
} JobaFlamethrowerRobotPalVars;

extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void anim_start_blended_pal(char *, int, int, int);
extern void moby_set_state(char *, int, int);
extern void func_PAL_002A0F68(char *);
extern void set_moby_color(char *, int, int, int);
extern int part_spawn_damage_debris_pal(char *, char *, char *);
extern int moby_spawn_linked(char *, int, float, float);
extern u16 *g_group_id_lists[];
extern u8 *g_moby_l11_table __attribute__((sda));

/* Resets the flamethrower robot to a fresh active state: health, speed limits, animation and
   state. */
void flamethrower_robot_init_pal(Moby *object, int mode, int active) {
    JobaFlamethrowerRobotVars *state = object->pvars;

    state->unk_2E = 1;
    state->unk_88 = 0;
    state->unk_2D2 = 1;
    state->health = state->unk_24;
    state->active = active;
    moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f,
                  0.0016755164f, 0.12566373f);
    if (object->next_seq != 2)
        anim_start_blended_pal(object, 2, 0, 0);
    object->unk_7F = 0;
    object->flags = (object->flags | MOBY_IS_TARGET) & ~(MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    object->collision = object->pclass->collision;
    if (state->active != 0) {
        moby_set_state(object, 4, 2);
        object->flags |= MOBY_OWN_MATRIX;
        anim_start_blended_pal(object, 2, 0, 0);
        func_PAL_002A0F68(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        moby_set_state(object, 3, 0);
        object->in_view = 1;
        object->flags &= ~(MOBY_HIDDEN | MOBY_OWN_MATRIX);
    }
    state->mode = mode;
    state->unk_6A = 0;
    state->unk_200 = 0;
    part_spawn_damage_debris_pal(object, state->thresholds, &state->health);
    if (state->unk_50 != 0) {
        state->unk_50 = 0;
        set_moby_color(object, state->unk_54, state->unk_55,
                      state->unk_56);
        state->unk_52 = 1;
    }
}


extern void vec_random_direction(void *a0, float f12, float f13);
extern void part_spawn_masked_debris_pal(char *a0, int a1, void *a2, float f12, float f13, float f14,
                        float f15, int a3);
extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int,
                         float, float, int, int, int, int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern void vec_random_direction(void *, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void part_spawn_masked_debris_pal(char *, int, void *, float, float, float, float, int);

/* Turns the flamethrower robot off and spawns the explosion and debris. */
void flamethrower_robot_deactivate_pal(Moby *object) {
    JobaFlamethrowerRobotPalVars *state = object->pvars;
    float direction[4];

    state->unk_2D2 = 0;
    state->unk_2C4 = 0;
    if (object->in_view != 0) {
        SpawnExplosion_pal(object->position, 0, 5, 5, 25, 20, 10, 1,
                     0.5f, 0.0f, 1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, object, 0xDF7);
        vec_random_direction(direction, 0.10000001f, 0.14000002f);
        FastVecAdd(direction, direction, state->unk_D0);
        part_spawn_masked_debris_pal(object, 0xFF0, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    anim_start_blended_pal(object, 0, 0, 3);
    func_PAL_002A0F68(object);
    moby_set_state(object, 1, 0);
    object->in_view = 0;
    object->collision = 0;
    object->flags = (object->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}

