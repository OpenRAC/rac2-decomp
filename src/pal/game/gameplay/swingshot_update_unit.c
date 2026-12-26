#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
typedef int TI128 __attribute__((mode(TI)));
extern u32 g_pad_pressed_flags;
extern unsigned int stub_empty(int);
extern unsigned int stub_empty_8(int, int);
extern void stub_empty_12(int, int, float);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern int CollLine(void *, void *, int, void *, void *);
extern void gfx_register_world_draw_callback(void (*)(char *), char *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern float fast_vec_dist(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void moby_transform_joint_to_world(void *, int, void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern int PlayMobySound(int, int, char *);
extern s32 swingshot_hook_spawn_pal(s32 arg0, f32 fparg0);
extern void gfx_draw_wavy_link_strip(char *);


