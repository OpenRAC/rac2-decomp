#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/audio.h"


typedef struct {
    u8 pad[0x274];
    f32 f274;
    f32 f278;
    f32 f27C;
    s32 i280;
} HeroStateView;

extern HeroStateView g_camera_l16_state;


/* transition_arm_shared: 76 bytes against retail's 88 - the divisions and the stores
   are now in retail's order, but retail's pair of `nop`s before each `div.s` is
   missing.  Deposited in nonmatching/levels/func_L16_002D2D10.c. */
/* math_clamp_speed_to_braking_limit is in the sibling file math_clamp_speed_to_braking_limit.c: it needs the -g profile, whose
   line labels let the assembler reproduce the padding before its division. */

/* runs the readiness helper once when the handle is in state 1 with flag 2 set */
/* Restarts the object's animation once it is in state 1 and its ready flag is set. */
void moby_restart_anim_when_ready(Moby *object) {
    if (object->next_seq == 1 && (object->anim_flags & 2) != 0) {
        anim_start_blended(object, 0, 0, 1);
    }
}


/* hero_pull_and_hurt_on_contact: 368 bytes against retail's 364; the prologue, the frame layout
   and every branch target from +0x44 on are retail's, but the byte test comes out
   as the annulling `bnel` (which repeats the pointer load) instead of retail's plain
   `bnez`, and the pointer and the base land in $s0/$s2 instead of $s2/$s1.
   Deposited in nonmatching/levels/func_L16_003D6D00.c. */


extern void part_spawn_random_bursts_outside_box(char *);

extern void EmitParticlesOutsideCentralBox(char *);


/* Tears the resident down (state 0) or starts it once the readiness test passes
   (state 1), chosen by the record's own state byte. */
/* Shuts the object down in state 0, or fires off its effects once it is ready in state 1. */
void spawner_l16_update(char *object) {
    Moby *self = object;

    switch (self->state) {
    case 0:
        self->draw_dist = 0x200;
        self->flags |= MOBY_TAKES_HITS;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (moby_get_hit(self, 0x80000, 0) != 0) {
            part_spawn_random_bursts_outside_box(self);
            EmitParticlesOutsideCentralBox(self);
            PlayMobySound(0, 0, self);
            DeleteMoby(self);
        }
        break;
    }
}

/* part_spawn_random_bursts_outside_box is in part_spawn_random_bursts_outside_box.c; its division needs -g. */
