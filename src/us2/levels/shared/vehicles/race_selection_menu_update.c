#include "common.h"
#include "game/audio.h"
#include "game/gameplay.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"

/* race_selection_menu_update_us2, the v2.00 copy of UpdateRaceSelectionMenu: the same C, where the 0x840
   pad test is skipped on the frame that opens the selection (accept). */

/* Field accesses at byte offsets, written as members of an unnamed struct. */
#define S32_AT(p,o) (((struct { char pad[o]; int v; } *)(p))->v)
#define PTR_AT(p,o) (((struct { char pad[o]; char *v; } *)(p))->v)
#define U16_AT(p,o) (((struct { char pad[o]; unsigned short v; } *)(p))->v)

extern int g_race_select_initialized __attribute__((sda)), g_selected_race_index __attribute__((sda)), g_current_race_index __attribute__((sda));
/* The flag at +0x14 is element 5, as in race_update_player_progress.c; the offset form keeps
   retail's two-word $at store, which never takes a call's delay slot. */
extern int g_race_state_flags[] MACRO_ADDR;
extern PadState g_pad_state NOT_SDA;
extern Moby *g_moby_pool_start_l04, *g_race_bike_child_moby __attribute__((sda));
/* Five 64-byte entries; a set bit 28 in flags lets the entry be chosen. The
   entries are members of one object, so the row address adds base first. */
typedef struct { int head; int flags; char rest[56]; } SelectEntry;
extern struct { SelectEntry entry[5]; } g_race_challenge_table NOT_SDA;
extern int hero_l04_set_move_state_us2(int,int);
extern void racer_release_link_state(char *,char *);
/* Five-entry selection: pad bits 0x8000/0x2000 move g_selected_race_index with wraparound;
   0x840 takes the entry if its flag is set or race_get_course_win_count of the previous entry
   is positive (sound 4, else 5), and 0x10 ends through racer_release_link_state. loop.c
   reverses the count-up slot loop, so its counter is set after the hoisted -1. */
void race_selection_menu_update_us2(Moby *moby, char *racer)
{
    int done = 0;
    int accept = 1;
    int *slot, i;
    Moby *slot_moby;
    Moby *bike_child;
    char *child;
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
    if (S32_AT((char *)&g_hero,0x2294) != 0x31) hero_l04_set_move_state_us2(HERO_STATE_RIDE,1);
    U16_AT(moby,0x34) |= 0x41;
    if (S32_AT(racer,0x1dc) != -1) {
        slot_moby = &g_moby_pool_start_l04[S32_AT(racer,0x1dc)];
        bike_child = g_race_bike_child_moby;
        U16_AT(slot_moby,0x34) |= 0x41;
        if (bike_child) bike_child->flags |= 0x41;
    }
    base=g_moby_pool_start_l04;
    slot=(int *)(racer+0x1e4);
    for (i=0;i<21;i++) {
        if (slot[i] != -1) {
            slot_moby=(char *)&base->bsphere[(slot[i]) * 64];
            U16_AT(slot_moby,0x34)|=0x41;
            child=PTR_AT(PTR_AT(slot_moby,0x68),0x8c);
            if (child) U16_AT(child,0x34)|=0x41;
        }
    }
    racer_release_sound_handles(moby,racer);
    S32_AT((char *)&g_hero,0x24a0)=26;
    g_hero.hide_hero=1;
    S32_AT(PTR_AT((char *)&g_hero,0x2290),0x98)=0;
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
        if ((g_race_challenge_table.entry[g_selected_race_index].flags&0x10000000) || (g_selected_race_index>0 && race_get_course_win_count(g_selected_race_index-1)>0)) {
            snd_play_from_global_bank(4,0,0); done=1;
            g_current_race_index=g_selected_race_index;
            moby->command=2;
        } else snd_play_from_global_bank(5,0,0);
    } else if ((int)g_pad_state.pressed_unmasked&PAD_TRIANGLE) {
        snd_play_from_global_bank(4,0,0);done=1;
        racer_release_link_state(moby,racer);
        S32_AT(racer,0x320)=-1;moby->state=4;
    }
    if (done) {
        snd_ContinueAllSoundsInGroup(0x5d);music_Unpause();snd_Pump();
        g_race_state_flags[5]=0;g_race_state_flags[0]=0;g_race_select_initialized=0;
    }
}
