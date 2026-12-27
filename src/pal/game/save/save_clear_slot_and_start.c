#include "common.h"
#include "structs/memcard.h"
#include "game/moby.h"
#include "globals/unlock_entry_slots.h"

typedef struct {
    char b[8];
} CdClock;
extern int sceCdReadClock(CdClock *);
extern void clock_to_local_time(unsigned char *);
extern void save_build_packet(int);
extern SaveClock g_cd_clock_buffer __attribute__((sda));
extern void save_load_game_data_reset_menu(int, int);

/* Clears the chosen slot, then starts saving the game into it. */
void save_clear_slot_and_start_pal(int saveName, int slotIndex)
{
    save_load_game_data_reset_menu(saveName, slotIndex);
    sceCdReadClock((CdClock *)&g_cd_clock_buffer);
    clock_to_local_time((unsigned char *)&g_cd_clock_buffer);
    save_build_packet(saveName);
    g_memcard_state.chosen_card = 0;
    g_memcard_state.card[0].save_index = slotIndex;
    *(int *)((u8 *)&g_memcard_state + slotIndex * 0x1C + 0x30) = 0;
    *(int *)&g_memcard_state.buf = saveName;
    if (g_memcard_state.job < 0) {
        g_memcard_state.job_card = 0;
        g_memcard_state.job = CARD_JOB_SAVE;
    }
}

extern UnlockEntrySlots g_unlock_entry_slots[];
extern int g_unlock_text_ids[4] MACRO_ADDR;
extern int g_menu_object_flag MACRO_ADDR;
extern int save_count_nonzero_flags(void);

/* Unlock levels for the counts the player has collected. */
void menu_update_unlock_entries_pal(void)
{
    int reached_first = save_count_nonzero_flags() >= 15;
    int reached_second = save_count_nonzero_flags() >= 30;
    int reached_third = save_count_entries_above_threshold() >= 10;
    g_unlock_entry_slots[5].state = reached_first ? 3 : 2;
    g_unlock_entry_slots[6].state = reached_second ? 3 : 2;
    g_unlock_entry_slots[7].state = reached_third ? 10 : 2;
    g_unlock_entry_slots[8].state = reached_third ? 3 : 2;
    g_unlock_text_ids[0] = reached_first ? 0xC2F : 0xC35;
    g_unlock_text_ids[1] = reached_second ? 0xC30 : 0xC36;
    g_unlock_text_ids[2] = reached_third ? 0xC33 : 0xC37;
    g_unlock_text_ids[3] = reached_third ? 0xC34 : 0xC37;
    if (g_menu_object_flag) g_unlock_entry_slots[8].id = 0;
}
