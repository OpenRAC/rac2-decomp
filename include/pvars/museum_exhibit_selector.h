#ifndef PVARS_MUSEUM_EXHIBIT_SELECTOR_H
#define PVARS_MUSEUM_EXHIBIT_SELECTOR_H

#include "common.h"

/*
 * Class 4878.
 * Its update: museum_exhibit_selector_update.
 */
typedef struct MuseumExhibitSelectorVars {
    /* 0x000 */ u8 pad_000[0xF8];
    /* 0x0F8 */ s32 exhibit;
    /* 0x0FC */ u8 pad_0FC[0x28];
    /* 0x124 */ s32 selected_exhibit;
    /* 0x128 */ u8 pad_128[0x18];
    /* 0x140 */ s32 cuboid_index;
    /* 0x144 */ s32 slot;
    /* 0x148 */ u8 pad_148[0x8];
} MuseumExhibitSelectorVars;

typedef char MuseumExhibitSelectorVarsSizeCheck[(sizeof(MuseumExhibitSelectorVars) == 0x150) ? 1 : -1];

#endif /* PVARS_MUSEUM_EXHIBIT_SELECTOR_H */
