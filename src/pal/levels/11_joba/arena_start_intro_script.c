#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/camera.h"
extern s32 g_arena_intro_script_handle_a __attribute__((sda));
extern s32 g_arena_intro_script_handle_b __attribute__((sda));
extern s32 g_arena_intro_script_handle_c __attribute__((sda));
extern s32 g_arena_intro_script_handle_d __attribute__((sda));
extern void SetCamera5Mode(s32, s32);
extern u8 g_camera_l11_position[];
extern u8 *g_moby_l11_table[3] __attribute__((sda));
extern u8 *g_group_id_lists[];
extern s32 g_tribe_group_limit __attribute__((sda));
extern u8 *D_L11_001B359C_abs[3] __attribute__((sda));
extern s32 arena_is_entity_far_in_direction(u8 *);
extern u8 *arena_get_center_point(u8 *);
extern s32 D_L11_001B35B8_1[] __attribute__((sda));
extern s32 moby_is_state_one_cleared_vars(u8 *);

/* arms the script bridge over the measured buffers and starts it on the shared slot */
void arena_start_intro_script_pal(void) {
    s32 buffer[4];
    vec_clear_128(buffer);
    SetCamera5Pose(&g_arena_intro_script_handle_c, &g_arena_intro_script_handle_d, 1, 0, 0);
    SetCamera5Mode(2, 0x12C);
    object_copy_vector_to_selected(&g_arena_intro_script_handle_a);
    cam_set_state_rotation(&g_arena_intro_script_handle_b);
}
