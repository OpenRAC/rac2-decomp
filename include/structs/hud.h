#ifndef STRUCTS_HUD_H
#define STRUCTS_HUD_H

#include "common.h"

/* From rac1-decomp (include/structs/hud.h, GPL-3.0): only what the code here uses. */

#define HUD_NO_ICON 0xFFFF /* ends hud_icon_table; as the icon of an element: none */

/* HudElement.anchor: where x and y are on the element, and the side of the screen it slides in from. With
   HUD_ANCHOR_BOTTOM y is still the upper edge. */
enum HudAnchor {
    HUD_ANCHOR_TOP = 1,
    HUD_ANCHOR_BOTTOM = 2,
    HUD_ANCHOR_LEFT = 4,
    HUD_ANCHOR_RIGHT = 8 /* without left and right, or top and bottom: the middle */
};

/* An icon: count frames from first_frame on in HudState.frames. */
typedef struct HudIcon {
    u16 id; /* HUD_NO_ICON ends the table */
    u16 count;
    u16 first_frame;
    u8 mode;        /* enum HudIconMode */
    u8 frame_ticks; /* how long each frame shows */
} HudIcon;

/* The moving icon of an element. */
typedef struct HudIconAnim {
    s16 icon; /* row of HudState.icons */
    u8 mode; /* enum HudIconMode */
    u8 pad03;
    s32 frame; /* 0x04 the frame that shows now */
    s16 x_offset; /* 0x08 added to the place of the picture */
    s16 y_offset;
    s32 start; /* 0x0C level_frame_count when it started */
} HudIconAnim;

typedef void (*HudElementFunc)(struct HudElement *);

typedef struct HudElement {
    s32 icon; /* 0x00 id of the icon */
    s32 flags; /* 0x04 HUD_KEEP_VISIBLE, HUD_SWAP_AT_ONCE */
    s32 max; /* 0x08 highest number it shows */
    s32 *value; /* 0x0C the number it shows; 0 for none */
    HudElementFunc init; /* 0x10 */
    HudElementFunc update; /* 0x14 */
    HudElementFunc draw; /* 0x18 */
    u8 pad1C[4];
    /* What it shows next, once the old one is gone. */
    s32 next_icon; /* 0x20 */
    s32 next_flags; /* 0x24 */
    s32 next_max; /* 0x28 */
    s32 *next_value; /* 0x2C */
    HudElementFunc next_init; /* 0x30 */
    HudElementFunc next_update; /* 0x34 */
    HudElementFunc next_draw; /* 0x38 */
    u8 pad3C[4];
    HudIconAnim anim; /* 0x40 */
    s32 x; /* 0x50 */
    s32 y; /* 0x54 */
    s32 w; /* 0x58 */
    s32 h; /* 0x5C */
    s32 anchor; /* 0x60 enum HudAnchor */
    s32 id; /* 0x64 what show_hud_element returned for it */
    s32 pending; /* 0x68 the next one waits */
    s32 slide; /* 0x6C HUD_SLIDE_HIDDEN to 30 */
    u8 fade[4]; /* 0x70 steps of its own fades: 0 the panel, 1 the text, 2 the state of
                   the trick text, 3 counts steps for a counter */
    s32 shown; /* 0x74 the number on the screen; moves toward target */
    s32 target; /* 0x78 */
    s32 timer; /* 0x7C frames until it hides */
    void *data; /* 0x80 for the functions of this element */
    u8 pad84[12];
} HudElement;

#endif /* STRUCTS_HUD_H */
