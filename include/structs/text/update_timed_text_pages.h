#ifndef STRUCTS_TEXT_UPDATE_TIMED_TEXT_PAGES_H
#define STRUCTS_TEXT_UPDATE_TIMED_TEXT_PAGES_H

#include "common.h"

/* Prototype evidence (Sep 4/Sep 7 2003 builds): function is
 * the timed text/credits page controller in gui/game_menu.cpp.
 * Entry starts at 0x002DC3D0 (848 bytes), resetting timer dispatch.
 */
typedef struct {
    char pad[0x1c0];
    u64 held;
} InputC3;

typedef struct {
    char pad[0x14];
    u8 *owner;
    int next;
    char pad1[0xec-0x1c];
    int mode;
    char pad2[0x134-0xf0];
    int active;
} CtxC3;

/* A timed text page: each state shows a text for a while, scrolls it, then waits. */
typedef struct {
    char pad00[0x34];
    int text;     /* 0x34: a text id or an address */
    char pad38[4];
    int scroll;   /* 0x3C */
    int timer;    /* 0x40 */
    char pad44[0x50 - 0x44];
    int state;    /* 0x50 */
    int done;     /* 0x54: cleared and tested here, set elsewhere */
} PageC3;

#endif
