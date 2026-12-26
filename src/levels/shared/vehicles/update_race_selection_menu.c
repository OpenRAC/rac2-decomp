#include "common.h"
#include "structs/moby.h"
#include "pvars/hoverbike_racer.h"
#include "structs/hero.h"
#include "structs/pad.h"

/* Field accesses at byte offsets, written as members of an unnamed struct. */
#define S32_AT(p,o) (((struct { char pad[o]; int v; } *)(p))->v)
#define PTR_AT(p,o) (((struct { char pad[o]; char *v; } *)(p))->v)
#define U16_AT(p,o) (((struct { char pad[o]; unsigned short v; } *)(p))->v)

extern int g_race_select_initialized __attribute__((sda)), g_selected_race_index __attribute__((sda)), g_current_race_index __attribute__((sda));
/* The flag at +0x14 is element 5, as in L04_00412308-g8.c; the offset form keeps
   retail's two-word $at store, which never takes a call's delay slot. */
extern int g_race_state_flags[] MACRO_ADDR;
extern PadState g_pad_state NOT_SDA;
extern char *g_moby_l04_pool, *g_race_bike_child_moby __attribute__((sda));
/* Five 64-byte entries; a set bit 28 in flags lets the entry be chosen. The
   entries are members of one object, so the row address adds base first. */
typedef struct { int head; int flags; char rest[56]; } SelectEntry;
extern struct { SelectEntry entry[5]; } g_race_challenge_table NOT_SDA;
extern void snd_PauseAllSoundsInGroup(int), snd_ContinueAllSoundsInGroup(int);
extern int snd_Pump(void);
extern void music_Pause(int), music_Unpause(void);
extern void racer_reset_state(char *, int);
extern int hero_l04_set_move_state(int,int);
extern void racer_release_sound_handles(char *, char *), racer_release_link_state(char *,char *);
extern int snd_play_from_global_bank(int,int,void *);
extern int race_get_course_win_count(int);
/* Five-entry selection: pad bits 0x8000/0x2000 move D_L04_001B0904 with wraparound;
   0x840 takes the entry if its flag is set or func_L04_0040A1D0 of the previous entry
   is positive (sound 4, else 5), and 0x10 ends through func_L04_0040AC30. loop.c
   reverses the count-up slot loop, so its counter is set after the hoisted -1. */
void UpdateRaceSelectionMenu(Moby *controller, HoverbikeRacerVars *vars)
{
    int done = 0;
    int *slot, i;
    char *obj, *extra, *child, *base;
    if (!g_race_select_initialized) {
        g_race_state_flags[5] = 1;
        snd_PauseAllSoundsInGroup(0x5d); music_Pause(0); snd_Pump();
        g_race_state_flags[0] = 1;
        racer_reset_state(controller,0);
        g_selected_race_index = g_current_race_index;
        g_race_select_initialized = 1;
    }
    if (S32_AT((char *)&g_hero,0x2294) != 0x31) hero_l04_set_move_state(HERO_STATE_RIDE,1);
    controller->flags |= 0x41;
    if (vars->linked_moby != -1) {
        obj = g_moby_l04_pool + (vars->linked_moby << 8);
        extra = g_race_bike_child_moby;
        U16_AT(obj,0x34) |= 0x41;
        if (extra) U16_AT(extra,0x34) |= 0x41;
    }
    base=g_moby_l04_pool;
    slot=(int *)(vars->slots_1E4);
    for (i=0;i<21;i++) {
        if (slot[i] != -1) {
            obj=base+(slot[i]<<8);
            U16_AT(obj,0x34)|=0x41;
            child=PTR_AT(PTR_AT(obj,0x68),0x8c);
            if (child) U16_AT(child,0x34)|=0x41;
        }
    }
    racer_release_sound_handles(controller,vars);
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
    if ((int)g_pad_state.pressed_unmasked&(PAD_CROSS | PAD_START)) {
        if ((g_race_challenge_table.entry[g_selected_race_index].flags&0x10000000) || (g_selected_race_index>0 && race_get_course_win_count(g_selected_race_index-1)>0)) {
            snd_play_from_global_bank(4,0,0); done=1;
            g_current_race_index=g_selected_race_index;
            controller->command=2;
        } else snd_play_from_global_bank(5,0,0);
    } else if ((int)g_pad_state.pressed_unmasked&PAD_TRIANGLE) {
        snd_play_from_global_bank(4,0,0);done=1;
        racer_release_link_state(controller,vars);
        vars->unk_320=-1;controller->state=4;
    }
    if (done) {
        snd_ContinueAllSoundsInGroup(0x5d);music_Unpause();snd_Pump();
        g_race_state_flags[5]=0;g_race_state_flags[0]=0;g_race_select_initialized=0;
    }
}
