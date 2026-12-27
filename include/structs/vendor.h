#ifndef STRUCTS_VENDOR_H
#define STRUCTS_VENDOR_H

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

struct Moby;

/*
 * The vendor: g_vendor_menu_state. It sells weapons and ammo, and with other rows also armor, the
 * weapon mods of Slim Cognito and the parts of the ship. Most names are rac1-decomp's
 * (include/structs/vendor.h, GPL-3.0); the offsets are RAC2's own.
 */

/* VendorState.mode */
enum VendorMode {
    VENDOR_WEAPONS = 0, /* and ammo; also the Gadgetron vendor */
    VENDOR_MODS = 1, /* Slim Cognito */
    VENDOR_SHIP_PARTS = 2,
    VENDOR_ARMOR = 3
};

/* VendorState.special_step: on the two cards it looks for a saved game of the first Ratchet & Clank, whose
   weapons are free at the Gadgetron vendor. */
enum VendorSpecialStep {
    VENDOR_FIRST_CARD = 1,
    VENDOR_LOOK_AT_CARD_1 = 2,
    VENDOR_CARD_1_DONE = 3,
    VENDOR_SECOND_CARD = 4,
    VENDOR_CARD_2_DONE = 5,
    VENDOR_CARDS_IDLE = 6
};

/* VendorState.buy_step */
enum VendorBuyStep {
    VENDOR_BUY_ASK = 0, /* counts how many the hero can pay */
    VENDOR_BUY_WAIT = 2, /* for the answer; left and right change the count */
    VENDOR_BUY_DO = 4
};

/* A row of VENDOR_WEAPONS. */
typedef struct VendorItemRow {
    /* 0x00 */ s32 item; /* ITEM_... */
    /* 0x04 */ s32 is_ammo; /* 1: ammo for it, 0: the item itself */
    /* 0x08 */ s32 oclass; /* of its moby: DiscHeldItem.oclass */
    /* 0x0C */ s32 unk_0C; /* from g_vendor_price_table; the real price is in the weapon table */
    /* 0x10 */ s32 is_free; /* Gadgetron vendor: it was bought in the first Ratchet & Clank */
    /* 0x14 */ s32 is_upgrade; /* the mega version */
} VendorItemRow;

/* A row of VENDOR_ARMOR. */
typedef struct VendorArmorRow {
    /* 0x0 */ s32 text;
    /* 0x4 */ s32 price;
    /* 0x8 */ s32 armor; /* 0 to 4 */
} VendorArmorRow;

/* A row of VENDOR_MODS. */
typedef struct VendorModRow {
    /* 0x0 */ s32 mod; /* 0 to 2 */
    /* 0x4 */ s32 item; /* the weapon that gets it */
    /* 0x8 */ s32 price;
    /* 0xC */ s32 oclass; /* of the moby of the weapon: DiscHeldItem.oclass */
} VendorModRow;

/* A row of VENDOR_SHIP_PARTS. */
typedef struct VendorShipRow {
    /* 0x00 */ s32 icon_frame;
    /* 0x04 */ s32 price;
    /* 0x08 */ s32 mask; /* the bits of the part in g_ship_parts_shown */
    /* 0x0C */ s32 bits; /* what they become */
    /* 0x10 */ s32 part; /* row of g_ship_items_l00 */
    /* 0x14 */ char *name;
    /* 0x18 */ s32 text; /* what it is */
} VendorShipRow;

typedef union VendorRows {
    VendorItemRow items[64];
    VendorArmorRow armor[128];
    VendorModRow mods[96];
    VendorShipRow ship_parts[54];
} VendorRows;

typedef struct VendorState {
    /* 0x000 */ s32 step;
    /* 0x004 */ s32 timer;
    /* 0x008 */ s32 draw_ready; /* the copy of the screen and the mobys are there */
    /* 0x00C */ s32 draw_wanted;
    /* 0x010 */ s32 screen_copy; /* the level behind the vendor */
    /* 0x014 */ s32 memory;
    /* 0x018 */ s32 unk_018;
    /* 0x01C */ s32 file; /* where the moby of the chosen item is read to */
    /* 0x020 */ s32 anim_buffers[2];
    /* 0x028 */ struct Moby *moby; /* the vendor itself */
    /* 0x02C */ Moby *models; /* what turns on the screen: the item, the hero with an armor, the parts of the ship */
    /* 0x030 */ s32 unk_030;
    /* 0x034 */ s32 model_count;
    /* 0x038 */ s32 special_step; /* enum VendorSpecialStep */
    /* 0x03C */ char *text;
    /* 0x040 */ u8 pad_040[0x4];
    /* 0x044 */ s32 voice_language;
    /* 0x048 */ s32 unk_048;
    /* 0x04C */ s32 ship_look; /* g_ship_parts_shown with the chosen part */
    /* 0x050 */ s32 mode; /* enum VendorMode */
    /* 0x054 */ s32 chosen_models[2]; /* the chosen part of the ship, left and right */
    /* 0x05C */ u8 pad_05C[0x4];
    /* 0x060 */ s32 is_portable; /* opened without a vendor: it makes one for the time */
    /* 0x064 */ s32 text_scroll; /* a text wider than its box moves by */
    /* 0x068 */ s32 bought_item; /* -1: none */
    /* 0x06C */ s32 row_scroll; /* how far the row of items still has to move */
    /* 0x070 */ s32 file_row; /* the row that file was read for */
    /* 0x074 */ u8 pad_074[0x4];
    /* 0x078 */ s32 ammo_hud; /* HUD element, -1: none */
    /* 0x07C */ s32 bolts_hud;
    /* 0x080 */ s32 selected; /* row */
    /* 0x084 */ s32 buy_step; /* enum VendorBuyStep */
    /* 0x088 */ s32 models_ready;
    /* 0x08C */ s32 file_wanted; /* the disc still reads */
    /* 0x090 */ s32 change_step; /* 1 or 3: the models leave for the ones of the new row */
    /* 0x094 */ s32 model_alpha;
    /* 0x098 */ f32 model_scale;
    /* 0x09C */ s32 is_model_bound;
    /* 0x0A0 */ s32 old_held_item; /* the held item file that was loaded before */
    /* 0x0A4 */ s32 stick_turn_timer;
    /* 0x0A8 */ f32 ship_goal_turn[3]; /* so that the chosen part can be seen */
    /* 0x0B4 */ f32 model_turn_x;
    /* 0x0B8 */ f32 model_turn_y;
    /* 0x0BC */ f32 model_turn_z;
    /* 0x0C0 */ f32 model_pos[4]; /* from the camera */
    /* 0x0D0 */ f32 camera_pos[4];
    /* 0x0E0 */ Vec4 camera_rot;
    /* 0x0F0 */ u8 pad_0F0[0x50];
    /* 0x140 */ VendorRows rows;
    /* 0x740 */ s32 row_count;
    /* 0x744 */ s32 is_gadgetron; /* sells the weapons of the first game */
    /* 0x748 */ s32 unk_748;
    /* 0x74C */ s32 unk_74C;
    /* 0x750 */ s32 unk_750;
    /* 0x754 */ u8 pad_754[0xC];
} VendorState;

typedef char VendorStateSizeCheck[(sizeof(VendorState) == 0x760) ? 1 : -1];

#endif
