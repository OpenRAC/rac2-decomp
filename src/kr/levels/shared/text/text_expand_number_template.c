#include "common.h"
#include "game/gameplay.h"

extern void text_format_number_separators(char *dst, int x, int idx);
extern unsigned char g_display_mode_index_kr MACRO_ADDR;

/* The Korean copy of text_expand_number_template. */
void text_expand_number_template_kr(char *out, char *src, int *nums)
{
    int numbers[10];
    unsigned char digits[32];
    int count;
    int *num_ptr;
    int *table_ptr;
    unsigned char *read_ptr;
    char *write_ptr;
    int copied;
    int next_index;
    int value;

    num_ptr = nums;
    count = 0;
    strncpy((char *)0x70000000, src, 0xFF);

    table_ptr = numbers;
    for (;;) {
        num_ptr += 2;
        value = num_ptr[-2];
        if (value == -1)
            break;
        *table_ptr++ = value;
        count++;
        if (count >= 10)
            break;
    }

    read_ptr = (unsigned char *)0x70000000;
    write_ptr = out;
    next_index = 0;
    while (*read_ptr != 0) {
        if (*read_ptr == '%') {
            if (read_ptr[1] == 'd') {
                value = next_index++;
                read_ptr += 2;
            } else {
                value = read_ptr[1] - '0';
                read_ptr += 3;
            }
            text_format_number_separators(digits, numbers[value], g_display_mode_index_kr);
            copied = 0;
            if (*digits != 0) {
                while (digits[copied] != 0 && copied < 32) {
                    *write_ptr = digits[copied];
                    copied++;
                    write_ptr++;
                }
            }
            *write_ptr = 0;
        } else {
            /* A Korean letter has two bytes. */
            int has_two_bytes = *read_ptr >= 0xFC;

            *write_ptr = *read_ptr;
            write_ptr++;
            read_ptr++;
            if (has_two_bytes)
                *write_ptr++ = *read_ptr++;
        }
    }
    *write_ptr = 0;
}
