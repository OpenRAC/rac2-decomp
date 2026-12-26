#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"

extern s32 g_enemy_freeze_flag;

extern u8 *g_arena_camera_table __attribute__((sda));

extern u8 g_game_flag_table[];

extern s32 g_arena_challenge_display_id __attribute__((sda));


extern s32 arena_queue_voice_line(u8 *, s32);

extern void arena_run_member_handlers(u8 *);

extern void moby_set_state(u8 *, s32, s32);

extern void cam_end_override(s32);

extern void load_scene_chunk(s32, void *);

extern void vec_clear_128(void *);

extern s32 arena_get_challenge_flag_index(s32);

extern void hero_reset_position_and_direction(s32, s32, s32, s32);

extern void level_capture_checkpoint_state(void *, void *);

extern void script_queue_keyed_request(void *, void *);

/* Restarts the actor's state machine, releases the level's helper objects and hands
   the state's slots to the two level handlers. */
/* Puts the arena back to its starting state after a challenge ends. */
void arena_reset_encounter(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    f32 position[4];

    arena_queue_voice_line(obj, 0x20);
    moby_set_state(obj, 1, -1);
    if (state->camera_guide != 0) {
        cam_end_override(state->camera_guide);
        state->camera_guide = 0;
    }
    if (g_enemy_freeze_flag != 0) {
        load_scene_chunk(0, state->request_key);
    }
    vec_clear_128(position);
    if (g_game_flag_table[arena_get_challenge_flag_index(1)] != 0) {
        position[2] = 2.16f;
        hero_reset_position_and_direction((s32)(g_arena_camera_table + (state->exit_cuboid << 7)) + 0x30, (s32)position, 0, 1);
    } else {
        position[2] = -2.52f;
        hero_reset_position_and_direction((s32)(g_arena_camera_table + (state->entry_cuboid << 7)) + 0x30, (s32)position, 0, 1);
    }
    level_capture_checkpoint_state(&g_hero.motion, g_hero.motion.rot);
    arena_run_member_handlers(obj);
    script_queue_keyed_request(state->request_key, state->request);
    g_arena_challenge_display_id = -1;

}
