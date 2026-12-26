#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"

extern void *moby_find_record_by_handle_id(int target);
extern void cam_switch_active(void *target);
extern int cam_follow_update_target(void *target, void *a1);
extern void vec_copy5_blend_first(void *target, void *a1, f32 f12);
extern void moby_zero_five_words(void *target);
extern void cam_l00_init_blend_values_2(void *target);

/* Each helper accesses this five-float prefix only; the complete global
 * object extent remains unknown. GP access is proved independently by the
 * retail call sites, rather than inferred from this partial view size. */
typedef struct { f32 values[5]; } BlendPrefix;
extern BlendPrefix g_cam_follow_default_blend_a __attribute__((sda));
extern BlendPrefix g_cam_follow_default_blend_b __attribute__((sda));
extern BlendPrefix g_cam_follow_default_blend_c __attribute__((sda));

extern s16 g_cam_follow_state_flag __attribute__((nosda));

/* Creates a new camera that follows the given target and sets up its starting blend values. Returns the new camera. */
void *cam_follow_create(u8 *target) {
    u8 *target_obj = target;
    Camera *camera;
    u8 *state;
    f32 zero;

    camera = moby_find_record_by_handle_id(6);
    g_cam_follow_state_flag = 0;
    cam_switch_active(camera);
    cam_follow_update_target(camera, target_obj);
    state = camera->state_buf;
    qcopy(state + 0xB0, state + 0x80);
    zero = 0.0f;
    vec_copy5_blend_first(state + 0x14, &g_cam_follow_default_blend_a, zero);
    vec_copy5_blend_first(&camera->type_data[16], state + 0x14, zero);
    cam_l00_init_blend_values_2(camera);
    *(int *)(state + 0x9C) = 1;
    vec_copy5_blend_first(state + 0x28, &g_cam_follow_default_blend_b, zero);
    vec_copy5_blend_first(state + 0x3C, &g_cam_follow_default_blend_c, zero);
    moby_zero_five_words(state + 0x50);
    return camera;
}
