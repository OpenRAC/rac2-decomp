#include "common.h"
#include "pvars/mission_target.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"


/* mission_target_ship_update needs -fstrict-aliasing (config/cflags.txt): retail loads the record
   table base g_moby_pool_base ahead of the state reload at +0x144, which the scheduler may only
   do when the pointer load is known not to alias the int store to the record before it.
   `one` is measured: retail keeps 1 in $s0 across the moby_process_collision_hit call. */

extern u8 *g_moby_pool_base __attribute__((sda));
extern u8 g_effect_l10_record_table[];

extern u8 *state_get_stored_pointer_value(u8 *arg0);
extern void hrugis_init_flying_piece(u8 *arg0);
extern void level_append_object(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern void hrugis_start_timed_effect(u8 *arg0);
extern void part_spawn_small_tail_trail(u8 *arg0);
extern void snd_stop_moby_effect(u8 *arg0);

/* Per-frame update of the class 3982 ship: on the first frame it starts up, afterwards it plays
   its hit reaction, keeps its sound effect alive and leaves trail marks. */
void mission_target_ship_update(Moby *moby) {
    MissionTargetVars *vars = moby->pvars;
    u8 *actor;
    u8 *record;
    s32 effect_id;
    s32 tmp[4];
    s32 one;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        if (state_get_stored_pointer_value(moby) == 0)
            return;
        hrugis_init_flying_piece(moby);
        vec_clear_128((u8 *)tmp);
        if (vars->unk_264 != 0)
            level_append_object(moby, (s32)snd_stop_moby_effect, 0, 0);
        return;
    }
    actor = moby_get_motion_data(moby);
    if (*(s32 *)(actor + 0x110) == 0)
        return;
    moby_update_movement_state(moby);
    one = 1;
    if (moby_process_collision_hit(moby, 0, 0, 0) == one) {
        effect_id = vars->effect_id;
        if (effect_id != -1) {
            record = g_effect_l10_record_table + effect_id * 0x70;
            if (*(u8 **)(record + 0x88) == moby && record[0x74] != 0)
                snd_stop_voice(effect_id);
        }
        vars->effect_id = -1;
        snd_play_from_class_bank(2, 0, moby, 0xF8E);
    }
    moby_check_player_in_view_and_range(moby, 0, 176.0f);
    if (*(s32 *)(actor + 0x110) == 1) {
        if (vars->linked_moby != -1) {
            *(s32 *)(actor + 0x11C) = *(s32 *)(actor + 0x110);
            *(u8 **)(actor + 0x120) = g_moby_pool_base + (vars->linked_moby << 8);
        }
        if (*(s32 *)(actor + 0x104) != 0)
            hrugis_start_timed_effect(moby);
        if (moby_can_take_next_step(moby) != 0)
            moby_start_movement_state(moby);
        fast_dec_word_timer(&vars->sound);
        part_spawn_small_tail_trail(moby);
    }
    record = g_effect_l10_record_table + vars->effect_id * 0x70;
    if (*(u8 **)(record + 0x88) != moby || record[0x74] == 0)
        vars->effect_id = snd_play_from_class_bank(0, 6, moby, 0xF8E);
}
