#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* The three resident copy helpers in this unit need the grouped `lq`/`sq`
   profile with its scheduler barrier (-frac2-qcopy -frac2-qcopy-barrier). */


extern CameraSystem g_camera;
extern unsigned char g_cheat_mirrored_levels[] __attribute__((sda));
extern void cam_update_black_fade(void);
extern void cam_update_white_fade(void);
extern void cam_select_coll_masks(void);
extern void cam_update_follow_hero(void);
extern int cam_update_active(void);
extern void cam_begin_mode_change_pal(void *);
extern int stub_empty_21(void);
extern void cam_update_shake_pal(void *, int);
extern void cam_update_grounded(void);
extern void gfx_blend_fog_from_cam_region(void *);
extern void cam_update_fov_transition(void);

/* Updates the camera state each frame: copies the target object's vectors into it and rebuilds its derived vectors. */
void cam_update_state_pal(void) {
    CameraSystem *camera = &g_camera;
    Camera *target;
    char *vectors;
    char *tail;
    char *unused;

    camera->water_frames = camera->water_frames + 1;
    cam_update_black_fade();
    cam_update_white_fade();
    cam_select_coll_masks();
    cam_update_follow_hero();
    cam_update_active();
    target = camera->current;
    if ((unsigned)((unsigned short)camera->blend.phase - 1) < 2)
        cam_begin_mode_change_pal((void *)camera->previous);
    if (camera->blend.phase == 3) {
        moby_test_and_snapshot(target);
    } else {
        qcopy((char *)camera->pos, target->pos);
        qcopy((char *)camera->matrix[0], target);
        qcopy((char *)camera->matrix[1], target->basis[1]);
        qcopy((char *)camera->matrix[2], target->basis[2]);
    }
    if (stub_empty_21()) {
        vectors = g_camera.pos;
        qcopy(vectors, g_hero.view_pos);
        qcopy(vectors + 0x230, g_hero.view_dir);
        FastVecCross(vectors + 0x240, vectors + 0x230, ((char *)&g_hero + 0x14D0) - 0x14B0);
        vec_scale_to_length(vectors + 0x240, vectors + 0x240, 1.0f);
        FastVecCross(vectors + 0x250, vectors + 0x240, vectors + 0x230);
        vec_scale_to_length(vectors + 0x250, vectors + 0x250, 1.0f);
    }
    tail = (char *)g_camera.matrix[0];
    mat_get_euler_angles(tail, tail - 0x220);
    cam_update_shake_pal(tail - 0x210, 0);
    cam_update_shake_pal(tail - 0x200, 1);
    cam_update_shake_pal(tail - 0x1F0, 2);
    cam_update_grounded();
    gfx_blend_fog_from_cam_region(tail - 0x230);
    if (g_cheat_mirrored_levels[0])
        FastVecCross(tail + 0x10, tail + 0x20, tail);
    cam_update_fov_transition();
    qzero(tail + 0x50);
}
