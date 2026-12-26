#ifndef CORE_GS_GS_ENV_H
#define CORE_GS_GS_ENV_H

#include "common.h"

/* From rac1-decomp (include/core/gs/gs_env.h, GPL-3.0): only what the code here uses. */

/* sceGifTag */
typedef struct {
    unsigned long NLOOP : 15;
    unsigned long EOP : 1;
    unsigned long pad16 : 30;
    unsigned long PRE : 1;
    unsigned long PRIM : 11;
    unsigned long FLG : 2;
    unsigned long NREG : 4;
    unsigned long REGS0 : 4;
    unsigned long REGS1 : 4;
    unsigned long REGS2 : 4;
    unsigned long REGS3 : 4;
    unsigned long REGS4 : 4;
    unsigned long REGS5 : 4;
    unsigned long REGS6 : 4;
    unsigned long REGS7 : 4;
    unsigned long REGS8 : 4;
    unsigned long REGS9 : 4;
    unsigned long REGS10 : 4;
    unsigned long REGS11 : 4;
    unsigned long REGS12 : 4;
    unsigned long REGS13 : 4;
    unsigned long REGS14 : 4;
    unsigned long REGS15 : 4;
} GsGifTag __attribute__((aligned(16)));

/* sceGsBitbltbuf */
typedef struct {
    unsigned long SBP : 14;
    unsigned long pad14 : 2;
    unsigned long SBW : 6;
    unsigned long pad22 : 2;
    unsigned long SPSM : 6;
    unsigned long pad30 : 2;
    unsigned long DBP : 14;
    unsigned long pad46 : 2;
    unsigned long DBW : 6;
    unsigned long pad54 : 2;
    unsigned long DPSM : 6;
    unsigned long pad62 : 2;
} GsBitbltbuf;

/* sceGsTrxreg */
typedef struct {
    unsigned long RRW : 12;
    unsigned long pad12 : 20;
    unsigned long RRH : 12;
    unsigned long pad44 : 20;
} GsTrxreg;

/* sceGsStoreImage: the packet that asks the GS for an image */
typedef struct {
    unsigned int vifcode[4]; /* 0x00 */
    GsGifTag giftag; /* 0x10 */
    GsBitbltbuf bitbltbuf; /* 0x20 */
    long bitbltbufaddr;
    unsigned long trxpos; /* 0x30 */
    long trxposaddr;
    GsTrxreg trxreg; /* 0x40 */
    long trxregaddr;
    unsigned long finish; /* 0x50 */
    long finishaddr;
    unsigned long trxdir; /* 0x60 */
    long trxdiraddr;
} GsStoreImage __attribute__((aligned(16)));

#endif /* CORE_GS_GS_ENV_H */
