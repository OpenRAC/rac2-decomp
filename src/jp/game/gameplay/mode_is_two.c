#include "common.h"

extern unsigned int D_JP_001A7420[] __attribute__((sda));

/* A13-eq-getter-20 freshly exact-verified under family reservation */
unsigned int mode_is_two_jp(void) { return D_JP_001A7420[0] == 0x2; }
