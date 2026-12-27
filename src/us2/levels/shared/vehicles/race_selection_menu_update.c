#include "common.h"
#include "globals/race_challenge_entry.h"
#include "game/audio.h"
#include "game/gameplay.h"

#include "structs/moby.h"
#include "pvars/enemy_hoverbike.h"
#include "pvars/hoverbike_racer.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "game/vehicles.h"

/* race_selection_menu_update_us2, the v2.00 copy of UpdateRaceSelectionMenu: the same C, where the 0x840
   pad test is skipped on the frame that opens the selection (accept). */

extern int g_race_select_initialized __attribute__((sda)), g_selected_race_index __attribute__((sda)), g_current_race_index __attribute__((sda));
/* The flag at +0x14 is element 5, as in race_update_player_progress.c; the offset form keeps
   retail's two-word $at store, which never takes a call's delay slot. */
extern int g_race_state_flags[] MACRO_ADDR;
extern PadState g_pad_state NOT_SDA;
extern Moby *g_moby_pool_start_l04, *g_race_bike_child_moby __attribute__((sda));
/* Five 64-byte entries; a set bit 28 in flags lets the entry be chosen. The
   entries are members of one object, so the row address adds base first. */
extern struct { RaceChallengeEntry entry[5]; } g_race_challenge_table NOT_SDA;
extern int hero_set_move_state_l04_us2(int,int);
/* Five-entry selection: pad bits 0x8000/0x2000 move g_selected_race_index with wraparound;
   0x840 takes the entry if its flag is set or race_get_course_win_count of the previous entry
   is positive (sound 4, else 5), and 0x10 ends through racer_release_link_state. loop.c
   reverses the count-up slot loop, so its counter is set after the hoisted -1. */
void race_selection_menu_update_us2(Moby *moby, HoverbikeRacerVars *vars)
{
    int done = 0;
    int accept = 1;
    int *slot, i;
    Moby *slot_moby;
    Moby *bike_child;
    Moby *child;
    Moby *base;
    if (!g_race_select_initialized) {
        accept = 0;
        g_race_state_flags[5] = 1;
        snd_PauseAllSoundsInGroup(0x5d); music_Pause(0); snd_Pump();
        g_race_state_flags[0] = 1;
        racer_reset_state(moby,0);
        g_selected_race_index = g_current_race_index;
        g_race_select_initialized = 1;
    }
    if (g_hero.state.current != HERO_STATE_RIDE) hero_set_move_state_l04_us2(HERO_STATE_RIDE,1);
    moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
    if (vars->rider != -1) {
        slot_moby = &g_moby_pool_start_l04[vars->rider];
        bike_child = g_race_bike_child_moby;
        slot_moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        if (bike_child) bike_child->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
    }
    base=g_moby_pool_start_l04;
    slot=vars->racers;
    for (i=0;i<21;i++) {
        if (slot[i] != -1) {
            slot_moby=&base[slot[i]];
            slot_moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            child=((EnemyHoverbikeVars *)slot_moby->pvars)->rider;
            if (child) child->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        }
    }
    racer_release_sound_handles(moby,vars);
    g_hero.camera_id=26;
    g_hero.hide_hero=1;
    g_hero.moby->collision=0;
    if ((int)g_pad_state.pressed_unmasked&PAD_LEFT) {
        snd_play_from_global_bank(3,0,0);
        g_selected_race_index=g_selected_race_index-1;
        if (g_selected_race_index < 0) g_selected_race_index=4;
    } else if ((int)g_pad_state.pressed_unmasked&PAD_RIGHT) {
        snd_play_from_global_bank(3,0,0);
        g_selected_race_index=g_selected_race_index+1;
        if (g_selected_race_index >= 5) g_selected_race_index=0;
    }
    if (accept && ((int)g_pad_state.pressed_unmasked&(PAD_CROSS | PAD_START))) {
        if ((g_race_challenge_table.entry[g_selected_race_index].flags&RACE_IS_OPEN) || (g_selected_race_index>0 && race_get_course_win_count(g_selected_race_index-1)>0)) {
            snd_play_from_global_bank(4,0,0); done=1;
            g_current_race_index=g_selected_race_index;
            moby->command=2;
        } else snd_play_from_global_bank(5,0,0);
    } else if ((int)g_pad_state.pressed_unmasked&PAD_TRIANGLE) {
        snd_play_from_global_bank(4,0,0);done=1;
        racer_release_link_state(moby,vars);
        vars->place=-1;moby->state=4;
    }
    if (done) {
        snd_ContinueAllSoundsInGroup(0x5d);music_Unpause();snd_Pump();
        g_race_state_flags[5]=0;g_race_state_flags[0]=0;g_race_select_initialized=0;
    }
}
