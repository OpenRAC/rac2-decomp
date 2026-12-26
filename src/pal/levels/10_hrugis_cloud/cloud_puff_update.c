#include "common.h"
#include "pvars/cloud_puff.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern s32 func_003351C0(s32 mode);
extern s32 func_003737B8(s32 a, s32 b, u8 *c, s32 d);
extern u8 *func_0037B670(u8 *arg0);
extern s32 func_003062A0(u8 *a0);
extern s32 func_0037D390(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern s32 func_00335200(s32 a0, s32 a1);
extern void cloud_puff_init(u8 *arg0);
extern void part_spawn_large_tail_trail(u8 *arg0);
extern void *state_get_stored_pointer_value(void);
extern void moby_l00_update_empty_4(void);
extern void level_append_object(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 moby_process_collision_hit(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern s32 snd_play_from_class_bank(s32 index, s32 value, u8 *object, s32 kind);
extern s32 func_0037D6E0(u8 *a0);
extern u8 *g_unused_pointer_table[];
extern u8 *g_moby_pool_base;
extern u8 g_group_state_buffer[];
extern u8 g_effect_l10_record_table[];
extern u8 g_mission_state[];
extern SoundVoices g_sound_state;
extern s32 g_unused_sda_word_a __attribute__((sda));
extern s32 g_unused_sda_word_b __attribute__((sda));

/* Update step of the cloud object: the state byte at +0x20 picks the step (0 re-arms the
   object and queues its effect, 1 spawns it), and the object's own record in the shared
   table D_00188660 is then looked up before its effect of kind 0xF8D is created. */
extern void moby_handler_empty(void);
void cloud_puff_update_pal(u8 *moby) {
    Moby *self = moby;
    CloudPuffVars *vars = self->pvars;
    u8 state = self->state;
    VoicePoolRow *sound;

    switch (state) {
    case 0:
        self->update_dist = 0xFF;
        if (state_get_stored_pointer_value() == 0)
            return;
        cloud_puff_init(self);
        if (vars->unk_264 != 0)
            level_append_object(self, (s32)moby_handler_empty, 0, 0);
        break;
    case 1:
        moby_process_collision_hit(self, 0, 1, 1);
        part_spawn_large_tail_trail(self);
        break;
    }
    sound = VOICE_ROW(vars->sound);
    if ((u8 *)sound->voice.moby == self && sound->voice.state != VOICE_FREE)
        return;
    vars->sound = snd_play_from_class_bank(0, 6, self, 0xF8D);
}
