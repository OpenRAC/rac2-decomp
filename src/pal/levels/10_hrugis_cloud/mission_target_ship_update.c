#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"

#include "pvars/mission_target.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"
#include "structs/voice.h"

extern Moby *g_moby_pool_start_l10 __attribute__((sda));
extern void *state_get_stored_pointer_value(u8 *arg0);
extern void hrugis_init_flying_piece_pal(u8 *arg0);
extern void space_add_enemy_kind(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern void follower_update_l05_pal(u8 *a0);
extern void hrugis_start_timed_effect_pal(u8 *arg0);
extern void follower_start_wander_pal(u8 *a0);
extern void part_spawn_small_tail_trail_pal(u8 *arg0);
extern void snd_stop_moby_effect(u8 *arg0);

/* Updates the mission target ship: sets it up in state 0, then handles hits, the tail trail, the timed effect and its engine sound (PAL copy of mission_target_ship_update). */
void mission_target_ship_update_pal(Moby *moby) {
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
        hrugis_init_flying_piece_pal(moby);
        vec_clear_128(tmp);
        if (vars->unk_264 != 0)
            space_add_enemy_kind(moby, (s32)snd_stop_moby_effect, 0, 0);
        return;
    }
    actor = moby_get_motion_data(moby);
    if (actor->is_active == 0)
        return;
    follower_update_l05_pal(moby);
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
            hrugis_start_timed_effect_pal(moby);
        if (space_enemy_can_attack(moby) != 0)
            follower_start_wander_pal(moby);
        fast_dec_word_timer(&vars->sound);
        part_spawn_small_tail_trail_pal(moby);
    }
    if (g_sound_state.voices[vars->effect_id].moby != moby || g_sound_state.voices[vars->effect_id].state == 0)
        vars->effect_id = snd_play_from_class_bank(0, 6, moby, 0xF8E);
}
