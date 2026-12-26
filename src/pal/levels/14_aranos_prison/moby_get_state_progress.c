/* moby_get_state_progress_pal, the PAL copy of moby_get_state_progress: the same C, where scale *(int *)(v + 0x78); scale *(int *)(v + 0x70). */
#include "common.h"
#include "pal_frames.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosMobyGetVars {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 pad_74[0x4];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
} AranosMobyGetVars;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern CollisionHit g_projectile_l14_collision;
extern WeaponRow g_weapon_l14_table[];


extern MobList g_l14_mob_list;
/* Walks the level's list of mobs like level_update_moby_list_effects; when the game state is 0xE and the
   list's word at +0x30 is zero it then runs two more calls, the second with the list's word at +0x194. */


extern void entity_apply_corrected_pos(char *e, void *v);

extern unsigned short *g_group_entity_lists[];

extern unsigned char *g_moby_l14_pool __attribute__((sda));

extern int g_group_link_limit __attribute__((sda));

/* The twin of lift_clamp_group_riders for the group word at +0x64: the same pass over the entities
   of the owner's group (not the states 0xFE and 0xFD, not the class 0xA59, accepted by
   entity_is_flag_set), with the box centred at -2.0 on the first axis: beyond 0.8 of it the
   offset is pulled back to -1.5 or -2.5, beyond 0.8 on the second axis to +-0.5, and the entity
   is handed the corrected world position (entity_apply_corrected_pos). */
/* A lift that travels between its start height (0x68) and its target (0x64): state 0 sets it
   up, state 1 waits for the hero (or a trigger) and starts it with its travel sound, states 2
   and 3 ease it up and down and stop the sound on arrival. Riders follow its movement. */
/* swinging_glow_update is in its -g8 unit. */


extern void entity_apply_corrected_pos(char *e, void *v);

extern unsigned short *g_group_entity_lists[];

extern unsigned char *g_moby_l14_pool __attribute__((sda));

extern int g_group_link_limit __attribute__((sda));

/* For every entity of the owner's group (state word 0x68), other than the two states 0xFE and
   0xFD, that entity_is_flag_set accepts: takes its offset from the owner in the owner's frame;
   when that is beyond 1.0 on the first axis or 1.5 on the second it is pulled back to +-0.5 or
   +-1.25, and the entity is handed the corrected world position (entity_apply_corrected_pos). */
/* UpdatePrisonEnergyField is in its -g8 unit. */

/* Returns how far the energy field has faded in, from 0 (off) to 1 (on), by its state and timer. (PAL: 50 Hz timings) */
float moby_get_state_progress_pal(Moby *moby) {
    AranosMobyGetVars *vars = moby->pvars;
    unsigned int state = moby->state;

    if (state == 4) {
        return (float)vars->unk_7C / (float)(PAL_FRAMES(vars->unk_78));
    }
    if (state == 2) {
        return 1.0f - (float)vars->unk_7C / (float)(PAL_FRAMES(vars->unk_70));
    }
    if (state == 1) {
        return 0.0f;
    }
    return 1.0f;
}

/* The object steers a group of entities: by its state byte it either leaves the group
   (state 0), asks whether the group is free and hands itself over if it is (state 1) or
   turns (state 2).  In the turning state it takes an entry from the ring of the group's own
   entries (g_sound_state, 0x70 bytes each) - a new one when the entry it holds is not its
   own or is free - and turns half a degree; at the end it releases the entry it holds
   when the entry is its own and in use, and forgets it either way. */
extern void AdvanceRingState(char *self);
extern void moby_clear_linked_flag(char *self);
extern void moby_send_colors_to_linked(char *self);
extern void moby_set_child_fade_colors(char *self);

/* The key state of an object that steers a group (+0x14 the current key, +0x16 the key index,
   +0x34 the key word). The last walk stores through this struct: cc1 then knows the store does
   not touch the two level globals (a store through a cast pointer might), so loop.c moves their
   loads and the constants out of the loop. That walk is spelled like the other two, with the
   second `p != 0`: its test is too long for the first jump pass to copy in front of the loop,
   and after loop.c has hoisted the invariants it is short enough for the second pass, which
   copies it (retail's entry test ahead of the loop, the hoisted values before it). A cast store
   instead leaves nothing to hoist and the walk stays in the `b test` form. */
/* Steps the object by its state byte: 0 copies the six halfwords at +0x40 of its state into the
   state of every class-0xB19 entity of its group and calls moby_store_pos_lookup_links; 1 and 2 test
   flag_set_first_pending and call their handlers (the cases are in retail's block order, 0, 2, 1). Then,
   while the key word (+0x34) is set: when FastDecTimer has run down the key counter (+0x14)
   the current key is reloaded from the key word and the key index of every class-0xB19 entity
   of the group is cleared; finally the current key is copied into each of them. Two pointers:
   the third walk has its own (one shared variable gives the other loops different registers). */
void AdvanceRingState(char *object);

void moby_clear_linked_flag(char *arg0);

void moby_send_colors_to_linked(char *arg0);

void moby_set_child_fade_colors(char *self);

/* Resets the record: the four axis pairs, the flags and the packed word. */
