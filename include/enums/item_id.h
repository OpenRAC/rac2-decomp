#ifndef ENUMS_ITEM_ID_H
#define ENUMS_ITEM_ID_H

/*
 * The items of the game: the index of g_item_slot_to_record, g_item_owned_flags and others.
 *
 * Read from the table of the executable (g_weapon_table, include/structs/weapon_row.h): WeaponRow.name_text gives the
 * English name and WeaponRow.moby_class the moby. RAC1 has other numbers (include/gadgets.h).
 */
enum ItemId {
    ITEM_NONE = 0,
    /* On Clank's back (hero slot 3) */
    ITEM_PLAIN_PACK = 1, /* no name in the table (RAC1's name) */
    ITEM_HELI_PACK = 2,
    ITEM_THRUSTER_PACK = 3,
    ITEM_HYDRO_PACK = 4,
    ITEM_MAPPER = 5,
    ITEM_COMMANDO_SUIT = 6, /* the armor; its better kinds are the rows after it */
    ITEM_ARMOR_MAGNETIZER = 7,
    ITEM_LEVITATOR = 8,
    ITEM_CLANK_ZAPPER = 9,
    /* In the hand (slot 0) */
    ITEM_WRENCH = 10, /* the OmniWrench */
    ITEM_SUCK_CANNON = 11, /* left over from RAC1: no name in the table, but the same moby class (849) */
    ITEM_BOMB_GLOVE = 12,
    ITEM_SWINGSHOT = 13,
    ITEM_VISIBOMB = 14,
    ITEM_GLOVE_OF_DOOM = 15, /* left over from RAC1: no name in the table, but the same moby class (229) */
    ITEM_SHEEPINATOR = 16,
    ITEM_DECOY_GLOVE = 17,
    ITEM_TESLA_CLAW = 18,
    /* On the feet (slot 1) */
    ITEM_GRAVITY_BOOTS = 19,
    ITEM_GRINDBOOTS = 20,
    ITEM_GLIDER = 21,
    /* In the hand again */
    ITEM_CHOPPER = 22,
    ITEM_PULSE_RIFLE = 23,
    ITEM_SEEKER_GUN = 24,
    ITEM_HOVERBOMB_GUN = 25,
    ITEM_BLITZ_GUN = 26,
    ITEM_MINIROCKET_TUBE = 27,
    ITEM_PLASMA_COIL = 28,
    ITEM_LAVA_GUN = 29,
    ITEM_LANCER = 30,
    ITEM_SYNTHENOID = 31,
    ITEM_SPIDERBOT_GLOVE = 32,
    ITEM_33 = 33, /* no name */
    ITEM_34 = 34, /* no name */
    ITEM_FIREBOOTS = 35, /* no text; the name is the community's one for its moby */
    ITEM_DYNAMO = 36,
    ITEM_BOUNCER = 37,
    ITEM_ELECTROLYZER = 38,
    ITEM_THERMANATOR = 39,
    ITEM_SHEEPINATOR_40 = 40, /* a second row with the Sheepinator's moby and no name */
    ITEM_MINITURRET_GLOVE = 41,
    ITEM_GRAVITY_BOMB = 42,
    ITEM_ZODIAC = 43,
    ITEM_RYNO_II = 44,
    ITEM_SHIELD_CHARGER = 45,
    ITEM_TRACTOR_BEAM = 46,
    /* On the head (slot 2) */
    ITEM_MEGACORP_HELMET = 47,
    ITEM_BIKER_HELMET = 48,
    ITEM_QWARK_STATUETTE = 49,
    ITEM_BOX_BREAKER = 50,
    ITEM_INFILTRATOR = 51,
    ITEM_GRINDBOOTS_52 = 52, /* a second row with the name of the Grindboots and another moby */
    ITEM_WALLOPER = 53,
    ITEM_CHARGE_BOOTS = 54,
    ITEM_HYPNOMATIC = 55,
    ITEM_COUNT = 56
};

#endif /* ENUMS_ITEM_ID_H */
