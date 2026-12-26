#include "names.h"
/* func_PAL_L02_00402030, the PAL copy of func_L02_003FD8B8: the same C, where func_L00_002C42E0
   becomes func_PAL_L00_002C4480; 15 becomes 12; func_L02_003FCA80 becomes func_PAL_L02_004011D8;
   60 becomes 50. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/pad.h"
#include "enums/item_id.h"

extern int mode_get_stack_top(void);
extern int flag_is_byte_set(void);
extern int arena_get_challenge_save_index(unsigned int);
extern int hero_l00_set_move_state_pal(int, int);
extern int snd_play_from_global_bank(int, int, void *);
extern int FastDecTimer(short *);
extern void moby_set_state(u8 *, int, int);
extern void cam_set_mode_state(int);
extern void hero_start_loader_state(int);
extern int request_begin_slot(int, int, int, int, u8 *);
extern void arena_cancel_challenge_menu_pal(u8 *);
extern void pad_clear_port_state(void);
extern int PadPressedWithin(unsigned int, int, int *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern void arena_draw_menu_panel(void *);
extern int g_challenge_pad_flags[3];

typedef struct {
    u8 pad[0x1a0];
    int field1a0, field1a4;
    u8 gap[24];
    int field1c0, field1c4;
} InputView;
extern PadState g_pad_state;
extern unsigned char g_item_slot_to_record[], g_game_flag_table[];
typedef struct {
    u8 pad[4];
    u8 enabled;
    u8 rest[0xdb];
} MenuRecord;
extern WeaponRow g_material_l02_table[];
#define MENU ((MenuRecord *)D_L02_00264A70)
extern int g_arena_challenge_table_2 __attribute__((sda));
#define TABLE ((int **)&D_L02_001B1190)

/* Handles the challenge menu input: up/down moves the selection to the next usable entry, cross
   starts the challenge, triangle cancels, and the four-button cheat combination switches state.
   Otherwise draws the menu panel (PAL: 50 Hz timings). */
void arena_update_challenge_menu_pal(Moby *object)
{
    MaktarNebulaArenaVars *state = object->pvars;
    int i, found;
    InputView *input;
    if (mode_get_stack_top()==5) return;
    if (g_hero.state.current!=HERO_STATE_STAND_STILL) hero_l00_set_move_state_pal(HERO_STATE_STAND_STILL,1);
    if (state->timer_11A==0) {
        if (((int)g_pad_state.pressed_unmasked&PAD_RIGHT) && state->selected_challenge<13) {
            for (i=state->selected_challenge+1;i<14;i++) {
                if (!g_game_flag_table[arena_get_challenge_save_index(TABLE[i][2])]) continue;
                if (i>=12 && !flag_is_byte_set()) continue;
                if (i==7) {
                    MenuRecord *choice = (MenuRecord *)&g_material_l02_table[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                    if (!choice->enabled) continue;
                }
                if (i==8) {
                    MenuRecord *choice = (MenuRecord *)&g_material_l02_table[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].is_weapon;
                    if (!choice->enabled) continue;
                }
                state->selected_challenge=i;
                state->timer_11A=12;
                state->unk_128=12;
                snd_play_from_global_bank(3,0,0);
                break;
            }
        } else if (((int)g_pad_state.pressed_unmasked&PAD_LEFT) && state->selected_challenge>0) {
            found=0;
            if (state->selected_challenge==1) {
                state->selected_challenge=0;
                found=1;
                snd_play_from_global_bank(3,0,0);
            } else for (i=state->selected_challenge-1;i>=0;i--) {
                if (!g_game_flag_table[arena_get_challenge_save_index(TABLE[i][2])]) continue;
                if (i>=12 && !flag_is_byte_set()) continue;
                if (i==7) {
                    MenuRecord *choice = (MenuRecord *)&g_material_l02_table[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                    if (!choice->enabled) continue;
                }
                if (i==8) {
                    MenuRecord *choice = (MenuRecord *)&g_material_l02_table[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].is_weapon;
                    if (!choice->enabled) continue;
                }
                state->selected_challenge=i;
                found=1;
                break;
            }
            if (!found) state->selected_challenge=0;
            state->timer_11A=12;
            state->unk_126=12;
            snd_play_from_global_bank(3,0,0);
        }
    } else FastDecTimer((short *)&state->timer_11A);
    input = (InputView *)&g_pad_state;
    if (input->field1c4&0x40) {
        if (state->selected_challenge==0) {
            state->challenge=(unsigned short)state->selected_challenge;
            state->wave=0;
            g_game_flag_table[0x3c]=*(u8 *)&state->selected_challenge;
            moby_set_state(object,8,-1);
            cam_set_mode_state(2);
            hero_start_loader_state(0);
            snd_play_from_global_bank(4,0,0);
            input->field1c4=0;
            goto clear_buttons;
        } else {
            if (!g_game_flag_table[arena_get_challenge_save_index(TABLE[state->selected_challenge][2])]) return;
            if (state->selected_challenge>=12 && !flag_is_byte_set()) return;
            if (state->selected_challenge==7 && !g_material_l02_table[g_item_slot_to_record[ITEM_LANCER]].level) return;
            if (state->selected_challenge==8 && !g_material_l02_table[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].level) return;
        }
        state->challenge=(unsigned short)state->selected_challenge;
        state->wave=0;
        g_game_flag_table[0x3c]=*(u8 *)&state->selected_challenge;
        moby_set_state(object,8,-1);
        cam_set_mode_state(2);
        hero_start_loader_state(0);
        snd_play_from_global_bank(4,0,0);
        input->field1c4=0;
        goto clear_buttons;
    } else if (input->field1c4&0x80) {
        request_begin_slot(5,1,0,0,0);
        return;
    } else if (input->field1c4&0x10) {
        arena_cancel_challenge_menu_pal(object);
        input->field1c4=0;
clear_buttons:
        input->field1a0=0;
        input->field1c0=0;
        input->field1a4=0;
        pad_clear_port_state();
        return;
    } else if (g_challenge_pad_flags[0] &&
               PadPressedWithin(1,50,0) && PadPressedWithin(2,50,0) &&
               PadPressedWithin(4,50,0) && PadPressedWithin(8,50,0)) {
        state->challenge=(unsigned short)state->selected_challenge;
        moby_set_state(object,5,-1);
        return;
    }
    gfx_add_draw_callback_first(arena_draw_menu_panel,object);
}
