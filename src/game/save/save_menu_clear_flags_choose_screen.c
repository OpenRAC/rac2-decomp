#include "common.h"
#include "enums/message_mode.h"
#include "enums/save_screen.h"
#include "enums/game_mode.h"
#include "structs/memcard.h"
#include "game/gameplay.h"

extern int memcard_GetDataSize(void *records);

extern MemoryCardState g_memcard_state_on_clear_flags;

extern int g_save_menu_flags_on_clear_flags;

extern int g_save_menu_screen_on_clear_flags;

extern MemoryCardState g_memcard_state_after_check;

extern unsigned int g_save_menu_flags_after_check;

extern int g_save_menu_screen_after_check;

extern MemoryCardState g_memcard_state_on_button_a;

extern int g_save_menu_flags_on_button_a;

extern int g_save_menu_screen_on_button_a;

extern MemoryCardState g_memcard_state_on_button_b;

extern int g_save_menu_flags_on_button_b;

extern int g_save_menu_screen_on_button_b;

/* Save menu screen step: when a menu is left, shows a failed save or load, or goes back to saving on its own. */
void save_menu_clear_flags_choose_screen(void)
{
    if ((g_save_menu_flags_on_clear_flags & SAVE_FLAG_LOAD_PAGE) != 0)
        g_save_menu_flags_on_clear_flags &= ~SAVE_FLAG_LOAD_PAGE;
    if ((g_save_menu_flags_on_clear_flags & SAVE_FLAG_SAVE_PAGE) != 0)
        g_save_menu_flags_on_clear_flags &= ~SAVE_FLAG_SAVE_PAGE;
    if ((g_save_menu_flags_on_clear_flags & SAVE_FLAG_SAVE_FAILED) != 0) {
        g_save_menu_screen_on_clear_flags = SAVE_SCREEN_SAVE_FAILED;
        g_save_menu_flags_on_clear_flags = (g_save_menu_flags_on_clear_flags ^ SAVE_FLAG_SAVE_FAILED) | SAVE_FLAG_ERROR_SHOWN;
        return;
    }
    if ((g_save_menu_flags_on_clear_flags & SAVE_FLAG_LOAD_FAILED) != 0) {
        g_save_menu_screen_on_clear_flags = SAVE_SCREEN_LOAD_FAILED;
        g_save_menu_flags_on_clear_flags = (g_save_menu_flags_on_clear_flags ^ SAVE_FLAG_LOAD_FAILED) | SAVE_FLAG_ERROR_SHOWN;
        return;
    }
    if (g_memcard_state_on_clear_flags.card[0].result != 0) {
        g_save_menu_screen_on_clear_flags = SAVE_SCREEN_NO_CARD;
        return;
    }
    if (g_memcard_state_on_clear_flags.save_requests != 0)
        g_save_menu_screen_on_clear_flags = SAVE_SCREEN_AUTO_SAVES;
}

extern unsigned int g_save_menu_flags[] __attribute__((sda));
extern int g_save_menu_screen[] __attribute__((sda));

/* Save menu screen step: goes to screen 3 unless the busy flag is set. */
void save_menu_return_if_not_busy(void) {
    if ((g_save_menu_flags[0] & SAVE_FLAG_ERROR_SHOWN) == 0)
        g_save_menu_screen[0] = SAVE_SCREEN_NO_CARD;
}

/* Save menu screen step: goes to screen 3 unless the busy flag is set. */
void save_menu_return_if_not_busy_2(void) {
    if ((g_save_menu_flags[0] & SAVE_FLAG_ERROR_SHOWN) == 0)
        g_save_menu_screen[0] = SAVE_SCREEN_NO_CARD;
}


/* Save menu screen step: goes to screen 3 when the first memory card reports a result. */
void save_menu_return_on_card_result(void) {
    if (g_memcard_state.card[0].result != 0)
        g_save_menu_screen[0] = SAVE_SCREEN_NO_CARD;
}

