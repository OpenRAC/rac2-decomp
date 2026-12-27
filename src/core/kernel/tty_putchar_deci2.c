#include "common.h"
#include "structs.h"
#include <stdarg.h>

extern void deci2_close_channel(char *);

extern int deci2_buffered_byte_count;

extern char deci2_output_buffer[];

extern void tty_putchar_deci2();

extern int kputchar();

extern int kputchar(int c);

extern void printf_formatted(const char *, ...);

/* The print core: walks fmt with the va_list, writing through the hook
   g_printf_putc_callback, and returns the count. */
extern int printf_format_to_hook(const char *, va_list);

/* rac1-decomp src/core/00119D88.c: func_00119DC0 */
/* deci2Putchar (libkernl.a:kprintf.o): the kprintf hook used for the
   deci2 debug console. Buffers characters into deci2_output_buffer (a 0x80-byte
   line buffer) counted by deci2_buffered_byte_count, flushing (deci2_close_channel) and
   resetting the count once it reaches 0x7E; on '\n' it also flushes
   immediately (appending the '\n' first) instead of just buffering it. */
void tty_putchar_deci2(int c) {
    int count = deci2_buffered_byte_count;

    if (count >= 0x7E) {
        deci2_buffered_byte_count = 0;
        deci2_output_buffer[0x7F] = 0;
        deci2_close_channel(deci2_output_buffer);
        count = deci2_buffered_byte_count;
    }
    if (c == 0xA) {
        deci2_buffered_byte_count = 0;
        deci2_output_buffer[count] = c;
        deci2_output_buffer[count + 1] = 0;
        deci2_close_channel(deci2_output_buffer);
    } else {
        deci2_buffered_byte_count = count + 1;
        deci2_output_buffer[count] = c;
    }
}

/* rac1-decomp src/core/00119D88.c: func_00119E70 */
/* serialPutchar (libkernl.a:kprintf.o): the printf hook used when going to
   the serial port. '\n' is expanded to a CR/LF pair (write '\r' then the
   original character); anything else is written as-is via kputchar. */
void tty_putchar_serial_crlf(int c) {
    if (c == 0xA) {
        kputchar(0xD);
        kputchar(0xA);
    } else {
        kputchar(c);
    }
}

/* rac1-decomp src/core/00119D88.c: func_00119EA8 (kprintf float helper). */
/* Turns the raw bits of a double into a whole number for printing, using only its top digits. */
int printf_double_to_digits(unsigned long bits) {
    long exponent = (long)((bits << 1) >> 53);
    exponent -= 1075;
    if (exponent < -53) return 0;
    if (exponent >= 13) return 9999;
    bits = (bits << 12) >> 12;
    bits |= 1UL << 52;
    if (exponent < 0) {
        exponent = -exponent;
        bits >>= (int)(exponent - 2);
        if ((bits & 3) == 3) bits = (bits >> 2) + 1;
        else bits >>= 2;
    } else {
        bits <<= (int)exponent;
    }
    return bits;
}

extern void (*g_printf_putc_callback_A0A0[])(s32) __asm__("D_00134698");

