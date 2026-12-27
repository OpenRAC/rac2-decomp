#include "common.h"
#include "kill_counts.h"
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

extern CheckpointState g_level_checkpoint_l20;

/* scripted_pickup_update: a scripted moby's three states. Its unit is -G8, so the global
   loads are single macro instructions (absolute for g_moby_pool_start_l20, $gp for the
   g_current_map_index read the assembler finds in a delay slot), and -g (retail has the two
   nops -g leaves before the div.s). */

extern void group_raise_from_saved_heights(void *);
extern void group_lower_save_heights(void *);

extern Moby *g_moby_pool_start_l20;
extern u8 g_moby_kill_counts[] NOT_SDA;
extern s32 g_current_map_index[] __attribute__((sda));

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
        if (g_level_checkpoint_l20.mobys.gone[(s16)uid]) {
            self->state = 3;
            break;
        }
        bits = KILL_COUNT_BYTE_ON(g_current_map_index[0], uid);
        if KILL_COUNT_IN(bits, uid) {
            self->state = 3;
            break;
        }
        self->state = 1;
        group_lower_save_heights(self);
        break;
    }
    case 1: {
        u16 uid;

        if (g_moby_pool_start_l20[state->target].state == state->expected_state) {
            uid = (u16)self->uid;
        } else {
            if (!state->unk_15 || !moby_is_switched_on(self))
                break;
            uid = (u16)self->uid;
        }
        if (uid & 1) {
            u8 *entry = &KILL_COUNT_BYTE_ON(g_current_map_index[0], uid);

            if (((*entry >> 4) & 7) != 7)
                *entry += 0x10;
        } else {
            u8 *entry = &KILL_COUNT_BYTE_ON(g_current_map_index[0], uid);

            if ((*entry & 7) != 7)
                ++*entry;
        }
        if (state->unk_17)
            mission_set_done(self->mission);
        self->state = 2;
        state->frames = 120;
        {
            float duration = IntToFloat(120);
            state->step = 1.0f / duration;
        }
        cam_start_path(state->parameter);
        break;
    }
    case 2:
        fast_dec_word_timer(&state->frames);
        group_raise_from_saved_heights(self);
        if (state->frames == 0) {

            if (g_hero.state.current == HERO_STATE_STAND_STILL)
                break;
            if (state->exit_vehicle)
                hero_exit_vehicle_mode(0);
            if (state->unk_17)
                level_capture_checkpoint_state(&g_hero.motion, g_hero.motion.rot);
            self->state = 3;
        }
        break;
    }
}
