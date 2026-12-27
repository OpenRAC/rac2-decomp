#include "enums/item_id.h"
#include "names.h"
/* ApplyHeroEquipmentRequest_pal, the PAL copy of ApplyHeroEquipmentRequest: the same C, where CreateTrailOwnerMoby
   becomes CreateTrailOwnerMoby_pal; 0x32 becomes 0x2a; 0x5A becomes 0x4B; hero_start_timed_state_for_mode becomes
   hero_start_timed_state_for_mode_pal; cancel_hero_item_animation becomes cancel_hero_item_animation_pal; anim_start_blended becomes
   anim_start_blended_pal. */
#include "common.h"
#include "globals/player_stats.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "structs/moby_anim.h"
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/moby.h"
/* items[slot], with the slot added to g_hero first: the retail code has both forms. */
#define ITEM_OF(slot) (((Hero *)((u8 *)&g_hero + (slot) * sizeof(HeroItemSlot)))->items[0])
extern int g_chosen_items[] __attribute__((sda));
extern u8 g_weapon_mods_owned[] __attribute__((sda));
extern PlayerStats g_player_stats __attribute__((sda));
extern u8 g_has_sheepinator[] __attribute__((sda));
extern unsigned char *CreateTrailOwnerMoby_pal(int);
extern void hero_start_timed_state_for_mode_pal(int);
extern void cancel_hero_item_animation_pal(void);
extern void anim_start_blended_pal(void *, int, int, int);

