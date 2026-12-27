#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/smasher_robot.h"
#include "structs/moby_blocks.h"

typedef struct JobaSmasherRobotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ HitReaction reaction;
    /* 0x100 */ u8 pad_100[0xF0];
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x2BA];
    /* 0x4CA */ s16 unk_4CA;
    /* 0x4CC */ u8 pad_4CC[0x4];
    /* 0x4D0 */ s16 mode;
    /* 0x4D2 */ s16 active;
} JobaSmasherRobotVars;

/* The private data of the object, as far as this file uses it. */

extern void anim_start_blended_pal(char *, int, int, int);
extern void func_PAL_002A0F68(char *);
extern int part_spawn_damage_debris_pal(char *, char *, char *);

/*W23E*/

/* Resets the smasher robot to a fresh active state: health, speed limits, animation and
   child parts. */
void smasher_robot_init_pal(Moby *object, int mode, int active) {
    JobaSmasherRobotVars *state = object->pvars;
    char **slot;
    char *collision, *health;
    int i;

    state->unk_4CA = 0;
    state->reaction.flags = 0;
    state->info.morph = 1;
    state->info.health = state->info.max_health;
    state->active = active;
    moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                  PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
    object->death_count = 0;
    object->flags = (object->flags | 0x1000) & 0xFFB9;
    object->collision = object->pclass->collision;
    if (state->active != 0) {
        moby_set_state(object, 4, 2);
        object->flags |= MOBY_OWN_MATRIX;
        anim_start_blended_pal(object, 2, 0, 0);
        func_PAL_002A0F68(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        moby_set_state(object, SMASHER_STANDS, 0);
        object->in_view = 1;
        object->flags &= ~(MOBY_HIDDEN | MOBY_OWN_MATRIX);
    }
    state->reaction.phase = 0;
    collision = (char *)state + 0x1F0;
    health = &state->info.health;
    for (i = 0; i < 2; i++) {
        slot = (char **)((char *)state + 0x4A0 + i * 4);
        if (*slot != 0) {
            *(u16 *)(*slot + 0x34) &= 0xFFFE;
            *(u8 *)(*slot + 0x31) = 1;
            *(int *)(*slot + 0x98) = ((Moby *)*slot)->pclass->collision;
        }
    }
    state->mode = mode;
    state->aim.moby = 0;
    part_spawn_damage_debris_pal(object, collision, health);
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(object, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                      state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
}

extern void arena_add_waiting_fighter(Moby *a0, int a1);
extern void part_spawn_masked_debris_pal(char *a0, int a1, void *a2, float f12, float f13, float f14,
                        float f15, int a3);
extern void arena_add_waiting_fighter(Moby *, int);
extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int,
                         float, float, int, int, int, int);
extern void part_spawn_masked_debris_pal(char *, int, void *, float, float, float, float, int);

/* Turns the smasher robot off: drops its children and spawns the explosion and debris. */
void smasher_robot_deactivate_pal(Moby *object) {
    SmasherRobotVars *state = object->pvars;
    float direction[4];
    char **slot;
    int i;

    if (state->alert_kind == 1)
        arena_add_waiting_fighter(object->parent, MOBY_CLASS_SMASHER_ROBOT);
    state->alert_kind = 0;
    state->target_moby = 0;
    if (object->in_view != 0) {
        SpawnExplosion_pal(object->position, 0, 0x1E, 5, 5, 5, 0x2D, 1,
                     0.5f, 0.0f, 1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, object, 0xDF7);
        vec_random_direction(direction, PAL_SPEED(PER_SEC(2)), PAL_SPEED(PER_SEC(5)));
        FastVecAdd(direction, direction, state->reaction.velocity);
        part_spawn_masked_debris_pal(object, 0x7F0, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    slot = (char **)state->child_parts;
    for (i = 1; i >= 0; i--) {
        if (*slot != 0) {
            *(u16 *)(*slot + 0x34) |= 1;
            *(u8 *)(*slot + 0x31) = 0;
            *(int *)(*slot + 0x98) = 0;
        }
        slot++;
    }
    anim_start_blended_pal(object, 0, 0, 3);
    func_PAL_002A0F68(object);
    moby_set_state(object, 1, 0);
    object->in_view = 0;
    object->collision = 0;
    object->flags = (object->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}
