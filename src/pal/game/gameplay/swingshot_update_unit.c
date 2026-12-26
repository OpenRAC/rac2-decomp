#include "common.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/audio.h"

#include "structs/hero.h"
#include "structs/vector.h"
extern u32 g_pad_pressed_flags;
extern unsigned int stub_empty(int);
extern void stub_empty_12(int, int, float);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern int CollLine(void *, void *, int, void *, void *);
extern void gfx_register_world_draw_callback(void (*)(char *), char *);
extern void moby_transform_joint_to_world(void *, int, void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern s32 swingshot_hook_spawn_pal(s32 arg0, f32 fparg0);
extern void gfx_draw_wavy_link_strip(char *);