/* Applies the hero's pending item request for equipment slot SLOT. */
void ApplyHeroEquipmentRequest_pal(int slot) {
    Vec4 point;
    int changed, keepHelmet, keepSuit, combo, sound, cur;
    u8 *pose;
    if (slot == 0) {
        if (g_hero.item_select_blocked && g_hero.items[slot].item_id != ITEM_WRENCH)
            g_hero.force_wrench = 1;
    }
    if (slot == 0 && g_hero.item_select_blocked && g_hero.items[slot].item_id == ITEM_WRENCH) {
        if (g_hero.pending_item[slot] == ITEM_SYNTHENOID) {
            qcopy(&point, g_hero.motion.pos);
            point.f[2] += 1.5f;
            if ((&g_weapon_table_l00[g_item_slot_to_record[(ITEM_SYNTHENOID)]])->level) synthenoid_spawn_or_kilonoid(&point, 0xB02);
            else synthenoid_spawn_or_kilonoid(&point, 0xCB2);
            g_hero.pending_item[slot] = 0;
        }
        if (g_hero.pending_item[slot] == ITEM_CLANK_ZAPPER) {
            if (weapon_spend_ammo(ITEM_CLANK_ZAPPER, 1)) g_hero.beam_hit = 1;
            else g_hero.beam_hit = 0;
            g_hero.pending_item[slot] = 0;
        }
        if (g_hero.pending_item[slot] == ITEM_SHIELD_CHARGER) {
            CreateTrailOwnerMoby_pal((&g_weapon_table_l00[g_item_slot_to_record[(ITEM_SHIELD_CHARGER)]])->level != 0);
            g_hero.pending_item[slot] = 0;
        }
    }
    if (g_hero.item_use_locked && slot == 0 &&
        (!g_hero.force_wrench || g_hero.items[slot].item_id == ITEM_WRENCH)) {
        g_hero.force_wrench = 0;
        return;
    }
    changed = 0;

    if (PadPressedWithin(PAD_SQUARE, 3, 0) || g_hero.force_wrench) {
        if (slot == 0 && g_hero.items[slot].item_id != ITEM_WRENCH) {
            if (g_hero.force_wrench) {
                if (g_hero.items[slot].item_id != 0 && g_hero.items[slot].item_id != ITEM_SYNTHENOID && g_hero.items[slot].item_id != ITEM_SHIELD_CHARGER && g_hero.items[slot].item_id != ITEM_CLANK_ZAPPER)
                    g_hero.saved_item[slot] = g_hero.items[slot].item_id;
            }
            g_hero.selected_item[slot] = ITEM_WRENCH;
            changed = 1;
        }
    }
    if (slot == 0) {
        combo = 0;
        if (g_hero.items[0].item_id == ITEM_WRENCH && g_chosen_items[0] && (g_weapon_mods_owned[g_chosen_items[0]] & 0x20)) {
            if ((g_pad_state.held & (PAD_L2 | PAD_R2)) == 3 && (g_pad_state.pressed & (PAD_L2 | PAD_R2))) combo = 1;
        }
        if (((g_pad_state.pressed & PAD_CIRCLE) || ((g_pad_state.pressed & (PAD_L2 | PAD_L1)) && hero_is_action_allowed()) || combo) &&
            !g_hero.item_select_blocked) {
            int item = g_chosen_items[slot];
            if (g_hero.items[0].item_id != item && item) {
                changed = 1;
                g_hero.selected_item[slot] = item;
            }
        }
    }
    if (slot == 1) {
        if (g_hero.state.control_mode == HERO_MODE_GRIND && g_has_sheepinator[4]) {
            if (g_chosen_items[1] != ITEM_GRINDBOOTS || !ITEM_OF(slot).item_id) {
                g_hero.pending_item[1] = ITEM_GRINDBOOTS;
                if (ITEM_OF(slot).item_id)
                    g_hero.saved_item[slot] = ITEM_OF(slot).item_id;
                else g_hero.saved_item[slot] = 0x77;
            }
        }
        {
            if (g_hero.on_magnet_ground && g_has_sheepinator[3] &&
                (g_chosen_items[1] != ITEM_GRAVITY_BOOTS || !g_hero.items[slot].item_id)) {
                g_hero.pending_item[1] = ITEM_GRAVITY_BOOTS;
                if (ITEM_OF(slot).item_id)
                    g_hero.saved_item[slot] = ITEM_OF(slot).item_id;
                else g_hero.saved_item[slot] = 0x77;
            }
        }
    }
    if (slot == 2 && ITEM_OF(slot).moby) {
        if (g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.current == HERO_STATE_SWIM_HURT ||
            g_hero.state.current == HERO_STATE_DROWN || g_hero.state.current == HERO_STATE_DYING_UNDERWATER ||
            g_hero.vent_updraft)
            ITEM_OF(slot).moby->parts_left = 1;
        else ITEM_OF(slot).moby->parts_left = 0;
    }
    keepHelmet = 0;
    keepSuit = 0;
    if (slot == 3) {
        if (hero_is_in_water() || g_hero.state.current == HERO_STATE_WATER_JUMP) {
            if (g_chosen_items[3] != ITEM_HYDRO_PACK && g_hero.items[slot].item_id != ITEM_HYDRO_PACK) {
                g_hero.saved_item[slot] = g_hero.items[slot].item_id;
                keepHelmet = 1;
                g_hero.pending_item[slot] = ITEM_HYDRO_PACK;
            }
        } else if (g_hero.items[slot].item_id == ITEM_HYDRO_PACK && g_hero.saved_item[slot]) {
            g_hero.restore_item[slot] = 1;
        }
        if (g_hero.state.current == HERO_STATE_LEVITATOR) {
            if (g_chosen_items[slot] != ITEM_LEVITATOR && g_hero.items[slot].item_id != ITEM_LEVITATOR) {
                keepSuit = 1;
                g_hero.saved_item[slot] = g_hero.items[slot].item_id;
                g_hero.pending_item[slot] = ITEM_LEVITATOR;
            }
        } else if (g_hero.items[slot].item_id == ITEM_LEVITATOR && g_hero.saved_item[slot]) {
            g_hero.restore_item[slot] = 1;
        }
        if (g_hero.state.current == HERO_STATE_PACK_GLIDE &&
            (g_chosen_items[slot] == ITEM_HYDRO_PACK || g_chosen_items[slot] == g_hero.state.current)) {
            if (g_player_stats.has_thruster_pack) g_hero.pending_item[slot] = ITEM_THRUSTER_PACK;
            else g_hero.pending_item[slot] = ITEM_HELI_PACK;
        }
    }
    if (g_hero.restore_item[slot]) {
        int item;
        g_hero.restore_item[slot] = 0;
        item = g_hero.saved_item[slot];
        if (item && item != g_hero.items[slot].item_id) {
            { int *tbl = g_chosen_items;
            if (item == 0x77) item = 0;
            g_hero.saved_item[slot] = 0;
            g_hero.selected_item[slot] = item;
            tbl[slot] = item; }
            if (slot == 0) (&g_weapon_table_l00[g_item_slot_to_record[g_hero.selected_item[0]]])->unk_24 = 0x20;
            changed = 1;
        }
    }
    if (g_hero.pending_item[slot] == ITEM_SYNTHENOID || g_hero.pending_item[slot] == 0x3D) {
        qcopy(&point, g_hero.motion.pos);
        point.f[2] += 1.5f;
        if ((&g_weapon_table_l00[g_item_slot_to_record[(ITEM_SYNTHENOID)]])->level) synthenoid_spawn_or_kilonoid(&point, 0xB02);
        else synthenoid_spawn_or_kilonoid(&point, 0xCB2);
        g_hero.pending_item[slot] = 0;
    }
    if (g_hero.pending_item[slot] == ITEM_CLANK_ZAPPER) {
        if (weapon_spend_ammo(ITEM_CLANK_ZAPPER, 1)) g_hero.beam_hit = 1;
        else g_hero.beam_hit = 0;
        g_hero.pending_item[slot] = 0;
    }
    if (g_hero.pending_item[slot] == ITEM_SHIELD_CHARGER) {
        CreateTrailOwnerMoby_pal((&g_weapon_table_l00[g_item_slot_to_record[(ITEM_SHIELD_CHARGER)]])->level != 0);
        g_hero.pending_item[slot] = 0;
    }
    if (g_hero.pending_item[slot]) {
        if (g_hero.pending_item[slot] != g_hero.selected_item[slot]) {
            if (slot == 1 && !g_hero.saved_item[slot]) {
                g_player_stats.second_item = g_hero.pending_item[slot];
                if (g_player_stats.second_item == 0x77) g_player_stats.second_item = 0;
            }
            if (g_hero.pending_item[slot] == 0x77) {
                g_hero.selected_item[slot] = 0;
                g_chosen_items[slot] = 0;
            } else {
                int item;
                if (slot == 0) {
                    int item = g_chosen_items[0];
                    if (item != 0x26 && item != 0x33 && item && g_hero.pending_item[0] != ITEM_ELECTROLYZER &&
                        g_hero.pending_item[0] != ITEM_INFILTRATOR && g_hero.pending_item[0] != item)
                        g_player_stats.item_slot = item;
                }
                item = g_hero.pending_item[slot];
                g_hero.selected_item[slot] = item;
                if (!keepHelmet || item != 4) g_chosen_items[slot] = item;
                if (!keepSuit || g_hero.selected_item[slot] != ITEM_LEVITATOR)
                    g_chosen_items[slot] = g_hero.selected_item[slot];
                if (slot == 0) (&g_weapon_table_l00[g_item_slot_to_record[g_hero.selected_item[0]]])->unk_24 = 0x20;
            }
            changed = 1;
        } else {
            g_hero.pending_item[slot] = 0;
        }
    }
    if (g_hero.items[slot].switch_lock == 2) changed = 0;
    if (g_hero.items[slot].switch_lock == 1 && !g_hero.items[slot].timer) g_hero.items[slot].timer = g_hero.items[slot].timer_reload;
    pose = &g_hero.items[0].timer;
    if (!fast_dec_byte_timer(pose + slot * sizeof(HeroItemSlot))) changed = 0;
    if (slot == 0) {
        if (changed) {
            changed = 0;
            g_hero.loading_item = *(int *)(pose + 0x10AB);
        }
        if (g_hero.loading_item) {
            sound = (&g_weapon_table_l00[g_item_slot_to_record[g_hero.loading_item]])->moby_class[0];
            if (!load_is_class_cached(sound)) {
                LoadClassIntoFreeCacheSlot(sound);
            } else {
                changed = 1;
                *(int *)(pose + 0x10AB) = g_hero.loading_item;
                g_hero.loading_item = 0;
            }
        }
    }
    if (changed) {
        ITEM_OF(slot).ready_frames = 3;
        hero_reset_idle_look();
        g_hero.idle_look_timer = math_random_int_range(0x2a, 0x4B);
        hero_start_timed_state_for_mode_pal(g_hero.selected_item[slot]);
        if (g_hero.item_anim_active) cancel_hero_item_animation_pal();
        if (slot == 0) {
            if (g_hero.selected_item[0] == ITEM_WRENCH) g_player_stats.holds_wrench = 1;
            else g_player_stats.holds_wrench = 0;
        }
        if (slot == 3) {
            if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) g_player_stats.has_thruster_pack = 1;
            else g_player_stats.has_thruster_pack = 0;
        }
        g_hero.items[slot].thrown = 0;
        g_hero.pending_item[slot] = 0;
        g_hero.force_wrench = 0;
        cur = g_hero.selected_item[slot];
        if (slot == 0 && (&g_weapon_table_l00[g_item_slot_to_record[(cur)]])->hold_type != g_hero.item_hands) {
            if (g_hero.hand_anim_slot[0]) g_hero.hand_anim_slot[0]->releasing = 1;
            if (g_hero.hand_anim_slot[1]) g_hero.hand_anim_slot[1]->releasing = 1;
        }
        if (ITEM_OF(slot).moby && ITEM_OF(slot).moby->pclass->seq_count >= 3)
            anim_start_blended_pal(ITEM_OF(slot).moby, 2, 0, 2);
        if (ITEM_OF(slot).moby2 && slot != 3 &&
            ITEM_OF(slot).moby2->pclass->seq_count >= 3)
            anim_start_blended_pal(ITEM_OF(slot).moby2, 2, 0, 2);
        ITEM_OF(slot).state = 3;
    }
    if (slot == 2 && !g_chosen_items[2] && !g_hero.items[2].moby)
        g_hero.pending_item[2] = ITEM_MEGACORP_HELMET;
    if (slot == 1 && !g_chosen_items[1] && !g_hero.items[1].moby)
        g_hero.pending_item[1] = ITEM_GRINDBOOTS_52;
}
