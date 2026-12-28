#include "common.h"
#include "structs/arena.h"
#include "enums/progress_flag.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/render.h"
#include "game/save.h"
/* Handles Joba class selection, confirmation, cancel and repeated directional input. */
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/pad.h"
#include "enums/item_id.h"

extern int hero_set_move_state_l00_jp(int action, int animate);
extern int arena_get_challenge_save_index(unsigned int);
extern void arena_cancel_challenge_menu(u8 *);
extern void arena_draw_menu_panel_jp(void *);
extern int g_challenge_pad_flags[3];

extern unsigned char g_item_slot_to_record[], g_game_flag_table[];
extern WeaponRow g_weapon_table_l02[];
/* The class pointer table is addressed through gp. */
extern int g_arena_challenge_table_2 __attribute__((sda));
#define TABLE ((MaktarChallenge **)&g_arena_challenge_table_2)

/* Handles the challenge menu: moving up and down the list, picking a challenge, and cancelling. */
void arena_update_challenge_menu_jp(Moby *object)
{
    MaktarNebulaArenaVars *state = object->pvars;
    int i, found;
    PadState *input;
    if (game_mode_get_last()==5) return;
    if (g_hero.state.current!=HERO_STATE_STAND_STILL) hero_set_move_state_l00_jp(HERO_STATE_STAND_STILL,1);
    if (state->timer_11A==0) {
        if (((int)g_pad_state.pressed_unmasked&PAD_RIGHT) && state->selected_challenge<13) {
            for (i=state->selected_challenge+1;i<14;i++) {
                if (!g_game_flag_table[arena_get_challenge_save_index(TABLE[i]->needs)]) continue;
                if (i>=12 && !is_challenge_mode()) continue;
                if (i==7) {
                    WeaponRow *choice = (WeaponRow *)&g_weapon_table_l02[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                    if (!choice->level) continue;
                }
                if (i==8) {
                    WeaponRow *choice = (WeaponRow *)&g_weapon_table_l02[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].is_weapon;
                    if (!choice->level) continue;
                }
                state->selected_challenge=i;
                state->timer_11A=15;
                state->unk_128=15;
                snd_play_from_global_bank(3,0,0);
                break;
            }
        } else if (((int)g_pad_state.pressed_unmasked&PAD_LEFT) && state->selected_challenge>0) {
            found=0;
            if (state->selected_challenge==MAKTAR_CHALLENGE_HAZARD) {
                state->selected_challenge=0;
                found=1;
                snd_play_from_global_bank(3,0,0);
            } else for (i=state->selected_challenge-1;i>=0;i--) {
                if (!g_game_flag_table[arena_get_challenge_save_index(TABLE[i]->needs)]) continue;
                if (i>=12 && !is_challenge_mode()) continue;
                if (i==7) {
                    WeaponRow *choice = (WeaponRow *)&g_weapon_table_l02[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                    if (!choice->level) continue;
                }
                if (i==8) {
                    WeaponRow *choice = (WeaponRow *)&g_weapon_table_l02[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].is_weapon;
                    if (!choice->level) continue;
                }
                state->selected_challenge=i;
                found=1;
                break;
            }
            if (!found) state->selected_challenge=0;
            state->timer_11A=15;
            state->unk_126=15;
            snd_play_from_global_bank(3,0,0);
        }
    } else FastDecTimer((short *)&state->timer_11A);
    input = (PadState *)&g_pad_state;
    if (input->pressed_unmasked&(PAD_CROSS | PAD_CIRCLE)) {
        if (state->selected_challenge==MAKTAR_CHALLENGE_ELECTROLYZER) {
            state->challenge=(unsigned short)state->selected_challenge;
            state->wave=0;
            g_game_flag_table[PROGRESS_MAKTAR_ARENA_CHOICE]=state->selected_challenge;
            moby_set_state(object,8,-1);
            cam_set_mode_state(2);
            hero_start_loader_state(0);
            snd_play_from_global_bank(4,0,0);
            input->pressed_unmasked=0;
            goto clear_buttons;
        } else {
            if (!g_game_flag_table[arena_get_challenge_save_index(TABLE[state->selected_challenge]->needs)]) return;
            if (state->selected_challenge>=MAKTAR_CHALLENGE_DODGE_CHAINBLADE && !is_challenge_mode()) return;
            if (state->selected_challenge==MAKTAR_CHALLENGE_LANCER_ONLY && !g_weapon_table_l02[g_item_slot_to_record[ITEM_LANCER]].level) return;
            if (state->selected_challenge==MAKTAR_CHALLENGE_MINI_NUKE_ONLY && !g_weapon_table_l02[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].level) return;
        }
        state->challenge=(unsigned short)state->selected_challenge;
        state->wave=0;
        g_game_flag_table[PROGRESS_MAKTAR_ARENA_CHOICE]=state->selected_challenge;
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
        arena_cancel_challenge_menu(object);
        input->pressed_unmasked=0;
clear_buttons:
        input->held=0;
        input->held_unmasked=0;
        input->pressed=0;
        pad_clear_port_state();
        return;
    } else if (g_challenge_pad_flags[0] &&
               PadPressedWithin(PAD_L2,60,0) && PadPressedWithin(PAD_R2,60,0) &&
               PadPressedWithin(PAD_L1,60,0) && PadPressedWithin(PAD_R1,60,0)) {
        state->challenge=(unsigned short)state->selected_challenge;
        moby_set_state(object,5,-1);
        return;
    }
    gfx_add_draw_callback_first(arena_draw_menu_panel_jp,object);
}
