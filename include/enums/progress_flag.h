#ifndef ENUMS_PROGRESS_FLAG_H
#define ENUMS_PROGRESS_FLAG_H

/*
 * What the player did in the story: the bytes of g_game_flag_table, which the save file keeps.
 * Most names come from the mission list of the game: a mission is listed when one flag is set, and done when
 * another one is (docs/game/levels). (assumed) marks a name that comes only from the code that uses the flag.
 */
typedef enum ProgressFlag {
    PROGRESS_JAMMING_ARRAY_FOUND = 0x01, /* Maktar Nebula */
    PROGRESS_ENERGY_BRIDGES_SEEN = 0x02,
    PROGRESS_ENERGY_BRIDGES_REPAIRED = 0x03,
    PROGRESS_MAKTAR_ARENA_ENTERED = 0x05,
    PROGRESS_CLANK_RESCUED = 0x06, /* Endako */
    PROGRESS_CLANK_REPAIRED = 0x07,
    PROGRESS_RATCHET_FREED = 0x08,
    PROGRESS_ENDAKO_BOSS_SEEN = 0x09,
    PROGRESS_THUG_SHIP_SEEN = 0x0A,
    PROGRESS_THUG_SHIP_SHOT_DOWN = 0x0B,
    PROGRESS_ENDAKO_START_PASSED = 0x0D, /* (assumed) until then the player starts again at one place */
    PROGRESS_HOVERBIKE_REPAIRED = 0x0F, /* Barlow */
    PROGRESS_MACHINERY_SCOUTED = 0x10,
    PROGRESS_BARLOW_ITEM_ROOM_LEFT = 0x12, /* (assumed) */
    PROGRESS_WHARF_SEEN = 0x16, /* Notak */
    PROGRESS_WHARF_INVESTIGATED = 0x17,
    PROGRESS_PROMENADE_EXPLORED = 0x18,
    PROGRESS_FIZZWIDGET_MET = 0x19, /* Tabora */
    PROGRESS_TABORA_SCENE_SEEN = 0x1A,
    PROGRESS_TABORA_SHIP_FOUND = 0x1B,
    PROGRESS_CRYSTALS_RETURNED = 0x1C,
    PROGRESS_THUG_LEADER_SEEN = 0x1D, /* Dobbo */
    PROGRESS_DOBBO_SWITCH_USED = 0x1E, /* (assumed) */
    PROGRESS_POWER_GENERATOR_REPAIRED = 0x1F,
    PROGRESS_ROCKET_SILO_SEEN = 0x22, /* Todano */
    PROGRESS_TODANO_INTERIOR_SEEN = 0x23,
    PROGRESS_BOLDAN_AREA_SEEN = 0x24, /* Boldan (assumed) */
    PROGRESS_MAIN_ENTRANCE_SEEN = 0x25,
    PROGRESS_MAIN_ENTRANCE_OPENED = 0x26,
    PROGRESS_SILVER_CITY_EXPLORED = 0x27,
    PROGRESS_POWER_LINES_RIDDEN = 0x28,
    PROGRESS_PRISON_CELL_LEFT = 0x29, /* Aranos prison */
    PROGRESS_FORCEFIELD_OFF = 0x2B,
    PROGRESS_BACK_FROM_DOBBO_ORBIT = 0x2D, /* the player comes back from the fight; cleared by Dobbo */
    PROGRESS_THUG_LEADER_DEFEATED = 0x2E,
    PROGRESS_MAKTAR_CHALLENGES = 0x31, /* how many times each one was won (arena_get_challenge_save_index) */
    PROGRESS_MAKTAR_ARENA_CHOICE = 0x3C, /* the challenge that was chosen last */
    PROGRESS_JOBA_CHALLENGES = 0x3D, /* how many times each one was won (arena_get_challenge_flag_index) */
    PROGRESS_JOBA_ARENA_CHOICE = 0x49, /* the challenge that was chosen last */
    PROGRESS_JOBA_ARENA_ENTERED = 0x4A,
    PROGRESS_BARLOW_RACES_WON = 0x4D, /* 5 races each: how many times */
    PROGRESS_BARLOW_RACES_RIDDEN = 0x52,
    PROGRESS_JOBA_RACES_WON = 0x57,
    PROGRESS_JOBA_RACES_RIDDEN = 0x5C,
    PROGRESS_FELTZIN_CHALLENGES = 0x61, /* 4 */
    PROGRESS_HRUGIS_CHALLENGES = 0x66,  /* 4 */
    PROGRESS_GORN_CHALLENGES = 0x6B,    /* 4 */
    PROGRESS_SHIP_ARRIVAL_SCENE = 0x71, /* 26: the scene waits for the player in the Maktar Nebula, then 1 */
    PROGRESS_LEVEL_HINTS_A = 0x74, /* a bit for each level (assumed) */
    PROGRESS_LEVEL_HINTS_B = 0x75,
    PROGRESS_LEVEL_HINTS_C = 0x76,
    PROGRESS_DOORS_OPENED = 0x78, /* bit 0: Endako, bit 1: the Aranos prison */
    PROGRESS_DOBBO_DEATHS_A = 0x79, /* the player gets a hint after each fifth one */
    PROGRESS_DOBBO_DEATHS_B = 0x7A,
    PROGRESS_LOCK_ON_HINTS_OOZLA = 0x7B, /* bit 0: the place was left, bit 1: the player did it */
    PROGRESS_LOCK_ON_HINT_MAKTAR = 0x7C,
    PROGRESS_LOCK_ON_HINTS_DOBBO = 0x7D, /* how many, up to 3 */
    PROGRESS_SNIVELAK_SCENE_SEEN = 0x83, /* Snivelak */
    PROGRESS_DISTRIBUTION_FACILITY_SEARCHED = 0x84, /* Smolg; the first part of the Hypnomatic */
    PROGRESS_WAREHOUSE_SEEN = 0x85,
    PROGRESS_TRAIN_RAILS_RIDDEN = 0x86, /* Damosel; the second part */
    PROGRESS_MOTHERSHIP_SEEN = 0x87,
    PROGRESS_MOTHERSHIP_DEFEATED = 0x88,
    PROGRESS_MOONSTONES_TRADED = 0x89, /* Grelbin; the third part */
    PROGRESS_THUG_SHIPS_DEFEATED = 0x8A, /* Wupash Nebula */
    PROGRESS_SLIM_COGNITO_MET = 0x8C,
    PROGRESS_ARMOR_BOUGHT = 0x8D, /* a bit for each armor (assumed) */
    PROGRESS_TRIBESMEN_SEEN = 0x8E, /* Barlow */
    PROGRESS_SLOT_MACHINE_PLAYS = 0x8F, /* up to 127; the slot machine gives other prizes after 36 */
    PROGRESS_AREA_SCENES_SEEN = 0x94, /* a bit for each of 4 areas (assumed) */
    PROGRESS_TRACTOR_BEAM_USED = 0x9B, /* Oozla */
    PROGRESS_EVENT_BITS = 0x9C,
    PROGRESS_BACK_FROM_DAMOSEL_ORBIT = 0x9F, /* the player comes back from the fight; cleared by Damosel */
    PROGRESS_DAMOSEL_PICKUPS = 0xA0, /* a bit for each pickup that was broken */
    PROGRESS_MOTHERSHIP_REWARD = 0xA1, /* set when it is defeated: Damosel then unlocks the reward */
    PROGRESS_ENDAKO_HINT_DONE = 0xA2,
    PROGRESS_DOBBO_SAVED = 0xA3, /* the game was saved at the switch */
    PROGRESS_BARLOW_HINT_GIVEN = 0xA4,
    PROGRESS_MAKTAR_LINE_PLAYED = 0xA5 /* (assumed) */
} ProgressFlag;

#endif /* ENUMS_PROGRESS_FLAG_H */
