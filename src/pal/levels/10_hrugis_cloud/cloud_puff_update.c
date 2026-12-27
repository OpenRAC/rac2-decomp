#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/cloud_puff.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "globals/mission_state.h"

extern void cloud_puff_init(u8 *arg0);
extern void part_spawn_large_tail_trail(u8 *arg0);
extern void moby_handler_empty(void);

#define NOT_SDA __attribute__((section(".data")))

/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* Update step of the cloud object: the state byte at +0x20 picks the step (0 re-arms the
   object and queues its effect, 1 spawns it), and the object's own record in the shared
   table g_sound_state is then looked up before its effect of kind 0xF8D is created. */
void cloud_puff_update_pal(u8 *moby) {
    Moby *self = moby;
    CloudPuffVars *vars = self->pvars;
    u8 state_byte = self->state;
    VoicePoolRow *record;

    switch (state_byte) {
    case 0:
        self->update_dist = 0xFF;
        if (state_get_stored_pointer_value() == 0)
            return;
        cloud_puff_init(self);
        if (vars->is_active != 0)
            level_append_object(self, (s32)moby_handler_empty, 0, 0);
        break;
    case 1:
        moby_process_collision_hit(self, 0, 1, 1);
        part_spawn_large_tail_trail(self);
        break;
    }
    record = VOICE_ROW(vars->sound);
    if ((u8 *)record->voice.moby == self && record->voice.state != VOICE_FREE)
        return;
    vars->sound = snd_play_from_class_bank(0, 6, self, 0xF8D);
}
