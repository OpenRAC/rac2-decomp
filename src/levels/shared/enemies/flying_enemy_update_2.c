#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlyingEnemyVars {
    /* 0x00 */ u8 pad_00[0x260];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 pad_268[0x4];
    /* 0x26C */ s32 handle;
} FlyingEnemyVars;

/* Level 10 handler: two attack modes, live-target choice and the sound handle.
   Sound entries are 0x70 apart from D_00188660; the motion block is a struct view. */

extern SoundVoices g_sound_state;
extern u8 *g_moby_base_table __attribute__((sda));
extern u8 *g_flying_enemy_targets[];
extern char ref_L10_00418D88_00[];
extern char *moby_get_motion_data(u8 *);
extern void *state_get_stored_pointer_value(void);
extern void flying_object_restore_state(u8 *);
extern void level_append_object(int, int, int, int);
extern void moby_update_movement_state(u8 *);
extern int moby_process_collision_hit(u8 *, int, int, int);
extern void snd_stop_voice(s32);
extern int PlayMobySound(int, int, char *);
extern void moby_check_player_in_view_and_range(u8 *, int, float);
extern void lightning_object_update_state(void *);
extern int moby_can_take_next_step(char *);
extern void moby_start_movement_state(char *);
extern int fast_dec_word_timer(void *);
extern void part_l10_spawn_tail_trail_marks(u8 *);
extern int coll_process_hit(void *, int, void *, int, float);
extern int snd_play_from_class_bank(int, int, char *, int);

typedef struct { char pad0[0x104]; int f104; int f108; int pad10c; int f110; int pad114[2]; int f11C; u8 *f120; } Motion;

/* Updates the two attack modes, chooses a live target and maintains its sound. */
/* Update for moby class 3987, a flying enemy. It attacks, picks a live target and keeps its sound going. */
void flying_l10_enemy_update(Moby *self) {
    FlyingEnemyVars *state = self->pvars;
    Motion *motion = (Motion *)moby_get_motion_data(self);
    Motion *otherMotion;
    Moby *target;
    u8 *current;
    int handle, i, count;
    switch (self->state) {
    case 0:
        self->update_dist = 255;
        if (!state_get_stored_pointer_value()) return;
        flying_object_restore_state(self);
        if (state->unk_264)
            level_append_object((int)self, (int)ref_L10_00418D88_00, 0, 0);
        break;
    case 1:
        self->scale = 0.019999999552965164f;
        moby_update_movement_state(self);
        if (moby_process_collision_hit(self, 0, 0, 0)) {
            handle = state->handle;
            if (handle != -1) {
                VoicePoolRow *e = VOICE_ROW(handle);
                if ((u8 *)e->voice.moby == self && e->voice.state) snd_stop_voice(handle);
            }
            state->handle = -1;
            PlayMobySound(1, 0, (char *)self);
        }
        if (motion->f110) {
            moby_check_player_in_view_and_range(self, 0, 176.0f);
            if (state->unk_260 != -1) {
                motion->f11C = 1;
                motion->f120 = g_moby_base_table + (state->unk_260 << 8);
            }
            if (motion->f108 && motion->f104) lightning_object_update_state(self);
            if (moby_can_take_next_step((char *)self)) moby_start_movement_state((char *)self);
            fast_dec_word_timer((char *)state + 0x268);
            part_l10_spawn_tail_trail_marks(self);
        }
        break;
    case 2:
        self->scale = 0.07999999821186066f;
        moby_update_movement_state(self);
        moby_process_collision_hit(self, 0, 0, 0);
        if (!motion->f110) break;
        moby_check_player_in_view_and_range(self, 0, 176.0f);
        current = motion->f120;
        if (current) {
            otherMotion = (Motion *)moby_get_motion_data(current);
            if (!otherMotion->f110) motion->f120 = 0;
        }
        if (!current || !motion->f120) {
            count = coll_process_hit(self->position, 0, self, 0, 80.0f);
            for (i = 0; i < count; i++) {
                target = g_flying_enemy_targets[i];
                if (target->oclass == 0xCBE /* moby class 3262 */) {
                    otherMotion = (Motion *)moby_get_motion_data(target);
                    if (otherMotion->f110) {
                        motion->f120 = target;
                        motion->f11C = 0;
                        break;
                    }
                }
            }
        }
        if (motion->f104) lightning_object_update_state(self);
        if (moby_can_take_next_step((char *)self)) moby_start_movement_state((char *)self);
        fast_dec_word_timer((char *)state + 0x268);
        part_l10_spawn_tail_trail_marks(self);
        break;
    }
    {
    VoicePoolRow *e = VOICE_ROW(state->handle);
    if ((u8 *)e->voice.moby != self || !e->voice.state)
        state->handle = snd_play_from_class_bank(3, 6, (char *)self, 0xF93);
    }
}
