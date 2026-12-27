#include "common.h"
#include "moby_classes.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/moby.h"

extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern void enemy_release_effect_record(char *);
extern void chainblade_reset_to_idle(char *);
extern void brawler_switch_off_actor(char *);
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern void enemy_release_effect_record(char *);
extern void chainblade_reset_to_idle(char *);
extern void brawler_switch_off_actor(char *);
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);
extern Moby *g_moby_pool_start_l02 __attribute__((section(".sdata")));

/* Walks the 16-bit stream the object's table entry points at and calls the handler of the
   entity type each word names; a negative word ends the stream. */
void arena_reset_group_enemies_pal(Moby *actor) {
    MaktarNebulaArenaVars *state = actor->pvars;
    u32 index = (u32)state->fighter_group;
    u32 listAddr;
    short *idCursor;
    Moby *entity;
    s16 classId;

    if (index == 0xFF)
        return;
    listAddr = g_moby_group_lists_l02[index];
    if (listAddr == 0)
        return;
    idCursor = (short *)listAddr;
    do {
        entity = &g_moby_pool_start_l02[*(u16 *)idCursor & 0x7FFF];
        classId = entity->oclass;
        switch (classId) {
        case MOBY_CLASS_MEGACORP_GLADIATOR:
            enemy_release_effect_record(entity);
            break;
        case MOBY_CLASS_MSR_CHAINSAW_MODEL:
            actor_tear_down(entity);
            break;
        case MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER:
            flamethrower_robot_knock_out(entity);
            break;
        case MOBY_CLASS_PX6_BLADEBALL:
            blade_ball_explode(entity);
            break;
        case MOBY_CLASS_CHAINBLADE:
            chainblade_reset_to_idle(entity);
            break;
        case MOBY_CLASS_B2_BRAWLER_LEGS:
            brawler_switch_off_actor(entity);
            break;
        }
    } while (*idCursor++ >= 0);
}
