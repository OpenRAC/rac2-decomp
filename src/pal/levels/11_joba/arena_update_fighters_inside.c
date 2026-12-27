#include "common.h"
#include "structs/arena.h"
#include "structs/cuboid.h"
#include "structs/level_chunks.h"
#include "moby_classes.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/particles.h"

extern u8 g_moby_script_data_2_l11[];
extern u8 *g_moby_group_lists_l11[];
extern Moby *g_moby_pool_start_l11 __attribute__((section(".sdata")));
extern u8 *g_moby_group_lists_l11[];
extern Moby *g_moby_pool_start_l11;
extern void smasher_robot_deactivate(u8 *);
extern void flamethrower_robot_deactivate(u8 *);
extern void drone_reset_to_idle(u8 *);
extern void fighter_reset_to_idle(u8 *);
extern void enemy_reset_to_idle(u8 *);
extern void drone_kill_with_effects(u8 *);
extern Cuboid *g_cuboids_l11 __attribute__((sda));
extern s32 g_moby_group_count_l11[] __attribute__((sda));
#define FOR_EACH_ID(p, off) \
    for (p = (u16 *)D_L11_001FC420[*(s32 *)((u8 *)state + off)]; \
         (*(s32 *)((u8 *)state + off) & 0xFF) != 0xFF && *(s32 *)((u8 *)state + off) <= D_L11_001B35B8[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)D_L11_001FC420[*(s32 *)((u8 *)state + off)]); \
         p++)
extern s32 arena_is_target_outside(u8 *, u8 *, s32);
extern void security_robot_kill(u8 *, s32, s32);
extern s32 drone_is_state_at_least_four(u8 *);

/* Hands every entity of the object's group (state word 0xC0) that the shared test arena_is_target_outside
   accepts, and whose state byte is not 0xFE, 0xFD or below 3, to the handler of its class (the
   halfword at +0xAA); then runs the test once more on the entity g_hero holds at +0x2290. */
void arena_update_fighters_inside_pal(Moby *object) {
    u8 *state = object->pvars;
    u16 *cursor;
    Moby *member;

    FOR_EACH_ID(cursor, 0xC0) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        if (member->state == MOBY_FREE)
            continue;
        if (member->state == MOBY_DELETED)
            continue;
        if (member->state < 3)
            continue;
        if (arena_is_target_outside(object, member, 0) == 0)
            continue;
        switch (member->oclass) {
        case MOBY_CLASS_SECURITY_ROBOT:
            security_robot_kill(member, 0, 0);
            break;
        case MOBY_CLASS_SMASHER_ROBOT:
            moby_set_anim_type_three(member, 0, -1);
            smasher_robot_deactivate(member);
            break;
        case MOBY_CLASS_FLAMETHROWER_ROBOT:
            moby_set_anim_type_three(member, 0, -1);
            flamethrower_robot_deactivate(member);
            break;
        case MOBY_CLASS_DRONE:
            moby_set_anim_type_three(member, 0, -1);
            drone_reset_to_idle(member);
            break;
        case MOBY_CLASS_JOBA_COMBAT_ACTOR:
            moby_set_anim_type_three(member, 0, -1);
            part_queue_moby_for_glow(member, 0, fighter_reset_to_idle);
            break;
        case MOBY_CLASS_FLYING_ENEMY_2:
            moby_set_anim_type_three(member, 0, -1);
            enemy_reset_to_idle(member);
            break;
        case MOBY_CLASS_TUMBLE_AND_FIRE_STATES:
            if (drone_is_state_at_least_four(member))
                drone_kill_with_effects(member);
            break;
        }
    }
    if (arena_is_target_outside(object, g_hero.moby, 1))
        hero_record_death();
}


extern LevelChunks g_level_chunks_l11;
extern u8 g_game_flag_table[];
extern s32 g_arena_challenge_index_l11 __attribute__((sda));
extern s32 arena_queue_voice_line(u8 *, s32);
extern void arena_run_member_handlers_pal(u8 *);
extern void level_load_chunk_pal(s32, void *);
extern s32 arena_get_challenge_flag_index(s32);
extern void hero_reset_position_and_direction_pal(s32, f32 *, s32, s32);

/* Restarts the actor's state machine, releases the level's helper objects and hands
   the state's slots to the two level handlers. */
void arena_reset_encounter_pal(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    f32 buf[4];

    arena_queue_voice_line(obj, 0x20);
    moby_set_state(obj, 1, -1);
    if (state->camera_guide != 0) {
        cam_end_override(state->camera_guide);
        state->camera_guide = 0;
    }
    if (g_level_chunks_l11.current != 0) {
        level_load_chunk_pal(0, state->outside_music);
    }
    vec_clear_128(buf);
    if (g_game_flag_table[arena_get_challenge_flag_index(JOBA_CHALLENGE_INFILTRATOR)] != 0) {
        buf[2] = 2.16f;
        hero_reset_position_and_direction_pal(g_cuboids_l11[state->exit_cuboid].position, buf, 0, 1);
    } else {
        buf[2] = -2.52f;
        hero_reset_position_and_direction_pal(g_cuboids_l11[state->entry_cuboid].position, buf, 0, 1);
    }
    level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
    arena_run_member_handlers_pal(obj);
    script_queue_keyed_request(state->outside_music, state->outside_music_value);
    g_arena_challenge_index_l11 = -1;

}
