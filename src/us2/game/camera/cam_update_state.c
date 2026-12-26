#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
extern char g_active_camera[];
extern unsigned char g_cheat_flags[] __attribute__((sda));
extern void cam_update_scalar_transition(void);
extern void cam_update_second_scalar_transition(void);
extern void cam_select_coll_masks(void);
extern void cam_update_follow_hero(void);
extern int cam_update_active(void);
extern void cam_begin_mode_change(void *);
extern int stub_empty_21(void);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void mat_get_euler_angles(void *, void *);
extern void cam_update_shake(void *, int);
extern void cam_update_grounded(void);
extern void gfx_blend_fog_from_cam_region(void *);
extern void cam_update_fov_transition(void);

/* Updates the camera state each frame: copies the target object's vectors into it and rebuilds its derived vectors. */
void cam_update_state_us2(void) {
    char *cam = g_active_camera;
    char *target;
    char *p;
    char *q;
    char *r;

    *(int *)(cam + 0x404) = *(int *)(cam + 0x404) + 1;
    cam_update_scalar_transition();
    cam_update_second_scalar_transition();
    cam_select_coll_masks();
    cam_update_follow_hero();
    cam_update_active();
    target = *(char **)(cam + 0x190);
    if ((unsigned)(*(unsigned short *)(cam + 0x290) - 1) < 2)
        cam_begin_mode_change(*(void **)(cam + 0x194));
    if (*(short *)(cam + 0x290) == 3) {
        moby_test_and_snapshot(target);
    } else {
        qcopy(cam + 0x140, target + 0x30);
        qcopy(cam + 0x370, target);
        qcopy(cam + 0x380, target + 0x10);
        qcopy(cam + 0x390, target + 0x20);
    }
    if (stub_empty_21()) {
        p = g_active_camera + 0x140;
        qcopy(p, ((char *)&g_hero + 0x14D0));
        qcopy(p + 0x230, ((char *)&g_hero + 0x14D0) + 0x10);
        FastVecCross(p + 0x240, p + 0x230, ((char *)&g_hero + 0x14D0) - 0x14B0);
        vec_scale_to_length(p + 0x240, p + 0x240, 1.0f);
        FastVecCross(p + 0x250, p + 0x240, p + 0x230);
        vec_scale_to_length(p + 0x250, p + 0x250, 1.0f);
    }
    q = g_active_camera + 0x370;
    mat_get_euler_angles(q, q - 0x220);
    cam_update_shake(q - 0x210, 0);
    cam_update_shake(q - 0x200, 1);
    cam_update_shake(q - 0x1F0, 2);
    cam_update_grounded();
    gfx_blend_fog_from_cam_region(q - 0x230);
    if (g_cheat_flags[0])
        FastVecCross(q + 0x10, q + 0x20, q);
    cam_update_fov_transition();
    qzero(q + 0x50);
}
