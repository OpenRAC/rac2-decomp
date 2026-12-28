#include "common.h"

/* language_at_least_two_jp: no USA v1.01 twin. Tests the language index. */
extern unsigned char g_language MACRO_ADDR;

int language_at_least_two_jp(void) {
    return g_language >= 2;
}
