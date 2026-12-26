#include "common.h"
#include "structs/memcard.h"

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataMoreCleanup184Layout {
    unsigned char unknown_00[0x10];
    int selector_10;
    unsigned char unknown_14[0x168];
    int value_17c;
} SDataMoreCleanup184Layout;

extern SDataMoreCleanup184Layout g_memcard_state_on_clear_flags;

extern int g_save_menu_flags_on_clear_flags;

extern int g_save_menu_screen_on_clear_flags;

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataGuardedFlags112Layout {
    unsigned char unknown_00[0x24];
    int word_24;
    unsigned char unknown_28[0x134];
    int mode_15c;
    unsigned char unknown_160[0x4];
    int selected_164;
    unsigned char unknown_168[0x4];
    int extra_16c;
    unsigned char unknown_170[0xc];
    int value_17c;
} SDataGuardedFlags112Layout;

extern SDataGuardedFlags112Layout g_memcard_state_after_check;

extern unsigned int g_save_menu_flags_after_check;

extern int g_save_menu_screen_after_check;

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataRootClear72Layout {
    unsigned char unknown_00[0x8];
    int mode_08;
    unsigned char unknown_0c[0x4];
    int selector_10;
} SDataRootClear72Layout;

extern SDataRootClear72Layout g_memcard_state_on_button_a;

extern int g_save_menu_flags_on_button_a;

extern int g_save_menu_screen_on_button_a;

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataRootClear68Layout {
    unsigned char unknown_00[0x8];
    int mode_08;
    unsigned char unknown_0c[0x4];
    int selector_10;
} SDataRootClear68Layout;

extern SDataRootClear68Layout g_memcard_state_on_button_b;

extern int g_save_menu_flags_on_button_b;

extern int g_save_menu_screen_on_button_b;

/* Save menu screen step: clears two flags, then moves to screen 21, 20, 3 or 1 depending on the other flags and the selection. */
void save_menu_clear_flags_choose_screen(void)
{
    if ((g_save_menu_flags_on_clear_flags & 4) != 0)
        g_save_menu_flags_on_clear_flags &= ~4;
    if ((g_save_menu_flags_on_clear_flags & 2) != 0)
        g_save_menu_flags_on_clear_flags &= ~2;
    if ((g_save_menu_flags_on_clear_flags & 0x80) != 0) {
        g_save_menu_screen_on_clear_flags = 21;
        g_save_menu_flags_on_clear_flags = (g_save_menu_flags_on_clear_flags ^ 0x80) | 0x40;
        return;
    }
    if ((g_save_menu_flags_on_clear_flags & 0x100) != 0) {
        g_save_menu_screen_on_clear_flags = 20;
        g_save_menu_flags_on_clear_flags = (g_save_menu_flags_on_clear_flags ^ 0x100) | 0x40;
        return;
    }
    if (g_memcard_state_on_clear_flags.selector_10 != 0) {
        g_save_menu_screen_on_clear_flags = 3;
        return;
    }
    if (g_memcard_state_on_clear_flags.value_17c != 0)
        g_save_menu_screen_on_clear_flags = 1;
}

extern unsigned int g_save_menu_flags[] __attribute__((sda));
extern int g_save_menu_screen[] __attribute__((sda));

/* Save menu screen step: goes to screen 3 unless the busy flag is set. */
void save_menu_return_if_not_busy(void) {
    if ((g_save_menu_flags[0] & 0x40) == 0)
        g_save_menu_screen[0] = 3;
}

/* Save menu screen step: goes to screen 3 unless the busy flag is set. */
void save_menu_return_if_not_busy_2(void) {
    if ((g_save_menu_flags[0] & 0x40) == 0)
        g_save_menu_screen[0] = 3;
}

extern int g_save_card_result[];

/* Save menu screen step: goes to screen 3 when the first memory card reports a result. */
void save_menu_return_on_card_result(void) {
    if (g_save_card_result[0] != 0)
        g_save_menu_screen[0] = 3;
}

/* Save menu screen step: goes to screen 3 unless the busy flag is set. */
void save_menu_return_if_not_busy_3(void) {
    if ((g_save_menu_flags[0] & 0x40) == 0)
        g_save_menu_screen[0] = 3;
}

/* Save menu screen step: goes to screen 3 unless the busy flag is set. */
void save_menu_return_if_not_busy_4(void) {
    if ((g_save_menu_flags[0] & 0x40) == 0)
        g_save_menu_screen[0] = 3;
}

/* When the memory card is idle, moves the save menu to screen 21 if there is an error, or to screen 1 if everything is fine. */
void save_menu_choose_screen_after_check(void)
{
    if (g_memcard_state_after_check.mode_15c != 2 || g_memcard_state_after_check.selected_164 >= 0)
        return;
    if (g_memcard_state_after_check.extra_16c != 0 || g_memcard_state_after_check.word_24 != 0) {
        g_memcard_state_after_check.value_17c = 0;
        g_save_menu_screen_after_check = 21;
        g_save_menu_flags_after_check |= 0x440u;
        return;
    }
    g_memcard_state_after_check.value_17c = 1;
    g_save_menu_screen_after_check = 1;
}

