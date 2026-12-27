#include "common.h"
#include "structs/cuboid.h"
#include "structs/level_chunks.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/hero.h"

extern LevelChunks g_level_chunks_l11;

extern Cuboid *g_cuboids_l11 __attribute__((sda));

extern u8 g_game_flag_table[];

extern s32 g_arena_challenge_index_l11 __attribute__((sda));


extern s32 arena_queue_voice_line(u8 *, s32);

extern void arena_run_member_handlers(u8 *);


extern s32 arena_get_challenge_flag_index(s32);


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
    if (g_level_chunks_l11.current != 0) {
        load_scene_chunk(0, state->request_key);
    }
    vec_clear_128(position);
    if (g_game_flag_table[arena_get_challenge_flag_index(1)] != 0) {
        position[2] = 2.16f;
        hero_reset_position_and_direction(g_cuboids_l11[state->exit_cuboid].position, (s32)position, 0, 1);
    } else {
        position[2] = -2.52f;
        hero_reset_position_and_direction(g_cuboids_l11[state->entry_cuboid].position, (s32)position, 0, 1);
    }
    level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
    arena_run_member_handlers(obj);
    script_queue_keyed_request(state->request_key, state->request);
    g_arena_challenge_index_l11 = -1;

}
