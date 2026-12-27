#ifndef STRUCTS_HUD_H
#define STRUCTS_HUD_H

#include "common.h"

/* From rac1-decomp (include/structs/hud.h, GPL-3.0): only what the code here uses. */

#define HUD_NO_ICON 0xFFFF /* ends hud_icon_table; as the icon of an element: none */

#define HUD_ELEMENT_COUNT 13

/* HudElement.slide goes from HUD_SLIDE_HIDDEN up while the element is shown. */
#define HUD_SLIDE_HIDDEN (-6)
#define HUD_SLIDE_SHOWN 24
#define HUD_SLIDE_MAX 30

/* The first argument of hud_set_slot_contents: the element, and its flags (HudElement.flags). */
#define HUD_SLOT_BITS 0xF
#define HUD_FLAG_BITS 0xFFF0
#define HUD_KEEP_VISIBLE 0x10 /* its timer does not run out */
#define HUD_SWAP_AT_ONCE 0x20 /* set in the old and the new flags: no sliding out between the two */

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

/* One picture: the rows of g_hud_palettes (colours) and g_hud_images (pixels) it uses. */
typedef struct HudFrame {
    s16 palette;
    s16 image;
} HudFrame;

/* The top bit of HudTexture.data. */
#define HUD_NOT_LOADED 0x80000000

/* Pixels or colours of a HUD picture. */
typedef struct HudTexture {
    u32 data;     /* address; the top bit is set until its bank is loaded (link_hud_bank) */
    u16 gs_block; /* where it is in GS memory, 0 when it is not there */
    u8 width_log2;
    u8 height_log2;
} HudTexture;

/* The head of the HUD file. The pictures come in banks that are loaded one by one; the ends tables say before which row
   each bank ends. */
#define HUD_BANK_COUNT 8
typedef struct HudFileHeader {
    u8 pad00[4];
    s32 icons_offset; /* 0x04 from the start of the file */
    s32 frames_offset;
    s32 palettes_offset;
    s32 images_offset;
    s32 palette_ends[HUD_BANK_COUNT]; /* 0x14 */
    s32 image_ends[HUD_BANK_COUNT]; /* 0x34 */
    s32 bank_size[HUD_BANK_COUNT]; /* 0x54: 0 when the file does not have the bank */
    s32 bank_address[HUD_BANK_COUNT]; /* 0x74: 0 when the bank is not loaded */
    s32 bank_packed[HUD_BANK_COUNT]; /* 0x94: where the packed bank is kept */
} HudFileHeader;

/* The HUD file and the tables in it, as hud_load_banks sets them. */
typedef struct HudFile {
    HudFileHeader *header;
    HudIcon *icons;
    HudFrame *frames;
    HudTexture *images;
    HudTexture *palettes;
} HudFile;

/* State of the HUD (g_hud_state). Its words also have names of their own. */
typedef struct HudState {
    s32 next_id; /* 0x00: id the next element gets */
    s32 keep_all_visible; /* 0x04: no element hides */
    s32 pad_08; /* 0x08 */
    s32 z; /* 0x0C: depth that the pictures are drawn at */
    s32 heap_next; /* 0x10: hud_alloc_mem gives memory from here */
    s32 heap_end; /* 0x14 */
    HudFileHeader *header; /* 0x18 */
    HudIcon *icons; /* 0x1C */
    HudFrame *frames; /* 0x20 */
    HudTexture *images; /* 0x24 */
    HudTexture *palettes; /* 0x28 */
} HudState;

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

struct HudElement;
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

/* A place in the ring to choose a weapon or a command from. The places are numbered clockwise from the top. */
typedef struct HudRingSlot {
    s32 icon; /* 0: nothing here */
    s32 icon_frame;
    s32 left; /* 0x08: the slot that each arrow button goes to */
    s32 right;
    s32 up;
    s32 down;
    s32 choice; /* 0x18: the item, or the command */
} HudRingSlot;

/* HudElement.target of a ring: a countdown of 30 ticks, then this. It is there at once when the stick is in the middle
   or an arrow is pressed. */
#define HUD_RING_READY 0x10000FF

#endif /* STRUCTS_HUD_H */
