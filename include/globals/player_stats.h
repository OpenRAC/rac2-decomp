#ifndef GLOBALS_PLAYER_STATS_H
#define GLOBALS_PLAYER_STATS_H
#include "common.h"

/* The record of g_player_stats: what the player has, as the save file keeps it. */
typedef struct PlayerStats {
    /* 0x000 */ s32 max_health;
    /* 0x004 */ s32 item_slot; /* g_current_item_slot */
    /* 0x008 */ u8 holds_wrench; /* the wrench is in the hero's first slot */
    /* 0x009 */ u8 has_thruster_pack; /* Clank comes back with the thruster pack, not with the heli pack */
    /* 0x00A */ u8 challenge_mode_count; /* 0 in the first game, then how often it was started again */
    /* 0x00B */ u8 has_double_bolts;
    /* 0x00C */ s32 experience; /* for the nanotech (g_experience_points) */
    /* 0x010 */ s32 missed_experience; /* 1/50 of it comes with each kill */
    /* 0x014 */ s32 missed_bolts; /* bolts that were too far away to drop: 1/50 comes with each kill */
    /* 0x018 */ s16 armor; /* g_armor */
    /* 0x01A */ s16 crystals; /* g_crystals */
    /* 0x01C */ s32 moonstones; /* g_moonstones */
    /* 0x020 */ s32 special_items_bought; /* a bit for each one */
    /* 0x024 */ s16 second_item; /* the item of the hero's second slot (ItemId) */
    /* 0x026 */ u8 unk_026[2];
    /* 0x028 */ u8 nanotech_found[10]; /* the nanotech upgrades that were found */
    /* 0x032 */ u8 multiplier; /* of bolts, in the challenge mode: up to 20 */
    /* 0x033 */ u8 multiplier_kills; /* since the multiplier went up */
    /* 0x034 */ u8 unk_034[0xC];
    /* 0x040 */ u8 cheats[0x20]; /* by Cheat */
    /* 0x060 */ u8 skill_points[0x20]; /* by SkillPoint, 1 for one that the player has */
    /* 0x080 */ u8 unk_080[0x78]; /* the mods and the looks of the ship */
    /* 0x0F8 */ u8 items_owned[0x38]; /* by ItemId */
} PlayerStats;

#endif
