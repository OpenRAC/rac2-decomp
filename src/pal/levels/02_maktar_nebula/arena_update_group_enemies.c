#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ArenaUpdateGroupEnemiesVars {
    /* 0x00 */ u8 pad_00[0x7C];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
} ArenaUpdateGroupEnemiesVars;

/* The private data of the object, as far as this file uses it. */
typedef struct ArenaCancelChallengeMenuVars {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 pad_7C[0x44];
    /* 0xC0 */ void *unk_C0;
    /* 0xC4 */ u8 pad_C4[0x160];
    /* 0x224 */ s32 request_key;
    /* 0x228 */ u8 pad_228[0x4];
    /* 0x22C */ s32 request;
} ArenaCancelChallengeMenuVars;

extern s32 func_002F3220(char *, float);
extern s32 func_003D77F8(char *);
extern s32 moby_is_state_two_no_children(char *);
extern char *g_moby_l02_pool __attribute__((sda));
extern u32 g_entity_group_lists[];
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);
extern s32 arena_start_announcer_message(char *, s32);
extern char *g_moby_l02_pool __attribute__((sda));
extern u32 g_entity_group_lists[];
extern char *g_moby_l02_pool __attribute__((sda));
extern u32 g_entity_group_lists[];
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);
extern char *g_moby_l02_pool __attribute__((section(".sdata")));
extern s32 g_group_max_index[] __attribute__((sda));
extern s16 moby_get_vars_counter(char *);
#define GROUP(off) (*(s32 *)((u8 *)state + (off)))
#define FOR_EACH_ID(entry_ptr, off) \
    for (entry_ptr = (u16 *)D_L02_001FC060[GROUP(off)]; \
         (GROUP(off) & 0xFF) != 0xFF && GROUP(off) <= D_L02_001B35B8[0] && entry_ptr != 0 && \
         ((entry_ptr != 0 && (s16)entry_ptr[-1] >= 0) || entry_ptr == (u16 *)D_L02_001FC060[GROUP(off)]); \
         entry_ptr++)
extern s32 moby_get_busy_flag(char *);
extern void armed_enemy_drop_held_and_reset(char *, int, int);
extern void moby_set_anim_type_three(char *, int, int);
extern int coll_point_inside_record_volume(void *, int);
extern void hero_record_play_counters(void);
extern u8 g_game_flag_table[];

/* Walks the entities of the group the object names (the group word is re-read for every
   test: the handlers may change it).  Each live, unflagged one that passes the screen
   against the two bounds is handed to the handler of its type.  Afterwards the follow-up is
   called unless the resident record passes the screen. */
void arena_update_group_enemies_pal(Moby *moby) {
    ArenaUpdateGroupEnemiesVars *state = moby->pvars;
    u16 *entry_ptr;
    Moby *member;
    u8 state_byte;

    FOR_EACH_ID(entry_ptr, 0x40) {
        member = g_moby_l02_pool + ((*entry_ptr & 0x7FFF) << 8);
        if (member == 0)
            break;
        state_byte = member->state;
        if (state_byte == 0xFE)
            continue;
        if (state_byte == 0xFD)
            continue;
        if (state_byte < 3)
            continue;
        if (member->flags & MOBY_NO_UPDATE)
            continue;
        if (coll_point_inside_record_volume(member->position, state->unk_80) == 0 &&
            coll_point_inside_record_volume(member->position, state->unk_7C) != 0)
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
    if (coll_point_inside_record_volume(&g_hero.motion, state->unk_7C) == 0)
        hero_record_play_counters();
}


extern void moby_set_state(char *, s32, s32);
extern char *g_matrix_l02_record_table __attribute__((sda));
extern int math_random_int_below(int);
extern void cam_end_override(char *);
extern void load_scene_chunk(int, int);
extern void vec_clear_128(void *);
extern int arena_get_challenge_save_index(int);
extern void hero_reset_position_and_direction(char *, float *, int, int);
extern void level_capture_checkpoint_state(void *, void *);
extern void script_queue_keyed_request(int, int);
extern int g_arena_l02_active_flag;
extern char *g_hero_position_records __attribute__((sda));
extern int g_arena_challenge_index __attribute__((sda));

/* Starts the actor: calls func_L02_00400650 with 0x25 plus a random pick below 2, sets state 1,
   releases the object held at +0xC0 and, by a per-slot flag, hands a vector whose third float
   is -1.59 or 2.16, with the matching 128-byte record, to func_L00_002B9D60; ends by setting
   D_L02_001AA1B0 to -1. */
void arena_cancel_challenge_menu_pal(Moby *moby) {
    ArenaCancelChallengeMenuVars *vars = moby->pvars;
    float facing[4];

    arena_start_announcer_message(moby, math_random_int_below(2) + 0x25);
    moby_set_state(moby, 1, -1);
    if (vars->unk_C0 != 0) {
        cam_end_override(vars->unk_C0);
        *(s32 *)&vars->unk_C0 = 0;
    }
    if (g_arena_l02_active_flag != 0)
        load_scene_chunk(0, vars->request_key);
    vec_clear_128(facing);
    if (g_game_flag_table[arena_get_challenge_save_index(0)] != 0) {
        facing[2] = -1.59f;
        hero_reset_position_and_direction(g_hero_position_records + vars->unk_74 * 128 + 0x30, facing, 0, 1);
    } else {
        facing[2] = 2.16f;
        hero_reset_position_and_direction(g_matrix_l02_record_table + vars->unk_78 * 128 + 0x30, facing, 0, 1);
    }
    level_capture_checkpoint_state(&g_hero.motion, ((char *)&g_hero + 0x80) + 0x10);
    arena_reset_group_enemies(moby);
    arena_match_active_count_a(moby, 0);
    arena_match_active_count_b(moby, 0);
    script_queue_keyed_request(vars->request_key, vars->request);
    g_arena_challenge_index = -1;
}

