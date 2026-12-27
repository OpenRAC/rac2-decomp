#include "common.h"
#include "structs.h"

extern signed char RomNameStateData[];

extern char *console_get_rom_version(void);

extern short t10k_time_zone NOT_SDA;

extern unsigned char t10k_summer_time_setting[];


extern int clock_decimal_to_bcd_byte(int);

extern int clock_bcd_to_decimal_byte(int);

/* rac1-decomp src/core/0012CC90.c: func_0012D340 */
/* Checks whether this console is the kind that reports itself with a T in the ROM version. */
int console_is_tool(void) {
    if (RomNameStateData[0] == 0) {
        console_get_rom_version();
    }
    return RomNameStateData[4] == 0x54;
}

extern unsigned char g_console_region NOT_SDA;

extern void GetOsdConfigParam(unsigned int *);

/* Gets the console region number from stored data or from the hardware. */
int console_get_region(void) {
    unsigned int local;

    if (console_is_tool() != 0) {
        return g_console_region;
    }
    GetOsdConfigParam(&local);
    return (local >> 1) & 3;
}

/* rac1-decomp src/core/0012CC90.c: func_0012D3F0 */
/* `r` assigned in both arms and returned once: a direct `return
   t10k_time_zone;` loads straight into $v0 and moves the address to $v1. */
/* Gets the console model or version number. */
int console_get_model_id(void) {
    unsigned int local;
    unsigned int bits;
    int r;

    if (console_is_tool() != 0) {
        r = t10k_time_zone;
    } else {
        GetOsdConfigParam(&local);
        bits = (local >> 13) & 7;
        if (bits == 0) {
            r = 0x21C;
        } else {
            r = (int)local >> 21;
        }
    }
    return r;
}

/* rac1-decomp src/core/0012CC90.c: func_0012D448 */
/* One return, and GetOsdConfigParam2 returns int. */
/* Gets a single on/off flag from the console hardware info. */
int console_get_info_flag(void) {
    unsigned char buf[16];
    int r;

    if (console_is_tool() != 0) {
        r = t10k_summer_time_setting[0];
    } else {
        GetOsdConfigParam(buf);
        if (((*(unsigned int *)buf >> 13) & 7) == 0) {
            r = 0;
        } else {
            GetOsdConfigParam2(buf + 4, 1, 1);
            r = (buf[4] >> 4) & 1;
        }
    }
    return r;
}

/* rac1-decomp src/core/0012CC90.c: func_0012D4B0 */
/* Turns a normal number (0-99) into a BCD byte. */
int clock_decimal_to_bcd_byte(int value) {
    unsigned int v = value & 0xFF;
    return ((v / 10) * 6 + v) & 0xFF;
}

/* rac1-decomp src/core/0012CC90.c: func_0012D4E0 */
/*
 * REVERTED (size mismatch: ours 28 bytes, retail 32). Semantics certain
 * -- BCD byte to binary:
 *
 *   int clock_bcd_to_decimal_byte(int arg0) {
 *       unsigned int v = arg0 & 0xFF;
 *       return (v - (v >> 4) * 6) & 0xFF;
 *   }
 *
 * (`unsigned` matters: it gives retail's `srl`, not `sra`.) Everything
 * matches except the multiply: retail uses the generic two-operand
 * `mult $0,$3,$4` followed by `mflo $3`, while this compiler uses the
 * EE three-operand `mult $v1,$v1,$a0` which writes the result directly
 * and needs no mflo -- one instruction fewer, hence 4 bytes short. That
 * is an ISA/codegen choice, not something the source can steer.
 */
/* BCD byte to binary. The product goes through an unsigned char: combine
   folds the multiply into that narrowing copy and re-recognises it as the
   generic LO-destination multiply, which is retail's `mult $0,a,b` +
   `mflo` (the plain int form picks the R5900 three-operand mult). */
/* The product goes through an unsigned char local: that gives retail's
   generic mult $0 + mflo instead of the three-operand mult. */
/* Turns a BCD byte into a normal number. */
int clock_bcd_to_decimal_byte(int bcd) {
    unsigned char v = bcd;
    unsigned char t = (v >> 4) * 6;
    return (unsigned char)(v - t);
}