/* rac1-decomp src/core/00119D88.c: func_0011C1F8 */
/* Prints text with %d %u %x %o %c %s %f style codes, one character at a time, through the output hook. */
int printf_format_to_hook(const char *fmt, va_list ap) {
    char buf[32];
    char *pad_start;
    char *cursor;
    s32 length_mod;
    s32 width;
    unsigned long digit;
    u8 ch;
    char next_char;
    s64 value;
    s32 was_enabled;

    was_enabled = DIntr();
    for (; *fmt != 0; fmt++) {
        cursor = (char *)fmt;
        pad_start = 0;
        length_mod = 0;
        if (*fmt == '%') {
        again:
            fmt++;
            switch ((char)(*fmt - '0')) {
            case 0:
                width = fmt[1] - '0';
                next_char = fmt[2];
                if ((u8)width < 10) {
                    if ((u32)(next_char - '0') < 10) {
                        width = width * 10 + (next_char - '0');
                        fmt += 2;
                        if (width >= 32) {
                            width = 31;
                        }
                    } else {
                        fmt += 1;
                    }
                    pad_start = &buf[31 - width];
                    while (width > 0) {
                        buf[31 - width] = '0';
                        width--;
                    }
                }
                goto again;
            case 'l' - '0':
                length_mod = 'l';
                goto again;
            case 'h' - '0':
                length_mod = 'h';
                goto again;
            case 'o' - '0':
                if (length_mod == 'l') {
                    value = (ap += 8, *(s64 *)(ap - 8));
                } else if (length_mod == 'h') {
                    value = (ap += 8, *(u16 *)(ap - 8));
                } else {
                    value = (ap += 8, *(u32 *)(ap - 8));
                }
                cursor = &buf[31];
                *cursor = 0;
                if (value == 0) {
                    *--cursor = '0';
                } else {
                    do {
                        *--cursor = (value & 7) + '0';
                        value = (u64)value >> 3;
                    } while (value != 0);
                }
                if (pad_start != 0 && pad_start < cursor) {
                    cursor = pad_start;
                }
                while (*cursor != 0) {
                    g_printf_putc_callback_A0A0[0](*cursor++);
                }
                break;
            case 'x' - '0':
                if (length_mod == 'l') {
                    value = (ap += 8, *(s64 *)(ap - 8));
                } else if (length_mod == 'h') {
                    value = (ap += 8, *(u16 *)(ap - 8));
                } else {
                    value = (ap += 8, *(u32 *)(ap - 8));
                }
                cursor = &buf[31];
                *cursor = 0;
                if (value == 0) {
                    *--cursor = '0';
                } else {
                    do {
                        digit = value & 0xF;
                        if (digit < 10) {
                            *--cursor = digit + '0';
                        } else {
                            *--cursor = digit + 'a' - 10;
                        }
                        value = (u64)value >> 4;
                    } while (value != 0);
                }
                if (pad_start != 0 && pad_start < cursor) {
                    cursor = pad_start;
                }
                while (*cursor != 0) {
                    g_printf_putc_callback_A0A0[0](*cursor++);
                }
                break;
            case 'd' - '0':
                if (length_mod == 'l') {
                    value = (ap += 8, *(s64 *)(ap - 8));
                } else if (length_mod == 'h') {
                    value = (ap += 8, *(s16 *)(ap - 8));
                } else {
                    value = (ap += 8, *(s32 *)(ap - 8));
                }
                cursor = &buf[31];
                *cursor = 0;
                if (value == 0) {
                    *--cursor = '0';
                } else {
                    if (value < 0) {
                        value = -value;
                        g_printf_putc_callback_A0A0[0]('-');
                    }
                    while (value != 0) {
                        *--cursor = value % 10 + '0';
                        value = value / 10;
                    }
                }
                if (pad_start != 0 && pad_start < cursor) {
                    cursor = pad_start;
                }
                while (*cursor != 0) {
                    g_printf_putc_callback_A0A0[0](*cursor++);
                }
                break;
            case 'u' - '0':
                if (length_mod == 'l') {
                    value = (ap += 8, *(s64 *)(ap - 8));
                } else if (length_mod == 'h') {
                    value = (ap += 8, *(u16 *)(ap - 8));
                } else {
                    value = (ap += 8, *(u32 *)(ap - 8));
                }
                cursor = &buf[31];
                *cursor = 0;
                if (value == 0) {
                    *--cursor = '0';
                } else {
                    do {
                        *--cursor = (u64)value % 10 + '0';
                        value = (u64)value / 10;
                    } while (value != 0);
                }
                if (pad_start != 0 && pad_start < cursor) {
                    cursor = pad_start;
                }
                while (*cursor != 0) {
                    g_printf_putc_callback_A0A0[0](*cursor++);
                }
                break;
            case 'e' - '0':
            case 'f' - '0': {
                f32 float_value = (ap += 8, *(f32 *)(ap - 8));
                if (float_value == 0.0f) {
                    g_printf_putc_callback_A0A0[0]('0');
                } else {
                    printf_float_exponent(float_value);
                }
            } break;
            case 's' - '0': {
                char *string = (ap += 8, *(char * *)(ap - 8));
                if (*string == 0) {
                    g_printf_putc_callback_A0A0[0]('(');
                    g_printf_putc_callback_A0A0[0]('n');
                    g_printf_putc_callback_A0A0[0]('u');
                    g_printf_putc_callback_A0A0[0]('l');
                    g_printf_putc_callback_A0A0[0]('l');
                    g_printf_putc_callback_A0A0[0](')');
                } else {
                    cursor = string;
                    if (*cursor != 0) {
                        do {
                            g_printf_putc_callback_A0A0[0](*cursor++);
                        } while (*cursor != 0);
                    }
                }
                break;
            }
            case 'c' - '0':
                value = (ap += 8, *(char *)(ap - 8));
                g_printf_putc_callback_A0A0[0](value);
                break;
            default:
                break;
            }
        } else {
            g_printf_putc_callback_A0A0[0](*fmt);
        }
    }
    if (was_enabled != 0) {
        EIntr();
    }
}

/* rac1-decomp src/core/00119D88.c: func_0011A690 */
/*
 * A real varargs forwarder: va_start, hand fmt and the va_list to
 * printf_format_to_hook, va_end. Its frame is printf's (printf, also
 * 2.9-ee): $ra at 0 and the $5-$11 save area at 0x58, which is where ap
 * points. Exact under 2.9-ee; under the game's 2.95.3 a varargs
 * definition also spills $f12-$f18 (SIZE 72/56), which is why this was
 * once a hand-built `long args[16]` forwarder (13/56).
 */
void printf_formatted(const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    printf_format_to_hook(fmt, ap);
    va_end(ap);
}
