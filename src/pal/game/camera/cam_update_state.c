#include "include_asm.h"
#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The three resident copy helpers in this unit need the grouped `lq`/`sq`
   profile with its scheduler barrier (-frac2-qcopy -frac2-qcopy-barrier). */


extern char g_active_camera[];
extern unsigned char g_cheat_flags[] __attribute__((sda));
extern void cam_update_scalar_transition(void);
extern void cam_update_second_scalar_transition(void);
extern void cam_select_coll_masks(void);
extern void cam_update_follow_hero(void);
extern int cam_update_active(void);
extern void cam_begin_mode_change_pal(void *);
extern int stub_empty_21(void);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void mat_get_euler_angles(void *, void *);
extern void cam_update_shake_pal(void *, int);
extern void cam_update_grounded(void);
extern void gfx_blend_fog_from_cam_region(void *);
extern void cam_update_fov_transition(void);

/* Updates the camera state each frame: copies the target object's vectors into it and rebuilds its derived vectors. */
void cam_update_state_pal(void) {
    char *camera = g_active_camera;
    char *target;
    char *vectors;
    char *tail;
    char *unused;

    *(int *)(camera + 0x404) = *(int *)(camera + 0x404) + 1;
    cam_update_scalar_transition();
    cam_update_second_scalar_transition();
    cam_select_coll_masks();
    cam_update_follow_hero();
    cam_update_active();
    target = *(char **)(camera + 0x190);
    if ((unsigned)(*(unsigned short *)(camera + 0x290) - 1) < 2)
        cam_begin_mode_change_pal(*(void **)(camera + 0x194));
    if (*(short *)(camera + 0x290) == 3) {
        moby_test_and_snapshot(target);
    } else {
        qcopy(camera + 0x140, target + 0x30);
        qcopy(camera + 0x370, target);
        qcopy(camera + 0x380, target + 0x10);
        qcopy(camera + 0x390, target + 0x20);
    }
    if (stub_empty_21()) {
        vectors = g_active_camera + 0x140;
        qcopy(vectors, (g_hero.view_pos));
        qcopy(vectors + 0x230, g_hero.view_dir);
        FastVecCross(vectors + 0x240, vectors + 0x230, ((char *)&g_hero + 0x14D0) - 0x14B0);
        vec_scale_to_length(vectors + 0x240, vectors + 0x240, 1.0f);
        FastVecCross(vectors + 0x250, vectors + 0x240, vectors + 0x230);
        vec_scale_to_length(vectors + 0x250, vectors + 0x250, 1.0f);
    }
    tail = g_active_camera + 0x370;
    mat_get_euler_angles(tail, tail - 0x220);
    cam_update_shake_pal(tail - 0x210, 0);
    cam_update_shake_pal(tail - 0x200, 1);
    cam_update_shake_pal(tail - 0x1F0, 2);
    cam_update_grounded();
    gfx_blend_fog_from_cam_region(tail - 0x230);
    if (g_cheat_flags[0])
        FastVecCross(tail + 0x10, tail + 0x20, tail);
    cam_update_fov_transition();
    qzero(tail + 0x50);
}
