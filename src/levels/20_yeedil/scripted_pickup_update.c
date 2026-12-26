#include "common.h"
#include "structs/checkpoint.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/camera.h"
#include "pvars/scripted_pickup.h"

extern CheckpointState g_level_l20_checkpoint;

/* scripted_pickup_update: a scripted moby's three states. Its unit is -G8, so the global
   loads are single macro instructions (absolute for g_group_l20_member_table, $gp for the
   g_current_map_index read the assembler finds in a delay slot), and -g (retail has the two
   nops -g leaves before the div.s). */

extern void group_raise_from_saved_heights(void *);
extern void group_lower_save_heights(void *);

extern char *g_group_l20_member_table;
extern u8 g_moby_nibble_table[] NOT_SDA;
extern s32 g_current_map_index[] __attribute__((sda));

typedef struct {
    s32 group, timer;
    f32 inverseDuration;
    s32 target, parameter;
    u8 expectedState, flag15, exitVehicle, flag17;
} ScriptState;

/* Updates moby class 1352: a scripted pickup. It waits for a linked moby to reach a state, records it in the save data, plays a sound, and finishes after two seconds. */
void scripted_pickup_update(Moby *self) {
    ScriptedPickupVars *state = self->pvars;

    switch (self->state) {
    case 0: {
        u16 uid;
        int bits;

        if (state->target < 0 || state->group < 0 || state->parameter < 0) {
            DeleteMoby(self);
            break;
        }
        uid = (u16)self->uid;
        if (g_level_l20_checkpoint.mobys.gone[(s16)uid]) {
            self->state = 3;
            break;
        }
        bits = g_moby_nibble_table[((s16)uid >> 1) + (g_current_map_index[0] << 10)];
        if ((uid & 1) ? (bits >> 4) & 7 : bits & 7) {
            self->state = 3;
            break;
        }
        self->state = 1;
        group_lower_save_heights(self);
        break;
    }
    case 1: {
        u16 uid;

        if (*(u8 *)((state->target << 8) + (s32)g_group_l20_member_table + 0x20) == state->expected_state) {
            uid = (u16)self->uid;
        } else {
            if (!state->unk_15 || !flag_is_third_pending_set(self))
                break;
            uid = (u16)self->uid;
        }
        if (uid & 1) {
            u8 *entry = g_moby_nibble_table + (((s16)uid >> 1) + (g_current_map_index[0] << 10));

            if (((*entry >> 4) & 7) != 7)
                *entry += 0x10;
        } else {
            u8 *entry = g_moby_nibble_table + (((s16)uid >> 1) + (g_current_map_index[0] << 10));

            if ((*entry & 7) != 7)
                ++*entry;
        }
        if (state->unk_17)
            moby_mark_table_entry_flagged(self->mission);
        self->state = 2;
        state->frames = 120;
        {
            float duration = IntToFloat(120);
            state->step = 1.0f / duration;
        }
        cam_lock_entry(state->parameter);
        break;
    }
    case 2:
        fast_dec_word_timer(&state->frames);
        group_raise_from_saved_heights(self);
        if (state->frames == 0) {
            Hero *hero = &g_hero;

            if (hero->state.current == HERO_STATE_STAND_STILL)
                break;
            if (state->exit_vehicle)
                hero_exit_vehicle_mode(0);
            if (state->unk_17)
                level_capture_checkpoint_state(&hero->motion, hero->motion.rot);
            self->state = 3;
        }
        break;
    }
}
