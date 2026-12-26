#include "include_asm.h"

#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateJobaClassSelectionMenuVars {
    /* 0x00 */ u8 pad_00[0x1E8];
    /* 0x1E8 */ s16 unk_1E8;
    /* 0x1EA */ s16 timer;
    /* 0x1EC */ u8 pad_1EC[0x4];
    /* 0x1F0 */ s16 unk_1F0;
    /* 0x1F2 */ s16 unk_1F2;
    /* 0x1F4 */ u8 pad_1F4[0x2];
    /* 0x1F6 */ s16 unk_1F6;
    /* 0x1F8 */ s16 unk_1F8;
} UpdateJobaClassSelectionMenuVars;

extern int mode_get_stack_top(void);
extern int flag_is_byte_set(void);
extern int arena_get_challenge_flag_index(unsigned int);
extern int hero_l11_set_move_state_pal(int, int);
extern int snd_play_from_global_bank(int, int, void *);
extern int FastDecTimer(short *);
extern void moby_set_state(u8 *, int, int);
extern void cam_set_mode_state(int);
extern void hero_start_loader_state(int);
extern int request_begin_slot(int, int, int, int, u8 *);
extern void arena_reset_encounter_pal(u8 *);
extern void pad_clear_port_state(void);
extern int PadPressedWithin(unsigned int, int, int *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern void joba_menu_draw_selection_panel_pal(void *);
extern int g_hud_flag_triple[3];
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
extern WeaponRow g_item_l11_record_table[];
#define MENU ((MenuRecord *)D_L11_00279BA0)
extern int g_arena_challenge_table __attribute__((sda));
#define TABLE ((int **)&D_L11_001B14F8)

/* Per-frame update of the Joba class selection menu: D-pad up/down moves the highlighted
   challenge to the next unlocked one, X confirms it, triangle resets the encounter, and the
   panel is drawn through a draw callback (PAL: 50 Hz timings). */
void UpdateJobaClassSelectionMenu_pal(Moby *object)
{
    UpdateJobaClassSelectionMenuVars *state = object->pvars;
    int i, found;
    InputView *input;
    if (mode_get_stack_top()==5) return;
    if (g_hero.state.current!=HERO_STATE_STAND_STILL) hero_l11_set_move_state_pal(HERO_STATE_STAND_STILL,1);
    if (state->timer==0) {
        if (((int)g_pad_state.pressed_unmasked&PAD_RIGHT) && state->unk_1E8<12) {
            for (i=state->unk_1E8+1;i<13;i++) {
                if (!g_game_flag_table[arena_get_challenge_flag_index(TABLE[i][2])]) continue;
                if (i>=11 && !flag_is_byte_set()) continue;
                if (i==8) {
                    MenuRecord *choice = (MenuRecord *)&g_item_l11_record_table[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                    if (!choice->enabled) continue;
                }
                state->unk_1E8=i;
                state->timer=12;
                state->unk_1F8=12;
                snd_play_from_global_bank(3,0,0);
                break;
            }
        } else if (((int)g_pad_state.pressed_unmasked&PAD_LEFT) && state->unk_1E8>0) {
            found=0;
            if (state->unk_1E8==1) {
                state->unk_1E8=0;
                found=1;
            } else for (i=state->unk_1E8-1;i>=0;i--) {
                if (!g_game_flag_table[arena_get_challenge_flag_index(TABLE[i][2])]) continue;
                if (i>=11 && !flag_is_byte_set()) continue;
                if (i==8) {
                    MenuRecord *choice = (MenuRecord *)&g_item_l11_record_table[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                    if (!choice->enabled) continue;
                }
                state->unk_1E8=i;
                found=1;
                break;
            }
            if (!found) state->unk_1E8=0;
            state->timer=12;
            state->unk_1F6=12;
            snd_play_from_global_bank(3,0,0);
        }
    } else FastDecTimer((short *)&state->timer);
    input = (InputView *)&g_pad_state;
    if (input->field1c4&0x40) {
        if (state->unk_1E8==0) {
            state->unk_1F0=(unsigned short)state->unk_1E8;
            state->unk_1F2=0;
            g_game_flag_table[0x49]=((u8 *)state)[0x1e8];
            moby_set_state(object,8,-1);
            cam_set_mode_state(2);
            hero_start_loader_state(0);
            snd_play_from_global_bank(4,0,0);
            input->field1c4=0;
            goto clear_buttons;
        } else {
            if (!g_game_flag_table[arena_get_challenge_flag_index(TABLE[state->unk_1E8][2])]) return;
            if (state->unk_1E8>=11 && !flag_is_byte_set()) return;
            if (state->unk_1E8==8 && !g_item_l11_record_table[g_item_slot_to_record[ITEM_LANCER]].level) return;
        }
        state->unk_1F0=(unsigned short)state->unk_1E8;
        state->unk_1F2=0;
        g_game_flag_table[0x49]=((u8 *)state)[0x1e8];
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
        arena_reset_encounter_pal(object);
        input->field1c4=0;
clear_buttons:
        input->field1a0=0;
        input->field1c0=0;
        input->field1a4=0;
        pad_clear_port_state();
        return;
    } else if (g_hud_flag_triple[0] &&
               PadPressedWithin(1,50,0) && PadPressedWithin(2,50,0) &&
               PadPressedWithin(4,50,0) && PadPressedWithin(8,50,0)) {
        state->unk_1F0=(unsigned short)state->unk_1E8;
        moby_set_state(object,5,-1);
        return;
    }
    gfx_add_draw_callback_first(joba_menu_draw_selection_panel_pal,object);
}
