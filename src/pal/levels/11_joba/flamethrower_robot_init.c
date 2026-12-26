#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/joba_flamethrower_robot.h"
#include "pvars/joba_turret_enemy.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaFlamethrowerRobotPalVars {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0x1E4];
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 pad_2C8[0xA];
    /* 0x2D2 */ s16 unk_2D2;
} JobaFlamethrowerRobotPalVars;

extern void anim_start_blended_pal(char *, int, int, int);
extern void func_PAL_002A0F68(char *);
extern int part_spawn_damage_debris_pal(char *, char *, char *);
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
    moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                  PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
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


extern void part_spawn_masked_debris_pal(char *a0, int a1, void *a2, float f12, float f13, float f14,
                        float f15, int a3);
extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int,
                         float, float, int, int, int, int);
extern void part_spawn_masked_debris_pal(char *, int, void *, float, float, float, float, int);

/* Turns the flamethrower robot off and spawns the explosion and debris. */
void flamethrower_robot_deactivate_pal(Moby *object) {
    JobaTurretEnemyVars *state = object->pvars;
    float direction[4];

    state->was_hit = 0;
    state->target = 0;
    if (object->in_view != 0) {
        SpawnExplosion_pal(object->position, 0, 5, 5, 25, 20, 10, 1,
                     0.5f, 0.0f, 1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, object, 0xDF7);
        vec_random_direction(direction, PAL_SPEED(PER_SEC(5)), PAL_SPEED(PER_SEC(7)));
        FastVecAdd(direction, direction, state->reaction.velocity);
        part_spawn_masked_debris_pal(object, 0xFF0, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    anim_start_blended_pal(object, 0, 0, 3);
    func_PAL_002A0F68(object);
    moby_set_state(object, 1, 0);
    object->in_view = 0;
    object->collision = 0;
    object->flags = (object->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}
