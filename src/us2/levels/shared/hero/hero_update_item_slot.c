/* func_US2_L00_002B13C8, the USA v2.00 copy of func_L00_002B1350: the same C, where the slot 1 section
   is skipped on the `disabled` test also written in src/levels/shared/hero/hero_update_items_frame.c. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "structs/pad.h"
typedef struct { u8 pad00[0xC]; u8 rank; } MobyClass;
typedef struct { u8 pad00[0x24]; MobyClass *cls; u8 pad28[0x54]; s16 visible; } SlotMoby;
typedef struct { u8 pad00[0x34]; int dirty; } Panel;
/* One equipment slot of the hero (0x50 bytes). */
typedef struct {
    SlotMoby *moby, *holster;
    u8 pad08[0x11];
    u8 pose, swap, pad1B, state, restPose, pad1E[2];
    int anim, mode, item;
    u8 pad2C[0x24];
} Slot;
typedef struct {
    u8 pad0000[0x80];
    Vec4 position;
    u8 pad0090[0xE00];
    Panel *panel[2];
    u8 pad0E98[0x308];
    int quickTimer;
    u8 pad11A4[0x7C];
    Slot slots[4];
    u8 pad1360[0x137];
    u8 swimming;
    u8 pad1498[0x43C];
    int armed;
    u8 pad18D8[0x9BC];
    int move, pad2298, state;
    u8 pad22A0[0x16];
    u8 pending, locked, refresh, pad22B9[2], skin, blocked, pad22BD[0xB];
    int request[4], pad22D8[3], current[4], pad22F4[3], previous[4], pad2310[3], restore[4];
    int pad232C[3], queued;
    u8 pad233C[0x1B4];
    u8 diving;
} HeroState;
extern u8 g_hero[];
extern PadState g_pad_state;
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern int g_menu_choice_table[] __attribute__((sda));
extern u8 g_movie_seen_flags[] __attribute__((sda));
extern u8 g_player_stats[] __attribute__((sda));
extern u8 g_status_flag_b[] __attribute__((sda));
extern void synthenoid_spawn_or_kilonoid(Vec4 *, int);
extern int weapon_spend_ammo(int, int);
extern unsigned char *CreateTrailOwnerMoby(int);
extern int PadPressedWithin(u32, int, int *);
extern int hero_is_action_allowed(void);
extern int hero_is_in_special_kind_or_mode(void);
extern int fast_dec_byte_timer(void *);
extern int load_is_class_cached(int);
extern void LoadClassIntoFreeCacheSlot(int);
extern void hero_clear_slot_records(void);
extern int math_random_int_range(int, int);
extern void hero_start_timed_state_for_mode(int);
extern void cancel_hero_item_animation(void);
extern void anim_start_blended(void *, int, int, int);


