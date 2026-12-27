#include "common.h"
#include "moby_classes.h"
#include "pvars/flying_enemy3987.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "structs/flight_motion.h"

/* Level 10 handler: two attack modes, live-target choice and the sound handle.
   Sound entries are 0x70 apart from g_sound_state; the motion block is a struct view. */

extern Moby *g_moby_pool_start_l10 __attribute__((sda));
extern u8 *g_nearby_mobys_l10[];
extern char ref_L10_00418D88_00[];
extern void flying_object_restore_state(u8 *);
extern void lightning_object_update_state(void *);
extern void part_l10_spawn_tail_trail_marks(u8 *);
extern int coll_process_hit(void *, float, int, void *, int);

/* Updates the two attack modes, chooses a live target and maintains its sound. */
/* Update for moby class 3987, a flying enemy. It attacks, picks a live target and keeps its sound going. */
void flying_l10_enemy_update(Moby *self) {
    FlyingEnemy3987Vars *state = self->pvars;
    FlightMotion *motion = moby_get_motion_data(self);
    FlightMotion *otherMotion;
    Moby *target;
    Moby *current;
    int handle, i, count;
    switch (self->state) {
    case 0:
        self->update_dist = 255;
        if (!state_get_stored_pointer_value()) return;
        flying_object_restore_state(self);
        if (state->is_leaving)
            level_append_object((int)self, (int)ref_L10_00418D88_00, 0, 0);
        break;
    case 1:
        self->scale = 0.02f;
        moby_update_movement_state(self);
        if (moby_process_collision_hit(self, 0, 0, 0)) {
            handle = state->handle;
            if (handle != -1) {
                VoicePoolRow *e = VOICE_ROW(handle);
                if ((u8 *)e->voice.moby == self && e->voice.state) snd_stop_voice(handle);
            }
            state->handle = -1;
            PlayMobySound(1, 0, self);
        }
        if (motion->is_active) {
            moby_check_player_in_view_and_range(self, 0, 176.0f);
            if (state->linked_moby != -1) {
                motion->wants_side_offset = 1;
                motion->target = &g_moby_pool_start_l10[state->linked_moby];
            }
            if (motion->is_on_screen && motion->sees_target) lightning_object_update_state(self);
            if (moby_can_take_next_step(self)) moby_start_movement_state(self);
            fast_dec_word_timer(&state->delay);
            part_l10_spawn_tail_trail_marks(self);
        }
        break;
    case 2:
        self->scale = 0.08f;
        moby_update_movement_state(self);
        moby_process_collision_hit(self, 0, 0, 0);
        if (!motion->is_active) break;
        moby_check_player_in_view_and_range(self, 0, 176.0f);
        current = motion->target;
        if (current) {
            otherMotion = moby_get_motion_data(current);
            if (!otherMotion->is_active) motion->target = 0;
        }
        if (!current || !motion->target) {
            count = coll_process_hit(self->position, 80.0f, 0, self, 0);
            for (i = 0; i < count; i++) {
                target = g_nearby_mobys_l10[i];
                if (target->oclass == MOBY_CLASS_HRUGIS_BEAM) {
                    otherMotion = moby_get_motion_data(target);
                    if (otherMotion->is_active) {
                        motion->target = target;
                        motion->wants_side_offset = 0;
                        break;
                    }
                }
            }
        }
        if (motion->sees_target) lightning_object_update_state(self);
        if (moby_can_take_next_step(self)) moby_start_movement_state(self);
        fast_dec_word_timer(&state->delay);
        part_l10_spawn_tail_trail_marks(self);
        break;
    }
    {
    VoicePoolRow *e = VOICE_ROW(state->handle);
    if ((u8 *)e->voice.moby != self || !e->voice.state)
        state->handle = snd_play_from_class_bank(3, 6, self, 0xF93);
    }
}