/* Save menu screen step: goes to screen 3 unless the busy flag is set. */
void save_menu_return_if_not_busy_3(void) {
    if ((g_save_menu_flags[0] & SAVE_FLAG_ERROR_SHOWN) == 0)
        g_save_menu_screen[0] = SAVE_SCREEN_NO_CARD;
}

/* Save menu screen step: goes to screen 3 unless the busy flag is set. */
void save_menu_return_if_not_busy_4(void) {
    if ((g_save_menu_flags[0] & SAVE_FLAG_ERROR_SHOWN) == 0)
        g_save_menu_screen[0] = SAVE_SCREEN_NO_CARD;
}

/* Save menu screen step: when the card is idle, shows a failed save, or lets the game save on its own from now on. */
void save_menu_choose_screen_after_check(void)
{
    if (g_memcard_state_after_check.state != CARD_IDLE || g_memcard_state_after_check.job >= 0)
        return;
    if (g_memcard_state_after_check.error != 0 || g_memcard_state_after_check.card[0].outdated_parts != 0) {
        g_memcard_state_after_check.save_requests = 0;
        g_save_menu_screen_after_check = SAVE_SCREEN_SAVE_FAILED;
        g_save_menu_flags_after_check |= (SAVE_FLAG_ERROR_SHOWN | SAVE_FLAG_AUTO_SAVE_OFF);
        return;
    }
    g_memcard_state_after_check.save_requests = 1;
    g_save_menu_screen_after_check = SAVE_SCREEN_AUTO_SAVES;
}

extern int g_current_game_mode[] __attribute__((sda));
extern int g_current_game_mode_card_idle __attribute__((sda));
extern int game_mode_begin(int, int, unsigned int, unsigned int, unsigned char *);
extern void autosave_failed_set(void);
/* When the memory card is idle, decides if the save menu should show an error screen, start a save, or ask for confirmation. */
void save_menu_choose_screen_after_card_idle(void)
{
    int nextmode;
    if (g_memcard_state.state == CARD_IDLE && g_memcard_state.job < 0) {
        int mode = g_memcard_state.error;
        if (mode != 0 || g_memcard_state.card[0].result != 0) {
            g_memcard_state.save_requests = 0;
            if (mode != 0) {
                g_save_menu_screen[0] = SAVE_SCREEN_SAVE_FAILED;
                g_save_menu_flags[0] = SAVE_FLAG_ERROR_SHOWN;
                if (g_current_game_mode[0] == GAME_MODE_PLAY) {
                    game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, 0, 0);
                    mode = g_current_game_mode_card_idle;
                } else {
                    game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_STAYS, MESSAGE_MEMORY_CARD, 0, 0);
                    mode = g_current_game_mode[0];
                }
                if (mode == 6) autosave_failed_set();
            } else {
                *(int *)g_save_menu_flags = (*(int *)g_save_menu_flags & ~SAVE_FLAG_ERROR_SHOWN) | SAVE_FLAG_CARD_REMOVED;
            }
            nextmode = 2;
        } else {
            nextmode = 1;
            g_memcard_state.save_requests = nextmode;
        }
        g_save_menu_screen[0] = nextmode;
    }
}

/* Save menu screen step: the answer to "go on without formatting?". */
void save_menu_choose_screen_on_button_a(void)
{
    if (g_memcard_state_on_button_a.card[0].result != MC_NO_FORMAT) {
        g_save_menu_screen_on_button_a = SAVE_SCREEN_NO_CARD;
        return;
    }
    if ((g_save_menu_flags_on_button_a & SAVE_FLAG_SAID_NO) != 0) {
        g_save_menu_flags_on_button_a ^= SAVE_FLAG_SAID_NO;
        g_save_menu_screen_on_button_a = SAVE_SCREEN_INSERT_GAME_CARD;
    }
}

