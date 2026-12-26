#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef float AlignedVec4[4] __attribute__((aligned(16)));

/* The parts of a weapon record and of the hero that this file uses. */
typedef struct {
    u8 unk_00[0xC];
    /* 0x0C */ s32 slot; /* where it is kept in the hero's tables (assumed) */
    u8 unk_10[4];
    /* 0x14 */ s32 oclass;
    u8 unk_18[0xC8];
} WeaponRecord;

typedef struct {
    u8 unk_0000[0x1220];
    /* 0x1220 */ s32 word; /* the first word of a slot's record of 0x50 bytes */
} HeroSlotView;


extern s16 g_effect_object_id MACRO_ADDR;
extern WeaponRow g_weapon_table[];
extern s32 g_menu_choice_table[] MACRO_ADDR;

extern void shop_setup_preview_object(void);
extern void DeleteMoby(void *moby);
extern s32 load_is_class_cached(s32 oclass);
extern void LoadClassIntoFreeCacheSlot(s32 oclass);
extern s16 snd_pump_music_and_disc_read_pal(s32 unk_mode);
extern void SwitchCachedDiscAsset_pal(s32 oclass);
extern Moby *part_init_shared_effect_object(s32 oclass, s32 seq);

/* Puts the shared preview moby in the place of a moby, as the item that is chosen now. What the class of a weapon needs
   is loaded first, and the hero's entries for it are cleared. */
Moby *part_spawn_mode_effect_object_pal(Moby *old_moby)
{
    AlignedVec4 position, rot;
    s32 seq = -1; /* from 0 on for the items that shop_setup_preview_object sets up */
    s16 id = g_effect_object_id;
    WeaponRecord *weapon;
    Moby *moby;
    s32 slot;

    qcopy(position, old_moby->position);
    qcopy(rot, old_moby->rot);
    /* The names of these items are not known. */
    if ((id == 0x4D) || (id == 0x6B) || (id == 0x6C)) {
        shop_setup_preview_object();
        seq = 0;
    } else if ((id == 0x3D) || (id == 0x49) || (id == 0x5D) || (id == 0x5E)) {
        shop_setup_preview_object();
        seq = 1;
    } else {
        DeleteMoby(old_moby);
        weapon = (WeaponRecord *)&g_weapon_table[id].is_weapon;
        if (load_is_class_cached(weapon->oclass) == 0) {
            LoadClassIntoFreeCacheSlot(weapon->oclass);
            snd_pump_music_and_disc_read_pal(1);
        }
        SwitchCachedDiscAsset_pal(weapon->oclass);
    }
    weapon = (WeaponRecord *)&g_weapon_table[id].is_weapon;
    moby = part_init_shared_effect_object(weapon->oclass, seq);
    if (moby != 0) {
        qcopy(moby->position, position);
        qcopy(moby->rot, rot);
        if (seq < 0) {
            slot = weapon->slot;
            g_menu_choice_table[slot] = 0;
            ((HeroSlotView *)((char *)&g_hero + slot * 0x50))->word = 0;
            ((s32 *)g_hero.selected_item)[slot] = 0;
        }
    }
    return moby;
}
