#include "common.h"
#include "structs.h"
#include <stdarg.h>

 /* "e%d" */
extern void *g_printf_putc_callback;

/* The print core: walks fmt with the va_list, writing through the hook
   g_printf_putc_callback, and returns the count. */
extern int printf_format_to_hook(const char *, va_list);

extern void tty_putchar_deci2();

/* rac1-decomp src/core/00119D88.c: func_0011A6C8 */
/* Prints formatted text to the debug console and returns how many characters were printed. */
int printf_to_deci2_console(const char *fmt, ...) {
    va_list ap;
    void *saved = g_printf_putc_callback;
    int ret;

    g_printf_putc_callback = (void *)tty_putchar_deci2;
    va_start(ap, fmt);
    ret = printf_format_to_hook(fmt, ap);
    va_end(ap);
    g_printf_putc_callback = saved;
    return ret;
}
