#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ArenaResetGroupEnemiesVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ u32 unk_40;
} ArenaResetGroupEnemiesVars;

extern char *g_moby_l02_pool __attribute__((sda));
extern u32 g_entity_group_lists[];
extern void enemy_release_effect_record(char *);
extern void chainblade_reset_to_idle(char *);
extern void brawler_switch_off_actor(char *);
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);
extern char *g_moby_l02_pool __attribute__((sda));
extern u32 g_entity_group_lists[];
extern char *g_moby_l02_pool __attribute__((sda));
extern u32 g_entity_group_lists[];
extern void enemy_release_effect_record(char *);
extern void chainblade_reset_to_idle(char *);
extern void brawler_switch_off_actor(char *);
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);
extern char *g_moby_l02_pool __attribute__((section(".sdata")));
extern s16 moby_get_vars_counter(char *);

/* Walks the 16-bit stream the object's table entry points at and calls the handler of the
   entity type each word names; a negative word ends the stream. */
void arena_reset_group_enemies_pal(Moby *moby) {
    ArenaResetGroupEnemiesVars *state = moby->pvars;
    u32 index = state->unk_40;
    u32 entry;
    short *entry_ptr;
    char *member;
    s16 type;

    if (index == 0xFF)
        return;
    entry = g_entity_group_lists[index];
    if (entry == 0)
        return;
    entry_ptr = (short *)entry;
    do {
        member = g_moby_l02_pool + ((*(u16 *)entry_ptr & 0x7FFF) << 8);
        type = *(s16 *)(member + 0xAA);
        switch (type) {
        case 0x9CA:
            enemy_release_effect_record(member);
            break;
        case 0xB22:
            actor_tear_down(member);
            break;
        case MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER:
            flamethrower_robot_knock_out(member);
            break;
        case MOBY_CLASS_PX6_BLADEBALL:
            blade_ball_explode(member);
            break;
        case MOBY_CLASS_CHAINBLADE:
            chainblade_reset_to_idle(member);
            break;
        case MOBY_CLASS_B2_BRAWLER_LEGS:
            brawler_switch_off_actor(member);
            break;
        }
    } while (*entry_ptr++ >= 0);
}

