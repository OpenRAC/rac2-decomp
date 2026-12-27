#include "common.h"
#include "structs/usage_stat.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/save.h"

typedef union WeaponRecord {
    VecQuad data[14];
    struct {
        char pad0[4];
        unsigned char kind;
        char pad5[0x67];
        int value;
        char pad70[0x1e];
        unsigned short cost;
    } f;
} WeaponRecord;
typedef struct PlayerProgressState {
    int bolts;
    int unk_04;
    int max_health;
    int item_slot;
    unsigned char holds_wrench;
    unsigned char has_thruster_pack;
    unsigned char challenge_mode_count;
    unsigned char has_double_bolts;
    int experience;
    int missed_experience, missed_bolts;
    short armor, crystals;
    int moonstones;
    char unk_28[0x12];
    unsigned char multiplier, multiplier_kills;
    int unk_3C;
} PlayerProgressState;
extern char g_save_packet_scratch[];
extern PlayerProgressState g_player_bolts MACRO_ADDR;
extern int g_ship_parts_shown MACRO_ADDR;
extern int g_ship_parts_shown_gp SDATA(D_001A7AF0);
extern UsageStat g_subtitle_history[];
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern int g_weapon_experience[];
extern int g_item_ammo_counts[];
extern unsigned char g_skill_points[] MACRO_ADDR;
extern unsigned char g_cheats[] MACRO_ADDR;
extern unsigned char g_weapon_mods_owned[] MACRO_ADDR;
extern unsigned char g_weapon_mods_for_sale[] MACRO_ADDR;
extern unsigned char g_platinum_bolts[];
extern unsigned char g_game_flag_table[];
extern int g_quick_select_items[] MACRO_ADDR;
extern unsigned char g_subtitles_option[] MACRO_ADDR;
extern unsigned char g_has_sheepinator MACRO_ADDR;

/* Starts the challenge mode: a new game that keeps the weapons, their levels, the armor, the skill points and the cheats. The gadgets must be found again. Saves into the chosen slot. */
void level_restart_keep_progress_pal(int selected)
{
    struct {
        int flags[56];
        int words[56];
        int slots[56];
        WeaponRecord records[56];
    } saved;
    int saved32[32];
    unsigned char saved56[56];
    int saved12[12];
    PlayerProgressState savedState;
    unsigned char savedBlock[112];
    WeaponRecord first, second;
    int resident, hadCard, i, j, k;
    unsigned char control;
    unsigned char *card, *block, *slots;
    int *words;
    MemoryCardState *state;
    card = g_subtitle_history;
    g_player_bolts.challenge_mode_count++;
    g_player_bolts.multiplier = 1;
    g_player_bolts.multiplier_kills = 0;
    resident = g_ship_parts_shown;
    hadCard = *(unsigned short *)(card + 0x84);
    savedState = g_player_bolts;
    for (j = 0; j < 56; j++) {
        saved.flags[j] = g_item_owned_flags[j];
        saved.words[j] = g_weapon_experience[j];
        *(saved.records + j) = *(WeaponRecord *)&g_weapon_table[j].is_weapon;
        saved.slots[j] = g_item_slot_to_record[j];
    }
    for (i = 0; i < 32; i++) saved32[i] = g_skill_points[i];
    for (i = 0; i < 12; i++) saved12[i] = g_cheats[i];
    saved.flags[ITEM_INFILTRATOR] = 0;
    saved.flags[ITEM_DYNAMO] = 0;
    saved.flags[ITEM_GRINDBOOTS] = 0;
    saved.flags[ITEM_SWINGSHOT] = 0;
    saved.flags[ITEM_ELECTROLYZER] = 0;
    saved.flags[ITEM_THERMANATOR] = 0;
    saved.flags[ITEM_TRACTOR_BEAM] = 0;
    saved.flags[ITEM_BIKER_HELMET] = 0;
    saved.flags[ITEM_HYPNOMATIC] = 0;
    saved.flags[ITEM_GLIDER] = 0;
    saved.flags[ITEM_HELI_PACK] = 0;
    saved.flags[ITEM_THRUSTER_PACK] = 0;
    saved.flags[ITEM_HYDRO_PACK] = 0;
    saved.flags[ITEM_GRAVITY_BOOTS] = 0;
    saved.flags[ITEM_LEVITATOR] = 0;
    mem_copy_aligned(savedBlock, g_platinum_bolts, 112);
    block = g_game_flag_table;
    control = block[0x90];
    for (i = 0; i < 56; i++) saved56[i] = g_weapon_mods_owned[i];
    save_load_game_data_reset_menu();
    mem_copy_aligned(g_platinum_bolts, savedBlock, 112);
    block = g_game_flag_table;
    block[0x90] = control;
    FastMemSet(g_weapon_mods_for_sale, 0, 56);
    for (i = 0; i < 56; i++) g_weapon_mods_owned[i] = saved56[i];
    { int m; for (m = 7; m >= 0; m--) g_quick_select_items[m] = 0; }
    g_player_bolts = savedState;
    g_quick_select_items[0] = ITEM_LANCER;
    g_quick_select_items[1] = ITEM_GRAVITY_BOMB;
    g_player_bolts.crystals = 0;
    g_player_bolts.moonstones = 0;
    g_player_bolts.missed_experience = 0;
    g_player_bolts.missed_bolts = 0;
    g_subtitles_option[0] = 0;
    g_subtitles_option[1] = 0;
    if (hadCard) {
        card = g_subtitle_history;
        if (*(unsigned short *)(card + 0x84) == 0)
            *(unsigned short *)(card + 0x84) = 1;
    }
    for (k = 0; k < 56; k++) {
        g_item_owned_flags[k] = saved.flags[k];
        g_weapon_experience[k] = saved.words[k];
        *(WeaponRecord *)&g_weapon_table[k].is_weapon = *(saved.records + k);
        g_item_slot_to_record[k] = saved.slots[k];
        g_item_ammo_counts[k] = g_weapon_table[g_item_slot_to_record[k]].max_ammo;
    }
    for (i = 0; i < 32; i++) g_skill_points[i] = saved32[i];
    for (i = 0; i < 12; i++) g_cheats[i] = saved12[i];
    g_subtitles_option[1] = 0;
    g_subtitles_option[0] = 0;
    weapon_set_level(ITEM_WRENCH, 3);
    if (g_has_sheepinator) {
        if (g_weapon_table[g_item_slot_to_record[ITEM_SHEEPINATOR]].level == 0)
            weapon_set_level(ITEM_SHEEPINATOR, 2);
        else
            weapon_set_level(ITEM_SHEEPINATOR, 3);
        if (g_weapon_table[g_item_slot_to_record[ITEM_SHEEPINATOR]].level == 0) {
            weapon_copy_row_of_level(&first, ITEM_SHEEPINATOR, 2);
            weapon_copy_row_of_level(&second, ITEM_SHEEPINATOR, 0);
            words = g_weapon_experience;
            words[ITEM_SHEEPINATOR] = (float)first.f.value * (float)words[ITEM_SHEEPINATOR] / (float)second.f.value;
        }
    }
    g_hero.pack_disabled = 1;
    g_ship_parts_shown_gp = resident;
    if (selected >= 0) {
        state = &g_memcard_state;
        state->card[0].save_index = selected;
        *(int *)((u8 *)state + selected * 28 + 0x30) = 0;
        save_build_packet(g_save_packet_scratch);
        state->buf = g_save_packet_scratch;
        state->chosen_card = 0;
        if (state->job < 0) {
            state->job_card = 0;
            state->job = CARD_JOB_SAVE;
        }
    }
}