/* Applies the hero's pending item request for equipment slot SLOT. */
void hero_update_item_slot_us2(int slot) {
    Vec4 point;
    int changed, keepHelmet, keepSuit, combo, sound, cur, disabled;
    u8 *pose;
    if (slot == 0) {
        if (((HeroState *)g_hero)->locked && ((HeroState *)g_hero)->slots[slot].item != 10)
            ((HeroState *)g_hero)->pending = 1;
    }
    if (slot == 0 && ((HeroState *)g_hero)->locked && ((HeroState *)g_hero)->slots[slot].item == 10) {
        if (((HeroState *)g_hero)->request[slot] == 0x1F) {
            qcopy(&point, &((HeroState *)g_hero)->position);
            point.f[2] += 1.5f;
            if ((&g_weapon_l00_table[g_item_slot_to_record[(0x1F)]])->level) synthenoid_spawn_or_kilonoid(&point, 0xB02);
            else synthenoid_spawn_or_kilonoid(&point, 0xCB2);
            ((HeroState *)g_hero)->request[slot] = 0;
        }
        if (((HeroState *)g_hero)->request[slot] == 9) {
            if (weapon_spend_ammo(9, 1)) ((HeroState *)g_hero)->armed = 1;
            else ((HeroState *)g_hero)->armed = 0;
            ((HeroState *)g_hero)->request[slot] = 0;
        }
        if (((HeroState *)g_hero)->request[slot] == 0x2D) {
            CreateTrailOwnerMoby((&g_weapon_l00_table[g_item_slot_to_record[(0x2D)]])->level != 0);
            ((HeroState *)g_hero)->request[slot] = 0;
        }
    }
    if (((HeroState *)g_hero)->blocked && slot == 0 &&
        (!((HeroState *)g_hero)->pending || ((HeroState *)g_hero)->slots[slot].item == 10)) {
        ((HeroState *)g_hero)->pending = 0;
        return;
    }
    changed = 0;

    if (PadPressedWithin(0x80, 3, 0) || ((HeroState *)g_hero)->pending) {
        if (slot == 0 && ((HeroState *)g_hero)->slots[slot].item != 10) {
            if (((HeroState *)g_hero)->pending) {
                if (((HeroState *)g_hero)->slots[slot].item != 0 && ((HeroState *)g_hero)->slots[slot].item != 0x1F && ((HeroState *)g_hero)->slots[slot].item != 0x2D && ((HeroState *)g_hero)->slots[slot].item != 9)
                    ((HeroState *)g_hero)->previous[slot] = ((HeroState *)g_hero)->slots[slot].item;
            }
            ((HeroState *)g_hero)->current[slot] = 10;
            changed = 1;
        }
    }
    if (slot == 0) {
        combo = 0;
        if (((HeroState *)g_hero)->slots[0].item == 10 && g_menu_choice_table[0] && (g_movie_seen_flags[g_menu_choice_table[0]] & 0x20)) {
            if ((g_pad_state.held & (PAD_L2 | PAD_R2)) == 3 && (g_pad_state.pressed & (PAD_L2 | PAD_R2))) combo = 1;
        }
        if (((g_pad_state.pressed & PAD_CIRCLE) || ((g_pad_state.pressed & (PAD_L2 | PAD_L1)) && hero_is_action_allowed()) || combo) &&
            !((HeroState *)g_hero)->locked) {
            int item = g_menu_choice_table[slot];
            if (((HeroState *)g_hero)->slots[0].item != item && item) {
                changed = 1;
                ((HeroState *)g_hero)->current[slot] = item;
            }
        }
    }
    disabled = 0;
    if (*(short *)(g_player_stats + 0x18) == 4 || g_player_stats[0x49]
        || g_player_stats[0x42] || g_player_stats[0x4B] || g_player_stats[0x4A])
        disabled = 1;
    if (slot == 1 && !disabled) {
        if (((HeroState *)g_hero)->state == 0xF && g_status_flag_b[4]) {
            if (g_menu_choice_table[1] != 0x14 || !((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].item) {
                ((HeroState *)g_hero)->request[1] = 0x14;
                if (((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].item)
                    ((HeroState *)g_hero)->previous[slot] = ((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].item;
                else ((HeroState *)g_hero)->previous[slot] = 0x77;
            }
        }
        {
            if (((HeroState *)g_hero)->swimming && g_status_flag_b[3] &&
                (g_menu_choice_table[1] != 0x13 || !((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].item)) {
                ((HeroState *)g_hero)->request[1] = 0x13;
                if (((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].item)
                    ((HeroState *)g_hero)->previous[slot] = ((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].item;
                else ((HeroState *)g_hero)->previous[slot] = 0x77;
            }
        }
    }
    if (slot == 2 && ((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].moby) {
        if (((HeroState *)g_hero)->state == 0x11 || ((HeroState *)g_hero)->move == 0x73 ||
            ((HeroState *)g_hero)->move == 0x67 || ((HeroState *)g_hero)->move == 0x7F ||
            ((HeroState *)g_hero)->diving)
            ((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].moby->visible = 1;
        else ((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].moby->visible = 0;
    }
    keepHelmet = 0;
    keepSuit = 0;
    if (slot == 3) {
        if (hero_is_in_special_kind_or_mode() || ((HeroState *)g_hero)->move == 0x12) {
            if (g_menu_choice_table[3] != 4 && ((HeroState *)g_hero)->slots[slot].item != 4) {
                ((HeroState *)g_hero)->previous[slot] = ((HeroState *)g_hero)->slots[slot].item;
                keepHelmet = 1;
                ((HeroState *)g_hero)->request[slot] = 4;
            }
        } else if (((HeroState *)g_hero)->slots[slot].item == 4 && ((HeroState *)g_hero)->previous[slot]) {
            ((HeroState *)g_hero)->restore[slot] = 1;
        }
        if (((HeroState *)g_hero)->move == 0x82) {
            if (g_menu_choice_table[slot] != 8 && ((HeroState *)g_hero)->slots[slot].item != 8) {
                keepSuit = 1;
                ((HeroState *)g_hero)->previous[slot] = ((HeroState *)g_hero)->slots[slot].item;
                ((HeroState *)g_hero)->request[slot] = 8;
            }
        } else if (((HeroState *)g_hero)->slots[slot].item == 8 && ((HeroState *)g_hero)->previous[slot]) {
            ((HeroState *)g_hero)->restore[slot] = 1;
        }
        if (((HeroState *)g_hero)->move == 8 &&
            (g_menu_choice_table[slot] == 4 || g_menu_choice_table[slot] == ((HeroState *)g_hero)->move)) {
            if (g_player_stats[9]) ((HeroState *)g_hero)->request[slot] = 3;
            else ((HeroState *)g_hero)->request[slot] = 2;
        }
    }
    if (((HeroState *)g_hero)->restore[slot]) {
        int item;
        ((HeroState *)g_hero)->restore[slot] = 0;
        item = ((HeroState *)g_hero)->previous[slot];
        if (item && item != ((HeroState *)g_hero)->slots[slot].item) {
            { int *tbl = g_menu_choice_table;
            if (item == 0x77) item = 0;
            ((HeroState *)g_hero)->previous[slot] = 0;
            ((HeroState *)g_hero)->current[slot] = item;
            tbl[slot] = item; }
            if (slot == 0) (&g_weapon_l00_table[g_item_slot_to_record[(((HeroState *)g_hero)->current[0])]])->unk_24 = 0x20;
            changed = 1;
        }
    }
    if (((HeroState *)g_hero)->request[slot] == 0x1F || ((HeroState *)g_hero)->request[slot] == 0x3D) {
        qcopy(&point, &((HeroState *)g_hero)->position);
        point.f[2] += 1.5f;
        if ((&g_weapon_l00_table[g_item_slot_to_record[(0x1F)]])->level) synthenoid_spawn_or_kilonoid(&point, 0xB02);
        else synthenoid_spawn_or_kilonoid(&point, 0xCB2);
        ((HeroState *)g_hero)->request[slot] = 0;
    }
    if (((HeroState *)g_hero)->request[slot] == 9) {
        if (weapon_spend_ammo(9, 1)) ((HeroState *)g_hero)->armed = 1;
        else ((HeroState *)g_hero)->armed = 0;
        ((HeroState *)g_hero)->request[slot] = 0;
    }
    if (((HeroState *)g_hero)->request[slot] == 0x2D) {
        CreateTrailOwnerMoby((&g_weapon_l00_table[g_item_slot_to_record[(0x2D)]])->level != 0);
        ((HeroState *)g_hero)->request[slot] = 0;
    }
    if (((HeroState *)g_hero)->request[slot]) {
        if (((HeroState *)g_hero)->request[slot] != ((HeroState *)g_hero)->current[slot]) {
            if (slot == 1 && !((HeroState *)g_hero)->previous[slot]) {
                *(s16 *)&g_player_stats[0x24] = ((HeroState *)g_hero)->request[slot];
                if (*(s16 *)&g_player_stats[0x24] == 0x77) *(s16 *)&g_player_stats[0x24] = 0;
            }
            if (((HeroState *)g_hero)->request[slot] == 0x77) {
                ((HeroState *)g_hero)->current[slot] = 0;
                g_menu_choice_table[slot] = 0;
            } else {
                int item;
                if (slot == 0) {
                    int item = g_menu_choice_table[0];
                    if (item != 0x26 && item != 0x33 && item && ((HeroState *)g_hero)->request[0] != 0x26 &&
                        ((HeroState *)g_hero)->request[0] != 0x33 && ((HeroState *)g_hero)->request[0] != item)
                        *(int *)&g_player_stats[4] = item;
                }
                item = ((HeroState *)g_hero)->request[slot];
                ((HeroState *)g_hero)->current[slot] = item;
                if (!keepHelmet || item != 4) g_menu_choice_table[slot] = item;
                if (!keepSuit || ((HeroState *)g_hero)->current[slot] != 8)
                    g_menu_choice_table[slot] = ((HeroState *)g_hero)->current[slot];
                if (slot == 0) (&g_weapon_l00_table[g_item_slot_to_record[(((HeroState *)g_hero)->current[0])]])->unk_24 = 0x20;
            }
            changed = 1;
        } else {
            ((HeroState *)g_hero)->request[slot] = 0;
        }
    }
    if (((HeroState *)g_hero)->slots[slot].state == 2) changed = 0;
    if (((HeroState *)g_hero)->slots[slot].state == 1 && !((HeroState *)g_hero)->slots[slot].pose) ((HeroState *)g_hero)->slots[slot].pose = ((HeroState *)g_hero)->slots[slot].restPose;
    pose = &((HeroState *)g_hero)->slots[0].pose;
    if (!fast_dec_byte_timer(pose + slot * sizeof(Slot))) changed = 0;
    if (slot == 0) {
        if (changed) {
            changed = 0;
            ((HeroState *)g_hero)->queued = *(int *)(pose + 0x10AB);
        }
        if (((HeroState *)g_hero)->queued) {
            sound = (&g_weapon_l00_table[g_item_slot_to_record[(((HeroState *)g_hero)->queued)]])->moby_class[0];
            if (!load_is_class_cached(sound)) {
                LoadClassIntoFreeCacheSlot(sound);
            } else {
                changed = 1;
                *(int *)(pose + 0x10AB) = ((HeroState *)g_hero)->queued;
                ((HeroState *)g_hero)->queued = 0;
            }
        }
    }
    if (changed) {
        ((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].anim = 3;
        hero_clear_slot_records();
        ((HeroState *)g_hero)->quickTimer = math_random_int_range(0x32, 0x5A);
        hero_start_timed_state_for_mode(((HeroState *)g_hero)->current[slot]);
        if (((HeroState *)g_hero)->refresh) cancel_hero_item_animation();
        if (slot == 0) {
            if (((HeroState *)g_hero)->current[0] == 10) g_player_stats[8] = 1;
            else g_player_stats[8] = 0;
        }
        if (slot == 3) {
            if (((HeroState *)g_hero)->slots[3].item == 3) g_player_stats[9] = 1;
            else g_player_stats[9] = 0;
        }
        ((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].swap = 0;
        ((HeroState *)g_hero)->request[slot] = 0;
        ((HeroState *)g_hero)->pending = 0;
        cur = ((HeroState *)g_hero)->current[slot];
        if (slot == 0 && (&g_weapon_l00_table[g_item_slot_to_record[(cur)]])->hold_type != ((HeroState *)g_hero)->skin) {
            if (((HeroState *)g_hero)->panel[0]) ((HeroState *)g_hero)->panel[0]->dirty = 1;
            if (((HeroState *)g_hero)->panel[1]) ((HeroState *)g_hero)->panel[1]->dirty = 1;
        }
        if (((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].moby && ((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].moby->cls->rank >= 3)
            anim_start_blended(((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].moby, 2, 0, 2);
        if (((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].holster && slot != 3 &&
            ((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].holster->cls->rank >= 3)
            anim_start_blended(((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].holster, 2, 0, 2);
        ((HeroState *)(g_hero + slot * sizeof(Slot)))->slots[0].mode = 3;
    }
    if (slot == 2 && !g_menu_choice_table[2] && !((HeroState *)g_hero)->slots[2].moby)
        ((HeroState *)g_hero)->request[2] = 0x2F;
    if (slot == 1 && !g_menu_choice_table[1] && !((HeroState *)g_hero)->slots[1].moby)
        ((HeroState *)g_hero)->request[1] = 0x34;
}
