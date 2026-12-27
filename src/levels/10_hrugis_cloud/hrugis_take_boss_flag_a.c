#include "common.h"
#include "structs/ship_item.h"
#include "structs/moby.h"
#include "pvars/hrugis_cloud_boss.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/text.h"
#include "globals/mission_state.h"

extern s32 g_boss_flag_a __attribute__((sda));
extern s32 g_boss_flag_b __attribute__((sda));

/* Returns the first boss flag and clears it, so each event is seen only once. */
s32 hrugis_take_boss_flag_a(void) {
    s32 value = g_boss_flag_a;
    g_boss_flag_a = 0;
    return value;
}

/* Returns the second boss flag and clears it, so each event is seen only once. */
s32 hrugis_take_boss_flag_b(void) {
    s32 value = g_boss_flag_b;
    g_boss_flag_b = 0;
    return value;
}

extern s32 g_boss_flag_a __attribute__((sda));
extern s32 g_boss_flag_b __attribute__((sda));
extern u8 g_group_state_buffer[];
extern u8 *g_moby_group_lists_l10[];
extern Moby *g_moby_pool_start_l10;

/* Clears the arena's 128 records of 0x60 bytes and then walks the entry's two-byte
   id list, flagging every live object of one class. */
void hrugis_init_group_states(Moby *group) {
    s32 *clear_ptr;
    s32 i;
    u8 *id_list;
    u16 *id_ptr;
    Moby *moby;

    g_boss_flag_a = 0;
    clear_ptr = (s32 *)g_group_state_buffer;
    g_boss_flag_b = 0;
    clear_ptr = (s32 *)((u8 *)clear_ptr + 0x2FE0);
    for (i = 0x7F; i >= 0; i--) {
        *clear_ptr = 0;
        clear_ptr -= 0x18;
    }
    id_list = g_moby_group_lists_l10[group->group];
    if (id_list == 0)
        return;
    id_ptr = (u16 *)id_list;
    do {
        moby = &g_moby_pool_start_l10[*id_ptr & 0x7FFF];
        moby->state = 1;
        if ((s16)*id_ptr < 0)
            break;
        id_ptr++;
    } while (1);
}

/* Releases both timed effects the entry's live objects still hold: the id list walks the
   same arena records as hrugis_init_group_states, one record per id, and tears down the two
   effect slots at +0x2C4 and +0x2C0 of each record. */
void hrugis_release_group_effects(Moby *group) {
    u16 *id_ptr;
    Moby *moby;
    HrugisCloudBossVars *vars;
    u8 *id_list;
    u32 child_vars;

    id_list = g_moby_group_lists_l10[group->group];
    if (id_list == 0)
        return;
    id_ptr = (u16 *)id_list;
    do {
        moby = &g_moby_pool_start_l10[*id_ptr & 0x7FFF];
        vars = moby->pvars;
        if (*(u8 **)(&vars->list_2C4) != 0) {
            moby_detach_manipulator((s32)*(u8 **)(&vars->list_2C4), &vars->part_370.joint);
            moby_detach_manipulator((s32)*(u8 **)(&vars->list_2C4), &vars->part_3B0.joint);
            child_vars = *(u32 *)(*(u8 **)(*(u8 **)(&vars->list_2C4) + 0x68) + 0x18);
            if (child_vars != 0)
                DeleteMoby(child_vars);
            DeleteMoby((s32)*(u8 **)(&vars->list_2C4));
            vars->list_2C4 = 0;
        }
        if (*(u8 **)(&vars->list_2C0) != 0) {
            moby_detach_manipulator((s32)*(u8 **)(&vars->list_2C0), &vars->part_2F0.joint);
            moby_detach_manipulator((s32)*(u8 **)(&vars->list_2C0), &vars->part_330.joint);
            child_vars = *(u32 *)(*(u8 **)(*(u8 **)(&vars->list_2C0) + 0x68) + 0x18);
            if (child_vars != 0)
                DeleteMoby(child_vars);
            DeleteMoby((s32)*(u8 **)(&vars->list_2C0));
            vars->list_2C0 = 0;
        }
    } while ((s16)*id_ptr++ >= 0);
}

extern s32 g_selected_mission_kind __attribute__((sda));  /* the selected kind, -2 for none */
extern s32 g_mission_initialized __attribute__((sda));
extern s32 g_feltzin_needs_reset_l10 __attribute__((sda));  /* set while a kind is being chosen */
extern MissionState g_level_challenge_state_l10;
extern ShipItem g_ship_items_l10[];

/* Resets the mission state and refills the reward slot of kind 6. */
void hrugis_reset_mission_state(void *object) {
    s32 slot;

    g_selected_mission_kind = -2;
    g_feltzin_needs_reset_l10 = 1;
    g_level_challenge_state_l10.waiting = 1;
    g_level_challenge_state_l10.health = 100;
    g_mission_initialized = 0;
    g_level_challenge_state_l10.rounds = 0;
    slot = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    g_ship_items_l10[slot].ammo = g_ship_items_l10[slot].max_ammo;
    entry_init_all_registered();
    g_level_challenge_state_l10.unk_030 = 8.0f;
    g_level_challenge_state_l10.unk_010 = 0;
    hero_set_state_value_b(0);
    table_reset_working_values();
    level_clear_object_records();
}
