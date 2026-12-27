#include "common.h"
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
extern s32 moby_is_state_two_no_children(char *);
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
extern s16 moby_get_vars_counter(char *);
#define GROUP(off) (*(s32 *)((u8 *)state + (off)))
#define FOR_EACH_ID(entry_ptr, off) \
    for (entry_ptr = (u16 *)D_L02_001FC060[GROUP(off)]; \
         (GROUP(off) & 0xFF) != 0xFF && GROUP(off) <= D_L02_001B35B8[0] && entry_ptr != 0 && \
         ((entry_ptr != 0 && (s16)entry_ptr[-1] >= 0) || entry_ptr == (u16 *)D_L02_001FC060[GROUP(off)]); \
         entry_ptr++)
extern void armed_enemy_drop_held_and_reset(char *, int, int);
extern u8 g_game_flag_table[];

/* Walks the entities of the group the object names (the group word is re-read for every
   test: the handlers may change it).  Each live, unflagged one that passes the screen
   against the two bounds is handed to the handler of its type.  Afterwards the follow-up is
   called unless the resident record passes the screen. */
void arena_update_group_enemies_pal(Moby *moby) {
    MaktarNebulaArenaVars *state = moby->pvars;
    u16 *entry_ptr;
    Moby *member;
    u8 state_byte;

    FOR_EACH_ID(entry_ptr, 0x40) {
        member = &g_moby_pool_start_l02[*entry_ptr & 0x7FFF];
        if (member == 0)
            break;
        state_byte = member->state;
        if (state_byte == MOBY_FREE)
            continue;
        if (state_byte == MOBY_DELETED)
            continue;
        if (state_byte < 3)
            continue;
        if (member->flags & MOBY_NO_UPDATE)
            continue;
        if (coll_point_inside_record_volume(member->position, state->outside_volume) == 0 &&
            coll_point_inside_record_volume(member->position, state->arena_volume) != 0)
            continue;
        switch (member->oclass) {
        case 0x9CA:
            armed_enemy_drop_held_and_reset(member, 0, 0);
            break;
        case 0xB22:
            moby_set_anim_type_three(member, 0, -1);
            actor_tear_down(member);
            break;
        case MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER:
            moby_set_anim_type_three(member, 0, -1);
            flamethrower_robot_knock_out(member);
            break;
        case MOBY_CLASS_PX6_BLADEBALL:
            moby_set_anim_type_three(member, 0, -1);
            blade_ball_explode(member);
            break;
        }
    }
    if (coll_point_inside_record_volume(g_hero.motion.pos, state->arena_volume) == 0)
        hero_record_play_counters();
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
void arena_cancel_challenge_menu_pal(Moby *moby) {
    MaktarNebulaArenaVars *vars = moby->pvars;
    float facing[4];

    arena_start_announcer_message(moby, math_random_int_below(2) + 0x25);
    moby_set_state(moby, 1, -1);
    if (vars->camera != 0) {
        cam_end_override(vars->camera);
        vars->camera = 0;
    }
    if (g_level_chunks_l02.current != 0)
        load_scene_chunk(0, vars->request_key);
    vec_clear_128(facing);
    if (g_game_flag_table[arena_get_challenge_save_index(0)] != 0) {
        facing[2] = -1.59f;
        hero_reset_position_and_direction(g_cylinders_l02[vars->entry_cuboid].position, facing, 0, 1);
    } else {
        facing[2] = 2.16f;
        hero_reset_position_and_direction(g_cuboids_l02[vars->exit_cuboid].position, facing, 0, 1);
    }
    level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
    arena_reset_group_enemies(moby);
    arena_match_active_count_a(moby, 0);
    arena_match_active_count_b(moby, 0);
    script_queue_keyed_request(vars->request_key, vars->request);
    g_arena_challenge_index_l02 = -1;
}
