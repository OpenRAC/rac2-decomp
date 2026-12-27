#ifndef STRUCTS_GAMEPLAY_UPDATE_ITEM_STATUS_HUD_H
#define STRUCTS_GAMEPLAY_UPDATE_ITEM_STATUS_HUD_H

#include "common.h"
#include "structs/ui.h"

typedef union {
    u32 word;
    unsigned char bytes[4];
} UIColor;

typedef struct {
    MenuSlot *slots;
} MenuSlots;

typedef struct {
    UiSprite ammoDigits[2];
    UiSprite ammoBar;
    char ammoText[0x1C];
    UiBar ammoIcon;
    char padAmmoIcon[0x10];
    UiIcon selectedIcon;
    UiSprite boltDigits[2];
    char boltText[0xB0];
    int *boltCount;
    UiSprite background;
    UiSprite alphaSource;
    UiSprite slotColors[8];
    UiSprite prompt;
    UiIcon slots[8];
    char pad7E4[4];
    char meter[0x404];
    UiKeyframes hideWidgets[6];
    UiMorph ammoWidgets[3];
    UiKeyframes middleWidget;
    UiMorph endAmmoWidget;
    UiMorph boltWidgets[4];
    char pad1444[8];
    UiKeyframes warningWidgets[2];
    int ammo, maxAmmo, ammoTimer, ammoHidden, boltTimer, boltHidden;
    int hideTimer, hidden, selectionMode, selected, boltMode, alternateBolts;
} Hud;

#endif
