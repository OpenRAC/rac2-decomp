#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"

#include "pvars/security_robot.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "pal_frames.h"
#include "structs/moby_blocks.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SecurityRobot3Vars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ HitReaction reaction;
    /* 0x100 */ u8 pad_100[0xF0];
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x144];
    /* 0x354 */ void *unk_354;
    /* 0x358 */ u8 pad_358[0xE];
    /* 0x366 */ s16 unk_366;
    /* 0x368 */ u8 pad_368[0x4];
    /* 0x36C */ s16 mode;
    /* 0x36E */ s16 active;
} SecurityRobot3Vars;

extern char *part_spawn_flying_fragment_pal(char *, int, char *, char *, int, int, float *, void *, void *, float);
extern Vec4 g_zero_vector_l02 __attribute__((sda));

/* Drops the item the robot holds: spawns a debris effect at it (when visible), marks it spawned
   and clears the held-item pointer (PAL copy of security_robot_destroy_held_item). */
void security_robot_destroy_held_item_pal(Moby *self, VecQuad *pos) {
    SecurityRobotVars *state = self->pvars;
    float copy[4];
    float vec[4];

    *(VecQuad *)copy = *pos;
    if (self->in_view != 0) {
        vec_random_direction(vec, 0.120000005f, PAL_SPEED(PER_SEC(10)));
        FastVecAdd(vec, vec, &g_zero_vector_l02);
        part_spawn_flying_fragment_pal(self, 0x9D8, state->child->position, state->child->rot,
                    0, 0, vec, &g_zero_vector_l02, &g_zero_vector_l02, 0.004f);
    }
    DeleteMoby(state->child);
    state->child = 0;
}

extern void anim_start_blended_pal(char *, int, int, int);
extern void func_PAL_002A0F68(char *);
extern int part_spawn_damage_debris_pal(char *, char *, char *);

/* security_robot_destroy_held_item is in security_robot_destroy_held_item.c: PAL's level 11 has other code at its place,
   so the calls to it from this unit go through its symbol. */

/* Resets the security robot to a fresh active state: health, speed limits, animation and
   state, its held item and debris colours (PAL copy of security_robot_init). */
void security_robot_init_pal(Moby *object, int mode, int active) {
    SecurityRobot3Vars *state = object->pvars;
    int colors[4];
    int green, blue;

    state->reaction.flags = 0;
    state->unk_366 = 0;
    state->info.health = state->info.max_health;
    state->active = active;
    moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(20)), 0.124000005f,
                  PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
    state->reaction.phase = 0;
    state->info.morph = 1;
    object->death_count = 0;
    object->flags = (object->flags | 0x1000) & 0xFFB9;
    object->collision = object->pclass->collision;
    if (state->active != 0) {
        moby_set_state(object, 4, SECURITY_ROBOT_WANDERS);
        object->flags |= MOBY_OWN_MATRIX;
        anim_start_blended_pal(object, 0, 0, 0);
        func_PAL_002A0F68(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        if (object->next_seq != 0)
            anim_start_blended_pal(object, 0, 0, PAL_FRAMES(10));
        moby_set_state(object, SECURITY_ROBOT_STANDS, 1);
        object->in_view = 1;
        object->flags &= ~(MOBY_HIDDEN | MOBY_OWN_MATRIX);
    }
    security_robot_spawn_held_item(object);
    state->mode = mode;
    state->aim.moby = 0;
    part_spawn_damage_debris_pal(object, state->aim.position, &state->info.health);
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(object, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                      state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
    if (state->unk_354 != 0) {
        get_moby_color(object, colors, &colors[1], &colors[2]);
        green = colors[1];
        blue = colors[2];
        set_moby_color(state->unk_354, colors[0], green, blue);
    }
}
