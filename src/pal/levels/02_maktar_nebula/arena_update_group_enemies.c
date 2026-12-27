#include "common.h"
#include "structs/arena.h"
#include "moby_classes.h"
#include "structs/cuboid.h"
#include "structs/level_chunks.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/camera.h"

extern s32 func_002F3220(char *, float);
extern s32 func_003D77F8(char *);
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);
extern s32 arena_start_announcer_message(char *, s32);
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);
extern Moby *g_moby_pool_start_l02 __attribute__((section(".sdata")));
extern s32 g_moby_group_count_l02[] __attribute__((sda));
#define FOR_EACH_ID(entry_ptr, off) \
    for (entry_ptr = (u16 *)D_L02_001FC060[*(s32 *)((u8 *)state + off)]; \
         (*(s32 *)((u8 *)state + off) & 0xFF) != 0xFF && *(s32 *)((u8 *)state + off) <= D_L02_001B35B8[0] && entry_ptr != 0 && \
         ((entry_ptr != 0 && (s16)entry_ptr[-1] >= 0) || entry_ptr == (u16 *)D_L02_001FC060[*(s32 *)((u8 *)state + off)]); \
         entry_ptr++)
extern void armed_enemy_drop_held_and_reset(char *, int, int);
extern u8 g_game_flag_table[];

/* Walks the entities of the group the object names (the group word is re-read for every
   test: the handlers may change it).  Each live, unflagged one that passes the screen
   against the two bounds is handed to the handler of its type.  Afterwards the follow-up is
   called unless the resident record passes the screen. */
void arena_update_group_enemies_pal(Moby *actor) {
    MaktarNebulaArenaVars *state = actor->pvars;
    u16 *idCursor;
    Moby *entity;
    u8 entityState;

    FOR_EACH_ID(idCursor, 0x40) {
        entity = &g_moby_pool_start_l02[*idCursor & 0x7FFF];
        if (entity == 0)
            break;
        entityState = entity->state;
        if (entityState == MOBY_FREE)
            continue;
        if (entityState == MOBY_DELETED)
            continue;
        if (entityState < 3)
            continue;
        if (entity->flags & MOBY_NO_UPDATE)
            continue;
        if (coll_point_inside_record_volume(entity->position, state->outside_volume) == 0 &&
            coll_point_inside_record_volume(entity->position, state->arena_volume) != 0)
            continue;
        switch (entity->oclass) {
        case MOBY_CLASS_MEGACORP_GLADIATOR:
            armed_enemy_drop_held_and_reset(entity, 0, 0);
            break;
        case MOBY_CLASS_MSR_CHAINSAW_MODEL:
            moby_set_anim_type_three(entity, 0, -1);
            actor_tear_down(entity);
            break;
        case MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER:
            moby_set_anim_type_three(entity, 0, -1);
            flamethrower_robot_knock_out(entity);
            break;
        case MOBY_CLASS_PX6_BLADEBALL:
            moby_set_anim_type_three(entity, 0, -1);
            blade_ball_explode(entity);
            break;
        }
    }
    if (coll_point_inside_record_volume(g_hero.motion.pos, state->arena_volume) == 0)
        hero_record_death();
}

extern Cuboid *g_cuboids_l02 __attribute__((sda));
extern int arena_get_challenge_save_index(int);
extern LevelChunks g_level_chunks_l02;
extern Cuboid *g_cylinders_l02 __attribute__((sda));
extern int g_arena_challenge_index_l02 __attribute__((sda));

/* Starts the actor: calls arena_start_announcer_message with 0x25 plus a random pick below 2, sets state 1,
   releases the object held at +0xC0 and, by a per-slot flag, hands a vector whose third float
   is -1.59 or 2.16, with the matching 128-byte record, to hero_reset_position_and_direction; ends by setting
   g_arena_challenge_index_l02 to -1. */
void arena_cancel_challenge_menu_pal(Moby *actor) {
    MaktarNebulaArenaVars *state = actor->pvars;
    float heroPos[4];

    arena_start_announcer_message(actor, math_random_int_below(2) + 0x25);
    moby_set_state(actor, 1, -1);
    if (state->camera != 0) {
        cam_end_override(state->camera);
        state->camera = 0;
    }
    if (g_level_chunks_l02.current != 0)
        level_load_chunk(0, state->outside_music);
    vec_clear_128(heroPos);
    if (g_game_flag_table[arena_get_challenge_save_index(MAKTAR_CHALLENGE_ELECTROLYZER)] != 0) {
        heroPos[2] = -1.59f;
        hero_reset_position_and_direction(g_cylinders_l02[state->entry_cuboid].position, heroPos, 0, 1);
    } else {
        heroPos[2] = 2.16f;
        hero_reset_position_and_direction(g_cuboids_l02[state->exit_cuboid].position, heroPos, 0, 1);
    }
    level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
    arena_reset_group_enemies(actor);
    arena_match_active_count_a(actor, 0);
    arena_match_active_count_b(actor, 0);
    script_queue_keyed_request(state->outside_music, state->outside_music_value);
    g_arena_challenge_index_l02 = -1;
}
