#include "common.h"
#include "moby_classes.h"
#include "pvars/flying_enemy3987.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/robot.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "structs/flight_motion.h"

extern Moby *g_moby_pool_start_l10 __attribute__((sda));
extern u8 *g_nearby_mobys_l10[];
extern char hrugis_empty_func_any[];
extern void flying_object_restore_state_pal(u8 *);
extern void follower_update_l05_pal(u8 *);
extern void lightning_object_update_state_pal(void *);
extern void follower_start_wander_pal(char *);
extern void part_spawn_tail_trail_marks_l10_pal(u8 *);
extern int coll_process_hit(void *, int, void *, int, float);

/* Updates the two attack modes, chooses a live target and maintains its sound. */
void flying_enemy_update_l10_pal(Moby *self) {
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
        flying_object_restore_state_pal(self);
        if (state->is_leaving)
            level_append_object((int)self, (int)hrugis_empty_func_any, 0, 0);
        break;
    case ROBOT_STANDS:
        self->scale = 0.02f;
        follower_update_l05_pal(self);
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
            if (motion->is_on_screen && motion->sees_target) lightning_object_update_state_pal(self);
            if (moby_can_take_next_step(self)) follower_start_wander_pal(self);
            fast_dec_word_timer(&state->delay);
            part_spawn_tail_trail_marks_l10_pal(self);
        }
        break;
    case ROBOT_STROLLS:
        self->scale = 0.08f;
        follower_update_l05_pal(self);
        moby_process_collision_hit(self, 0, 0, 0);
        if (!motion->is_active) break;
        moby_check_player_in_view_and_range(self, 0, 176.0f);
        current = motion->target;
        if (current) {
            otherMotion = moby_get_motion_data(current);
            if (!otherMotion->is_active) motion->target = 0;
        }
        if (!current || !motion->target) {
            count = coll_process_hit(self->position, 0, self, 0, 80.0f);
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
        if (motion->sees_target) lightning_object_update_state_pal(self);
        if (moby_can_take_next_step(self)) follower_start_wander_pal((char *)self);
        fast_dec_word_timer(&state->delay);
        part_spawn_tail_trail_marks_l10_pal(self);
        break;
    }
    {
    VoicePoolRow *e = VOICE_ROW(state->handle);
    if ((u8 *)e->voice.moby != self || !e->voice.state)
        state->handle = snd_play_from_class_bank(3, 6, self, 0xF93);
    }
}
