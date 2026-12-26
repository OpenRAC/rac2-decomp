#ifndef STRUCTS_WEAPON_ROW_H
#define STRUCTS_WEAPON_ROW_H

#include "common.h"

/*
 * A row of the table of weapons and items: 0xE0 bytes for each item and level, in the data of each level and of the
 * executable. g_item_slot_to_record has the row that each item uses now; next_row is the one after an upgrade.
 *
 * The names are rac3-decomp's (include/structs/weapon.h, from open-rac-engine, GPL-3.0-or-later): RAC3's row is the
 * same with 4 bytes less at the start. The offsets are the ones that RAC2's code reads.
 */
typedef struct WeaponRow {
    s32 is_weapon; /* 0x00: not 0 for a weapon */
    u8 level; /* 0x04 */
    u8 pad_05;
    s16 unk_06;
    s32 name_text; /* 0x08: text number of the name */
    s32 slot; /* 0x0C: RAC3: 0 hand, 1 feet, 3 back, 4 body; no C code reads it here */
    s32 matrix_slot; /* 0x10: the same */
    s32 moby_class[2]; /* 0x14: the mobys for it, -1 none */
    s32 hold_type; /* 0x1C: 0 none, 1 one hand, 2 both hands (from RAC3) */
    s32 unk_20;
    s32 unk_24;
    s32 fire_anim; /* 0x28: animation of the hero who fires it, whole body */
    s32 fire_anim_arms; /* 0x2C: arms only */
    s32 fire_anim_arms_crouch; /* 0x30: arms only, crouching (from RAC3) */
    s32 firing_held; /* 0x34 */
    u16 ammo_text_many; /* 0x38: "got ammo" for several rounds */
    u16 ammo_text_one; /* 0x3A: the same for one round */
    u16 icon; /* 0x3C: icon on the HUD and in the quick select, 0 none */
    u16 ammo_model; /* 0x3E: class of its ammo that lies around (from RAC3) */
    u8 pad_40[2];
    u16 vendor_text; /* 0x42: what the vendor says about it */
    u8 pad_44[4];
    s16 tier_text; /* 0x48: name of the level */
    s16 next_row; /* 0x4A: the row of the next level, 0 at the end */
    s16 prev_row; /* 0x4C: the row of the level before, 0 at the start */
    u8 pad_4E[2];
    f32 shot_speed; /* 0x50 */
    f32 shots_per_second; /* 0x54 (from RAC3) */
    s32 unk_58;
    u8 pad_5C[0x10];
    s32 xp_next; /* 0x6C: all the experience it needs for the next level, 0 none */
    f32 damage; /* 0x70 */
    f32 damage_more[3]; /* 0x74: more damages, for each weapon its own */
    s32 price; /* 0x80: in bolts */
    u8 pad_84[4];
    u16 round_price; /* 0x88: one round at the vendor */
    u16 round_price_kind4; /* 0x8A: the same at another kind of vendor (from RAC3) */
    u16 pickup_rounds; /* 0x8C: rounds in one pickup (from RAC3) */
    u16 max_ammo; /* 0x8E: 0: it uses no ammo */
    u8 pad_90[2];
    u16 start_ammo; /* 0x92: ammo when first given (from RAC3) */
    u8 pad_94[4];
    s32 mod_prices[3]; /* 0x98: 0: the weapon has no such mod */
    u8 pad_A4[0xE0 - 0xA4];
} WeaponRow;

typedef char WeaponRowSizeCheck[(sizeof(WeaponRow) == 0xE0) ? 1 : -1];

extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern WeaponRow g_weapon_l00_table[];

#endif /* STRUCTS_WEAPON_ROW_H */
