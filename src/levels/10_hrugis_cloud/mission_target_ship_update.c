#include "common.h"
#include "structs/flight_motion.h"
#include "pvars/mission_target.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"


/* mission_target_ship_update needs -fstrict-aliasing (config/cflags.txt): retail loads the record
   table base g_moby_pool_start_l10 ahead of the state reload at +0x144, which the scheduler may only
   do when the pointer load is known not to alias the int store to the record before it.
   `one` is measured: retail keeps 1 in $s0 across the moby_process_collision_hit call. */

extern Moby *g_moby_pool_start_l10 __attribute__((sda));

extern u8 *state_get_stored_pointer_value(u8 *arg0);
extern void hrugis_init_flying_piece(u8 *arg0);
extern void space_add_enemy_kind(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern void hrugis_start_timed_effect(u8 *arg0);
extern void part_spawn_small_tail_trail(u8 *arg0);
extern void snd_stop_moby_effect(u8 *arg0);

/* Per-frame update of the class 3982 ship: on the first frame it starts up, afterwards it plays
   its hit reaction, keeps its sound effect alive and leaves trail marks. */
void mission_target_ship_update(Moby *moby) {
    MissionTargetVars *vars = moby->pvars;
    FlightMotion *actor;
    u8 *record;
    s32 effect_id;
    s32 tmp[4];
    s32 one;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        if (state_get_stored_pointer_value(moby) == 0)
            return;
        hrugis_init_flying_piece(moby);
        vec_clear_128(tmp);
        if (vars->unk_264 != 0)
            space_add_enemy_kind(moby, (s32)snd_stop_moby_effect, 0, 0);
        return;
    }
    actor = moby_get_motion_data(moby);
    if (actor->is_active == 0)
        return;
    moby_update_movement_state(moby);
    one = 1;
    if (moby_process_collision_hit(moby, 0, 0, 0) == one) {
        effect_id = vars->effect_id;
        if (effect_id != -1) {
            if (g_sound_state.voices[effect_id].moby == moby && g_sound_state.voices[effect_id].state != 0)
                snd_stop_voice(effect_id);
        }
        vars->effect_id = -1;
        snd_play_from_class_bank(2, 0, moby, 0xF8E);
    }
    moby_check_player_in_view_and_range(moby, 0, 176.0f);
    if (actor->is_active == 1) {
        if (vars->linked_moby != -1) {
            actor->wants_side_offset = actor->is_active;
            actor->target = &g_moby_pool_start_l10[vars->linked_moby];
        }
        if (actor->sees_target != 0)
            hrugis_start_timed_effect(moby);
        if (space_enemy_can_attack(moby) != 0)
            moby_start_movement_state(moby);
        fast_dec_word_timer(&vars->sound);
        part_spawn_small_tail_trail(moby);
    }
    if (g_sound_state.voices[vars->effect_id].moby != moby || g_sound_state.voices[vars->effect_id].state == 0)
        vars->effect_id = snd_play_from_class_bank(0, 6, moby, 0xF8E);
}
