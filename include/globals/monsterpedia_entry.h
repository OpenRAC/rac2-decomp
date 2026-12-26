#ifndef GLOBALS_MONSTERPEDIA_ENTRY_H
#define GLOBALS_MONSTERPEDIA_ENTRY_H
#include "common.h"

/* One entry of g_monsterpedia_entries: class, name, text, size, planet and four bars of each monster. */
typedef struct MonsterpediaEntry {
    /* 0x000 */ s16 ids[4];
    /* 0x008 */ s16 name;
    /* 0x00A */ s16 unk_00A;
    /* 0x00C */ s16 description;
    /* 0x00E */ s16 detail;
    /* 0x010 */ s16 stats[4];
} MonsterpediaEntry;

#endif
