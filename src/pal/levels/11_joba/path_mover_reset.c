#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"

#include "structs/moby.h"
#include "structs/moby_blocks.h"

typedef struct PathMoverVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ HitReaction reaction;
    /* 0x100 */ u8 pad_100[0xF0];
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x46];
    /* 0x256 */ u16 unk_256;
    /* 0x258 */ u16 mode;
} PathMoverVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PathMoverResetVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ HitReaction reaction;
    /* 0x100 */ u8 pad_100[0xF0];
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x46];
    /* 0x256 */ u16 unk_256;
    /* 0x258 */ u16 path_index;
} PathMoverResetVars;

extern s32 part_spawn_damage_debris_pal(char *, char *, char *);

/* The actor_revive reset for the level-11 mover: the same turn rates, its own state
   layout, and the path follower (part_spawn_damage_debris_pal) restarted in place of the two child
   slots. */
void path_mover_reset_pal(Moby *moby, int mode) {
    PathMoverVars *state = moby->pvars;

    state->info.health = (float)state->info.max_health;
    state->unk_256 = 0;
    state->reaction.flags = 0;
    moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                  PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
    moby_set_state(moby, 3, 0);
    moby->collision = moby->pclass->collision;
    state->reaction.phase = 0;
    state->info.morph = 1;
    moby->in_view = 1;
    moby->death_count = 0;
    moby->flags = (moby->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    state->mode = mode;
    state->aim.moby = 0;
    part_spawn_damage_debris_pal(moby, state->aim.position, &state->info.health);
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(moby, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                      state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
}
