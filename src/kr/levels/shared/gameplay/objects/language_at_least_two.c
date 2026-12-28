#include "common.h"

/* func_KR_L02_00403990, v2.00's own: no v1.01 twin. Tests the language index. */
extern unsigned char g_language MACRO_ADDR;

int language_at_least_two_kr(void) {
    return g_language >= 2;
}
