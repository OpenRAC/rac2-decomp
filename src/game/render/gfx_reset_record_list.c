#include "common.h"

typedef struct {
    char pad0[0x14];
    unsigned short unk14;
    unsigned short unk16;
    char pad18[7];
    unsigned char unk1F;
} GfxRecordListRecord;

extern GfxRecordListRecord *g_record_list_start;
extern GfxRecordListRecord *g_record_list_end;
extern int g_record_list_start_value __attribute__((nosda));
extern int g_level_value_word_any;
extern int g_level_zero_word_first_any;
extern int g_level_zero_word_second_any;
extern int g_level_zero_word_third_any __attribute__((sda));

/* Resets a list of records: clears the counters and sets every record back to its empty values. */
void gfx_reset_record_list(void)
{
    GfxRecordListRecord *entry = g_record_list_start;
    int start_value = g_record_list_start_value;
    GfxRecordListRecord *end = g_record_list_end;

    g_level_value_word_any = start_value;
    g_level_zero_word_first_any = 0;
    g_level_zero_word_second_any = 0;
    g_level_zero_word_third_any = 0;

    if (entry == end)
        return;

    do {
        entry->unk16 = 0;
        entry->unk14 = 0xFFFF;
        entry->unk1F = 0xFF;
        entry++;
    } while (entry != g_record_list_end);
}
