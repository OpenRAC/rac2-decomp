#ifndef ENUMS_SKILL_POINT_H
#define ENUMS_SKILL_POINT_H

/*
 * Index of g_skill_points, one byte each: not 0 when the player has the skill point. In the order of the page
 * Special, Skill Points (skill_points_page_draw). The names are the game's own; the comments are its hints.
 */
typedef enum SkillPoint {
    SKILL_POINT_THATS_IMPOSSIBLE = 0, /* Win the impossible challenge */
    SKILL_POINT_WRENCH_NINJA_BLADE_TO_BLADE = 1, /* Defeat Chainblade with only the wrench */
    SKILL_POINT_SPEED_DEMON = 2, /* Beat 2:10 in Hoverbike Race */
    SKILL_POINT_HOW_FAST_WAS_THAT = 3, /* Beat 2:27 in Hoverbike Race */
    SKILL_POINT_NO_SHOCKING_DEVELOPMENTS = 4, /* Ride the grind rail without a scratch */
    SKILL_POINT_HEAL_YOUR_CHI = 5, /* Find all Crystals */
    SKILL_POINT_BE_A_MOON_CHILD = 6, /* Mine all moonstones */
    SKILL_POINT_MIDTOWN_INSANITY = 7, /* Go grinding and don't get hurt */
    SKILL_POINT_DUKES_UP = 8, /* Defeat Mech with Melee Only */
    SKILL_POINT_NOTHING_TO_SEE_HERE = 9, /* Destroy all Megacorp rockets along the tour */
    SKILL_POINT_YOURE_MY_HERO = 10, /* Save all the tourists */
    SKILL_POINT_MOVING_VIOLATION = 11, /* Shoot down 14 ships */
    SKILL_POINT_OLD_SKOOL = 12, /* Defeat all the enemies with RC1 weapons */
    SKILL_POINT_PREHISTORIC_RAMPAGE = 13, /* Shoot 4 Pterodactyls */
    SKILL_POINT_VANDALIZE = 14, /* Bust up the Maktar Resort */
    SKILL_POINT_SMASH_AND_GRAB = 15, /* Smash up the Megacorp store */
    SKILL_POINT_YOU_CAN_BREAK_A_SNOW_DAN = 16, /* Destroy the Snow Dan */
    SKILL_POINT_PLANET_BUSTER = 17, /* Destroy the big floating globe */
    SKILL_POINT_WRENCH_NINJA_II_MASSACRE = 18, /* Take out all the enemies with only the wrench */
    SKILL_POINT_2B_OR_NOT_2B_HIT = 19, /* Defeat B2 Brawler without a scratch */
    SKILL_POINT_BYE_BYE_BIRDIES = 20, /* Take out 12 birds */
    SKILL_POINT_DESTROY_ALL_BREAKABLES = 21, /* Smash up the Circular City */
    SKILL_POINT_TRY_TO_SLEEP = 22, /* Turn 16 squirrels into sheep */
    SKILL_POINT_NANO_TO_THE_MAX = 23, /* Max out Ratchet's nanotech! */
    SKILL_POINT_ROBO_RAMPAGE = 24, /* Turn Lunar City into a parking lot */
    SKILL_POINT_CLANK_NEEDS_A_NEW_PAIR_OF_SHOES = 25, /* Win 300 bolts from a slot machine */
    SKILL_POINT_WEAPON_ENVY = 26, /* Got all weapons. Got all upgrades */
    SKILL_POINT_SAFETY_DEPOSIT = 27, /* Save all the tourists in the bank */
    SKILL_POINT_OPERATE_HEAVY_MACHINERY = 28, /* Smash 10 robots using the crane */
    SKILL_POINT_NICE_RIDE = 29, /* Upgrade all parts of Ratchet's Ship */
    SKILL_POINT_COUNT = 30
} SkillPoint;

#endif /* ENUMS_SKILL_POINT_H */
