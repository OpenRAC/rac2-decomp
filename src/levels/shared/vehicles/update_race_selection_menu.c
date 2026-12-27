#include "common.h"
#include "globals/race_challenge_entry.h"
#include "structs/moby.h"
#include "pvars/enemy_hoverbike.h"
#include "pvars/hoverbike_racer.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/vehicles.h"

extern int g_race_select_initialized __attribute__((sda)), g_selected_race_index __attribute__((sda)), g_current_race_index __attribute__((sda));
/* The flag at +0x14 is element 5, as in race_update_player_progress.c; the offset form keeps
   retail's two-word $at store, which never takes a call's delay slot. */
extern int g_race_state_flags[] MACRO_ADDR;
extern PadState g_pad_state NOT_SDA;
extern Moby *g_moby_pool_start_l04, *g_race_bike_child_moby __attribute__((sda));
/* Five 64-byte entries; a set bit 28 in flags lets the entry be chosen. The
   entries are members of one object, so the row address adds base first. */
extern struct { RaceChallengeEntry entry[5]; } g_race_challenge_table NOT_SDA;
/* Five-entry selection: pad bits 0x8000/0x2000 move g_selected_race_index with wraparound;
   0x840 takes the entry if its flag is set or race_get_course_win_count of the previous entry
   is positive (sound 4, else 5), and 0x10 ends through racer_release_link_state. loop.c
   reverses the count-up slot loop, so its counter is set after the hoisted -1. */
void UpdateRaceSelectionMenu(Moby *controller, HoverbikeRacerVars *vars)
{
    int done = 0;
    int *slot, i;
    Moby *obj;
    Moby *extra;
    Moby *child;
    Moby *base;
    if (!g_race_select_initialized) {
        g_race_state_flags[5] = 1;
        snd_PauseAllSoundsInGroup(0x5d); music_Pause(0); snd_Pump();
        g_race_state_flags[0] = 1;
        racer_reset_state(controller,0);
        g_selected_race_index = g_current_race_index;
        g_race_select_initialized = 1;
    }
    if (g_hero.state.current != HERO_STATE_RIDE) hero_set_move_state_l04(HERO_STATE_RIDE,1);
    controller->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
    if (vars->rider != -1) {
        obj = &g_moby_pool_start_l04[vars->rider];
        extra = g_race_bike_child_moby;
        obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        if (extra) extra->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
    }
    base=g_moby_pool_start_l04;
    slot=vars->racers;
    for (i=0;i<21;i++) {
        if (slot[i] != -1) {
            obj=&base[slot[i]];
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            child=((EnemyHoverbikeVars *)obj->pvars)->rider;
            if (child) child->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        }
    }
    racer_release_sound_handles(controller,vars);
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
    if ((int)g_pad_state.pressed_unmasked&(PAD_CROSS | PAD_START)) {
        if ((g_race_challenge_table.entry[g_selected_race_index].flags&RACE_IS_OPEN) || (g_selected_race_index>0 && race_get_course_win_count(g_selected_race_index-1)>0)) {
            snd_play_from_global_bank(4,0,0); done=1;
            g_current_race_index=g_selected_race_index;
            controller->command=2;
        } else snd_play_from_global_bank(5,0,0);
    } else if ((int)g_pad_state.pressed_unmasked&PAD_TRIANGLE) {
        snd_play_from_global_bank(4,0,0);done=1;
        racer_release_link_state(controller,vars);
        vars->place=-1;controller->state=4;
    }
    if (done) {
        snd_ContinueAllSoundsInGroup(0x5d);music_Unpause();snd_Pump();
        g_race_state_flags[5]=0;g_race_state_flags[0]=0;g_race_select_initialized=0;
    }
}
