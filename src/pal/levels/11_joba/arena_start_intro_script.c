#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/camera.h"
extern s32 g_arena_intro_script_handle_a __attribute__((sda));
extern s32 g_arena_intro_script_handle_b __attribute__((sda));
extern s32 g_arena_intro_script_handle_c __attribute__((sda));
extern s32 g_arena_intro_script_handle_d __attribute__((sda));
extern void SetCamera5Mode(s32, s32);

/* arms the script bridge over the measured buffers and starts it on the shared slot */
void arena_start_intro_script_pal(void) {
    s32 buffer[4];
    vec_clear_128(buffer);
    SetCamera5Pose(&g_arena_intro_script_handle_c, &g_arena_intro_script_handle_d, 1, 0, 0);
    SetCamera5Mode(2, 0x12C);
    object_copy_vector_to_selected(&g_arena_intro_script_handle_a);
    cam_set_state_rotation(&g_arena_intro_script_handle_b);
}
