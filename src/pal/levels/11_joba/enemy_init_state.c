#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"

#include "structs/moby.h"
#include "structs/moby_blocks.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaEnemyInitVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ HitReaction reaction;
    /* 0x100 */ u8 pad_100[0x182];
    /* 0x282 */ s16 unk_282;
    /* 0x284 */ s16 mode;
    /* 0x286 */ s16 active;
} JobaEnemyInitVars;

extern void anim_start_blended_pal(void *, int, int, int);
extern void func_PAL_002A0F68(char *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void func_PAL_002A0F68(char *);

/* Sets up an enemy when it appears: clears its lock, picks its look (active or resting) and starts
   its animation (PAL: 50 Hz speed limits). */
void enemy_init_state_pal(Moby *object, int mode, int active) {
    JobaEnemyInitVars *state = object->pvars;
    unsigned short flags;
    MobyClass *definition;
    int cache;

    state->unk_282 = 0;
    state->reaction.flags = 0;
    state->info.health = state->info.max_health;
    state->active = active;
    moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                  PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(720))));
    flags = object->flags;
    definition = object->pclass;
    cache = definition->collision;
    object->flags = (flags | 0x1000) & 0xFFB9;
    object->collision = cache;
    object->death_count = 0;
    if (state->active != 0) {
        moby_set_state(object, 7, 3);
        object->flags |= MOBY_OWN_MATRIX;
        anim_start_blended_pal(object, 1, 0, 0);
        func_PAL_002A0F68(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        moby_set_state(object, 3, 0);
        object->in_view = 1;
        object->flags &= ~(MOBY_HIDDEN | MOBY_OWN_MATRIX);
    }
    state->info.morph = 1;
    state->mode = mode;
    state->reaction.phase = 0;
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(object, state->reaction.fade.normal[0],
                      state->reaction.fade.normal[1], state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
}