extern MemoryCardState g_memcard_state;
extern int g_current_game_mode[] __attribute__((sda));
extern int g_current_game_mode_card_idle __attribute__((sda));
extern int request_begin_slot(int, int, unsigned int, unsigned int, unsigned char *);
extern void flag_set_word(void);
/* When the memory card is idle, decides if the save menu should show an error screen, start a save, or ask for confirmation. */
void save_menu_choose_screen_after_card_idle(void)
{
    int nextmode;
    MemoryCardState *state = &g_memcard_state;
    if (state->state == CARD_IDLE && state->job < 0) {
        int mode = state->error;
        if (mode != 0 || state->card[0].result != 0) {
            state->save_requests = 0;
            if (mode != 0) {
                g_save_menu_screen[0] = 21;
                g_save_menu_flags[0] = 0x40;
                if (g_current_game_mode[0] == 0) {
                    request_begin_slot(4, 1, 1, 0, 0);
                    mode = g_current_game_mode_card_idle;
                } else {
                    request_begin_slot(4, 2, 1, 0, 0);
                    mode = g_current_game_mode[0];
                }
                if (mode == 6) flag_set_word();
            } else {
                *(volatile int *)g_save_menu_flags = (*(int *)g_save_menu_flags & ~0x40) | 1;
            }
            nextmode = 2;
        } else {
            nextmode = 1;
            state->save_requests = nextmode;
        }
        g_save_menu_screen[0] = nextmode;
    }
}


/* Save menu screen step: goes to screen 3 unless the selection is -2; a button flag then sends it to screen 5. */
void save_menu_choose_screen_on_button_a(void)
{
    if (g_memcard_state_on_button_a.selector_10 != -2) {
        g_save_menu_screen_on_button_a = 3;
        return;
    }
    if ((g_save_menu_flags_on_button_a & 0x20) != 0) {
        g_save_menu_flags_on_button_a ^= 0x20;
        g_save_menu_screen_on_button_a = 5;
    }
}

/* Save menu screen step: goes to screen 3 when something is selected; a button flag then sends it to screen 12. */
void save_menu_choose_screen_on_button_b(void)
{
    if (g_memcard_state_on_button_b.selector_10 != 0) {
        g_save_menu_screen_on_button_b = 3;
        return;
    }
    if ((g_save_menu_flags_on_button_b & 0x20) != 0) {
        g_save_menu_flags_on_button_b ^= 0x20;
        g_save_menu_screen_on_button_b = 12;
    }
}

extern unsigned char g_save_name_source[];
extern unsigned char g_save_name_title[];
extern unsigned char g_save_name_header[];
extern unsigned char g_save_name_icon[];
extern unsigned char g_save_name_data[];
extern unsigned char g_save_name_format[];
extern char *strncpy(void *, int, int);
/* Builds the save file names from the game ID found in the source data and prepares the six name strings used for the memory card files. */
void save_build_file_names(unsigned char *source)
{
    int i;
    int value = source[0x12];
    if (value == 0x45)
        g_save_name_source[2] = value;
    else if (value == 0x50)
        g_save_name_source[2] = 0x49;
    for (i = 3; i < 7; i++)
        g_save_name_source[i] = source[i + 0xd];
    for (i = 8; i < 11; i++)
        g_save_name_source[i] = source[i + 0xd];
    for (i = 11; i < 13; i++)
        g_save_name_source[i] = source[i + 0xe];
    strncpy(g_save_name_title, (int)g_save_name_source, 13);
    strncpy(g_save_name_header, (int)g_save_name_source, 13);
    strncpy(g_save_name_icon, (int)g_save_name_source, 13);
    strncpy(g_save_name_data, (int)g_save_name_source, 13);
    strncpy(g_save_name_data + 0x14, (int)g_save_name_source, 13);
    strncpy(g_save_name_format, (int)g_save_name_source, 13);
}

extern char g_str_save_load_packet[];
extern int MemcardRestoreData(char *, int, int *);
extern void save_reset_slot_ids(void);
extern void STUB_printf(void *);
extern int g_save_record_layout_main[];
extern char g_save_record_layout_slot[];
extern int memcard_GetDataSize(int *);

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
extern int memcard_GetDataSize(int *);
extern int save_pack_records(char *, int, int *);

/* Writes the save packet: the two block sizes, the global block and the 28 slot blocks. */
void save_build_packet(char *packet)
{
    char *out = packet;
    int i = 0;

    *(int *)(out + 0) = memcard_GetDataSize(g_save_record_layout_main);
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
