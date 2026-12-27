#include "common.h"
#include "structs/arena.h"
#include "enums/progress_flag.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/render.h"
#include "game/math.h"
#include "game/save.h"

#include "pvars/joba_arena.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "enums/item_id.h"

extern int arena_get_challenge_flag_index(unsigned int);
extern int hero_set_move_state_l11_pal(int, int);
extern void arena_reset_encounter_pal(u8 *);
extern void joba_menu_draw_selection_panel_pal(void *);
extern int g_hud_flag_triple[3];
extern unsigned char g_item_slot_to_record[], g_game_flag_table[];
extern WeaponRow g_weapon_table_l11[];
#define MENU ((WeaponRow *)D_L11_00279BA0)
extern int g_arena_challenge_table_2_l11 __attribute__((sda));
#define TABLE ((JobaChallenge **)&D_L11_001B14F8)

/* Per-frame update of the Joba class selection menu: D-pad up/down moves the highlighted
   challenge to the next unlocked one, X confirms it, triangle resets the encounter, and the
   panel is drawn through a draw callback (PAL: 50 Hz timings). */
void UpdateJobaClassSelectionMenu_pal(Moby *object)
{
    JobaArenaVars *state = object->pvars;
    int i, found;
    PadState *input;
    if (game_mode_get_last()==5) return;
    if (g_hero.state.current!=HERO_STATE_STAND_STILL) hero_set_move_state_l11_pal(HERO_STATE_STAND_STILL,1);
    if (state->timer_1EA==0) {
        if (((int)g_pad_state.pressed_unmasked&PAD_RIGHT) && state->selected_challenge<12) {
            for (i=state->selected_challenge+1;i<13;i++) {
                if (!g_game_flag_table[arena_get_challenge_flag_index(TABLE[i]->needs)]) continue;
                if (i>=11 && !is_challenge_mode()) continue;
                if (i==8) {
                    WeaponRow *choice = (WeaponRow *)&g_weapon_table_l11[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                    if (!choice->level) continue;
                }
                state->selected_challenge=i;
                state->timer_1EA=12;
                state->unk_1F8=12;
                snd_play_from_global_bank(3,0,0);
                break;
            }
        } else if (((int)g_pad_state.pressed_unmasked&PAD_LEFT) && state->selected_challenge>0) {
            found=0;
            if (state->selected_challenge==JOBA_CHALLENGE_INFILTRATOR) {
                state->selected_challenge=0;
                found=1;
            } else for (i=state->selected_challenge-1;i>=0;i--) {
                if (!g_game_flag_table[arena_get_challenge_flag_index(TABLE[i]->needs)]) continue;
                if (i>=11 && !is_challenge_mode()) continue;
                if (i==8) {
                    WeaponRow *choice = (WeaponRow *)&g_weapon_table_l11[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                    if (!choice->level) continue;
                }
                state->selected_challenge=i;
                found=1;
                break;
            }
            if (!found) state->selected_challenge=0;
            state->timer_1EA=12;
            state->unk_1F6=12;
            snd_play_from_global_bank(3,0,0);
        }
    } else FastDecTimer((short *)&state->timer_1EA);
    input = (PadState *)&g_pad_state;
    if (input->pressed_unmasked&PAD_CROSS) {
        if (state->selected_challenge==JOBA_CHALLENGE_GRAVITY_BOOTS) {
            state->challenge=(unsigned short)state->selected_challenge;
            state->wave=0;
            g_game_flag_table[PROGRESS_JOBA_ARENA_CHOICE]=state->selected_challenge;
            moby_set_state(object,8,-1);
            cam_set_mode_state(2);
            hero_start_loader_state(0);
            snd_play_from_global_bank(4,0,0);
            input->pressed_unmasked=0;
            goto clear_buttons;
        } else {
            if (!g_game_flag_table[arena_get_challenge_flag_index(TABLE[state->selected_challenge]->needs)]) return;
            if (state->selected_challenge>=JOBA_CHALLENGE_MEGAPEDE_NO_DAMAGE && !is_challenge_mode()) return;
            if (state->selected_challenge==JOBA_CHALLENGE_LANCER_ONLY && !g_weapon_table_l11[g_item_slot_to_record[ITEM_LANCER]].level) return;
        }
        state->challenge=(unsigned short)state->selected_challenge;
        state->wave=0;
        g_game_flag_table[PROGRESS_JOBA_ARENA_CHOICE]=state->selected_challenge;
        moby_set_state(object,8,-1);
        cam_set_mode_state(2);
        hero_start_loader_state(0);
        snd_play_from_global_bank(4,0,0);
        input->pressed_unmasked=0;
        goto clear_buttons;
    } else if (input->pressed_unmasked&PAD_SQUARE) {
        game_mode_begin(GAME_MODE_VENDOR, GAME_MODE_COMES_BACK,0,0,0);
        return;
    } else if (input->pressed_unmasked&PAD_TRIANGLE) {
        arena_reset_encounter_pal(object);
        input->pressed_unmasked=0;
clear_buttons:
        input->held=0;
        input->held_unmasked=0;
        input->pressed=0;
        pad_clear_port_state();
        return;
    } else if (g_hud_flag_triple[0] &&
               PadPressedWithin(PAD_L2,50,0) && PadPressedWithin(PAD_R2,50,0) &&
               PadPressedWithin(PAD_L1,50,0) && PadPressedWithin(PAD_R1,50,0)) {
        state->challenge=(unsigned short)state->selected_challenge;
        moby_set_state(object,5,-1);
        return;
    }
    gfx_add_draw_callback_first(joba_menu_draw_selection_panel_pal,object);
}