/* Save menu screen step: the answer to "go on without a save file?". */
void save_menu_choose_screen_on_button_b(void)
{
    if (g_memcard_state_on_button_b.card[0].result != 0) {
        g_save_menu_screen_on_button_b = SAVE_SCREEN_NO_CARD;
        return;
    }
    if ((g_save_menu_flags_on_button_b & SAVE_FLAG_SAID_NO) != 0) {
        g_save_menu_flags_on_button_b ^= SAVE_FLAG_SAID_NO;
        g_save_menu_screen_on_button_b = SAVE_SCREEN_NO_SAVE_FILE;
    }
}

extern unsigned char g_save_name_source[];
extern unsigned char g_save_name_title[];
extern unsigned char g_save_name_header[];
extern unsigned char g_save_name_icon[];
extern unsigned char g_save_name_data[];
extern unsigned char g_save_name_format[];
/* Builds the save file names from the game ID found in the source data and prepares the six name strings used for the memory card files. */
/* rac1-decomp src/game/system/memcard.c: memcard_get_name() */
void save_build_file_names(void *record) {
    unsigned char *a = (unsigned char *)record;
    unsigned char region = a[0x12];
    int i;

    if (region == 'E') {
        g_save_name_source[2] = region;
    } else if (region == 'P') {
        g_save_name_source[2] = 'I';
    }
    for (i = 3; i < 7; i++) {
        g_save_name_source[i] = a[i + 0xD];
    }
    for (i = 8; i < 11; i++) {
        g_save_name_source[i] = a[i + 0xD];
    }
    for (i = 11; i < 13; i++) {
        g_save_name_source[i] = a[i + 0xE];
    }
    strncpy(g_save_name_title, g_save_name_source, 13);
    strncpy(g_save_name_header, g_save_name_source, 13);
    strncpy(g_save_name_icon, g_save_name_source, 13);
    strncpy(g_save_name_data, g_save_name_source, 13);
    strncpy(g_save_name_data + 0x14, g_save_name_source, 13);
    strncpy(g_save_name_format, g_save_name_source, 13);
}

extern char g_str_save_load_packet[];
extern int MemcardRestoreData(char *, int, int *);
extern void save_reset_slot_ids(void);
extern void STUB_printf(void *);
extern int g_save_record_layout_main[];
extern char g_save_record_layout_slot[];

/* Checks that a loaded save packet has the expected sizes, then restores the global block and the 28 slot blocks from it. Shows an error if the sizes do not match. */
void save_load_packet(int *packet)
{
    int len1 = memcard_GetDataSize(g_save_record_layout_main);
    int len2 = memcard_GetDataSize((int *)g_save_record_layout_slot);
    int size = packet[0];
    int i;

    if (size != len1 || packet[1] != len2) {
        STUB_printf(g_str_save_load_packet);
        return;
    }
    packet = (int *)((char *)packet + 8);
    MemcardRestoreData((char *)packet, 0, g_save_record_layout_main);
    packet = (int *)((char *)packet + size);
    for (i = 0; i < 0x1C; i++) {
        MemcardRestoreData((char *)packet, i, (int *)g_save_record_layout_slot);
        packet = (int *)((char *)packet + len2);
    }
    save_reset_slot_ids();
}

extern int g_save_record_layout_main[];
extern char g_save_record_layout_slot[];
extern int save_pack_records(char *, int, int *);

/* Writes the save packet: the two block sizes, the global block and the 28 slot blocks. */
void save_build_packet(char *packet)
{
    char *out = packet;
    int i = 0;

    *(int *)out = memcard_GetDataSize(g_save_record_layout_main);
    *(int *)(out + 4) = memcard_GetDataSize((int *)g_save_record_layout_slot);
    out += 8;
    out += save_pack_records(out, 0, g_save_record_layout_main);
    for (i = 0; i < 0x1C; i++) {
        out += save_pack_records(out, i, (int *)g_save_record_layout_slot);
    }
}

extern int sceMcInit(void);
extern char g_str_memcard_problem_message[];
extern void STUB_printf(void *);

/* Shows a memory card message when the card check reports a problem. */
void mc_show_message_on_problem(void) {
    if (sceMcInit() != 0)
        STUB_printf(g_str_memcard_problem_message);
}
