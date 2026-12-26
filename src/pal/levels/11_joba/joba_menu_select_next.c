#include "include_asm.h"

#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaMenuSelectVars {
    /* 0x00 */ u8 pad_00[0x1E8];
    /* 0x1E8 */ s16 unk_1E8;
    /* 0x1EA */ u8 pad_1EA[0x6];
    /* 0x1F0 */ u16 unk_1F0;
} JobaMenuSelectVars;

extern u8 g_game_flag_table[];
extern u8 g_item_slot_to_record[];
extern void moby_set_state(char *, int, int);
extern char *g_joba_menu_challenge_table[2] __attribute__((sda));
typedef struct {
    char pad0[4];
    u8 f4;
    char pad1[0xDB];
} Record;
extern WeaponRow g_item_l11_record_table[];
extern s32 hero_l11_set_move_state_pal(s32, s32);
extern s32 PadPressedWithin(s32, s32, s32 *);
extern s32 arena_get_challenge_flag_index(s32);
extern s32 flag_is_byte_set(void);
extern void arena_reset_encounter_pal(char *);
extern void joba_menu_draw_header_count_box_pal(char *);
extern void gfx_add_draw_callback_first(void *, void *);

/* Same shape as func_L02_003FF9A0: the selection moves to the next usable table entry (this
   table has 13 entries and only the record of entry 8 is checked). */
void joba_menu_select_next_pal(Moby *object) {
    JobaMenuSelectVars *state = object->pvars;
    s32 i;
    Record *record;

    if (g_hero.state.current != HERO_STATE_STAND_STILL)
        hero_l11_set_move_state_pal(HERO_STATE_STAND_STILL, 1);
    if (PadPressedWithin(0x40, 0x32, 0) != 0) {
        moby_set_state(object, 7, -1);
        state->unk_1E8 = state->unk_1F0;
        g_game_flag_table[0x49] = *(u8 *)&state->unk_1E8;
        for (i = state->unk_1E8 + 1; i < 0xD; i++) {
            if (g_game_flag_table[arena_get_challenge_flag_index(*(s32 *)(g_joba_menu_challenge_table[i] + 8))] == 0)
                continue;
            if (i >= 0xB && flag_is_byte_set() == 0)
                continue;
            if (i == 8) {
                record = (Record *)&g_item_l11_record_table[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                if (record->f4 == 0)
                    continue;
            }
            state->unk_1E8 = i;
            g_game_flag_table[0x49] = *(u8 *)&state->unk_1E8;
            return;
        }
    } else if (PadPressedWithin(0x10, 0x32, 0) != 0) {
        arena_reset_encounter_pal(object);
    } else {
        gfx_add_draw_callback_first(joba_menu_draw_header_count_box_pal, object);
    }
}
