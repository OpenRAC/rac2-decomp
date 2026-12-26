#include "common.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"

typedef union RecordDE990 {
    VecQuad data[14];
    struct {
        char pad0[4];
        unsigned char kind;
        char pad5[0x67];
        int value;
        char pad70[0x1e];
        unsigned short cost;
    } f;
} RecordDE990;
typedef struct StateDE990 {
    int f0[4];
    short f10;
    unsigned char f12;
    unsigned char f13;
    int f14;
    int f18, f1c;
    short f20, f22;
    int f24;
    char f28[0x12];
    unsigned char f3a, f3b;
    int f3c;
} StateDE990;
extern StateDE990 g_player_bolts MACRO_ADDR;
extern int g_equipment_bits MACRO_ADDR;
extern int D_001A7AF0_gp SDATA(D_001A7AF0);
extern unsigned char g_subtitle_history[];
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern int g_help_entry_state[];
extern WeaponRow g_weapon_table[];
extern u8 g_item_slot_to_record[];
extern int g_item_ammo_counts[];
extern unsigned char g_item_enabled_flags[] MACRO_ADDR;
extern unsigned char g_unlocked_item_flags[] MACRO_ADDR;
extern unsigned char g_movie_seen_flags[] MACRO_ADDR;
extern unsigned char g_movie_channel_flags[] MACRO_ADDR;
extern unsigned char g_level_progress_flags[];
extern unsigned char g_game_flag_table[];
extern int g_weapon_menu_slots[] MACRO_ADDR;
extern unsigned char g_subtitles_option[] MACRO_ADDR;
extern unsigned char g_status_flag_b MACRO_ADDR;
extern MemoryCardState g_memcard_state;
extern char g_save_packet_scratch[];
extern void mem_copy_aligned(void *, void *, int);
extern void FastMemSet(void *, int, int);
extern void save_load_game_data_reset_menu(void);
extern int menu_seek_chain_entry(int, int);
extern int help_copy_record_at_depth(RecordDE990 *, int, int);
extern void save_build_packet(char *);

/* Resets the game for a fresh run but keeps the collected items, weapon records and unlocks. Then it can start saving into a slot. */
void level_restart_keep_progress_pal(int selected)
{
    struct {
        int flags[56];
        int words[56];
        int slots[56];
        RecordDE990 records[56];
    } saved;
    int saved_enabled[32];
    unsigned char saved_movie_seen[56];
    int saved_unlocked[12];
    StateDE990 saved_state;
    unsigned char saved_progress[112];
    RecordDE990 first, second;
    int saved_equipment_bits, had_card, i, j, k;
    unsigned char control;
    StateDE990 *game_state;
    unsigned char *card, *block, *slots;
    int *words;
    unsigned char *state;
    Hero *hud;
    card = g_subtitle_history;
    g_player_bolts.f12++;
    g_player_bolts.f3a = 1;
    g_player_bolts.f3b = 0;
    saved_equipment_bits = g_equipment_bits;
    had_card = *(unsigned short *)(card + 0x84);
    game_state = &g_player_bolts;
    saved_state = *game_state;
    for (j = 0; j < 56; j++) {
        saved.flags[j] = g_item_owned_flags[j];
        saved.words[j] = g_help_entry_state[j];
        *(saved.records + j) = *(RecordDE990 *)&g_weapon_table[j].is_weapon;
        saved.slots[j] = g_item_slot_to_record[j];
    }
    for (i = 0; i < 32; i++) saved_enabled[i] = g_item_enabled_flags[i];
    for (i = 0; i < 12; i++) saved_unlocked[i] = g_unlocked_item_flags[i];
    saved.flags[51] = 0;
    saved.flags[36] = 0;
    saved.flags[20] = 0;
    saved.flags[13] = 0;
    saved.flags[38] = 0;
    saved.flags[39] = 0;
    saved.flags[46] = 0;
    saved.flags[48] = 0;
    saved.flags[55] = 0;
    saved.flags[21] = 0;
    saved.flags[2] = 0;
    saved.flags[3] = 0;
    saved.flags[4] = 0;
    saved.flags[19] = 0;
    saved.flags[8] = 0;
    mem_copy_aligned(saved_progress, g_level_progress_flags, 112);
    block = g_game_flag_table;
    control = block[0x90];
    for (i = 0; i < 56; i++) saved_movie_seen[i] = g_movie_seen_flags[i];
    save_load_game_data_reset_menu();
    mem_copy_aligned(g_level_progress_flags, saved_progress, 112);
    block = g_game_flag_table;
    block[0x90] = control;
    FastMemSet(g_movie_channel_flags, 0, 56);
    for (i = 0; i < 56; i++) g_movie_seen_flags[i] = saved_movie_seen[i];
    { int m; for (m = 7; m >= 0; m--) g_weapon_menu_slots[m] = 0; }
    g_player_bolts = saved_state;
    g_weapon_menu_slots[0] = 30;
    g_weapon_menu_slots[1] = 42;
    g_player_bolts.f22 = 0;
    g_player_bolts.f24 = 0;
    g_player_bolts.f18 = 0;
    g_player_bolts.f1c = 0;
    g_subtitles_option[0] = 0;
    g_subtitles_option[1] = 0;
    if (had_card) {
        card = g_subtitle_history;
        if (*(unsigned short *)(card + 0x84) == 0)
            *(unsigned short *)(card + 0x84) = 1;
    }
    for (k = 0; k < 56; k++) {
        g_item_owned_flags[k] = saved.flags[k];
        g_help_entry_state[k] = saved.words[k];
        *(RecordDE990 *)&g_weapon_table[k].is_weapon = *(saved.records + k);
        g_item_slot_to_record[k] = saved.slots[k];
        g_item_ammo_counts[k] = g_weapon_table[g_item_slot_to_record[k]].max_ammo;
    }
    for (i = 0; i < 32; i++) g_item_enabled_flags[i] = saved_enabled[i];
    for (i = 0; i < 12; i++) g_unlocked_item_flags[i] = saved_unlocked[i];
    g_subtitles_option[1] = 0;
    g_subtitles_option[0] = 0;
    menu_seek_chain_entry(10, 3);
    if (g_status_flag_b) {
        if (g_weapon_table[g_item_slot_to_record[ITEM_SHEEPINATOR]].level == 0)
            menu_seek_chain_entry(16, 2);
        else
            menu_seek_chain_entry(16, 3);
        if (g_weapon_table[g_item_slot_to_record[ITEM_SHEEPINATOR]].level == 0) {
            help_copy_record_at_depth(&first, 16, 2);
            help_copy_record_at_depth(&second, 16, 0);
            words = g_help_entry_state;
            words[16] = (float)first.f.value * (float)words[16] / (float)second.f.value;
        }
    }
    hud = &g_hero;
    hud->pack_disabled = 1;
    D_001A7AF0_gp = saved_equipment_bits;
    if (selected >= 0) {
        state = &g_memcard_state;
        ((MemoryCardState *)state)->card[0].save_index = selected;
        *(int *)(state + selected * 28 + 0x30) = 0;
        save_build_packet(g_save_packet_scratch);
        ((MemoryCardState *)state)->buf = g_save_packet_scratch;
        ((MemoryCardState *)state)->chosen_card = 0;
        if (((MemoryCardState *)state)->job < 0) {
            ((MemoryCardState *)state)->job_card = 0;
            ((MemoryCardState *)state)->job = CARD_JOB_SAVE;
        }
    }
}
