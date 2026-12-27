#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
/* The -G8 sibling of hero_start_turn_sway_anim.c: this body reads the level's small-data angle
   g_water_ripple_offset_x through $gp, which needs -G8. */


extern f32 g_water_ripple_offset_x __attribute__((sda));
extern f32 g_water_ripple_offset_y;
extern CameraSystem g_camera_l04;
extern u8 g_camera_eye_l04[];

extern void func_3076D0(u32 a0, u32 a1);
extern void water_advance_ripple_step(u8 *a0, u32 a1);

/* advances every ripple patch of the record the object at +0x28 points to */
void water_update_ripple_patches(u8 *moby) {
    u8 *vars = *(u8 **)(*(u32 *)(moby + 0x28) + 0x68);
    CameraSystem *table;
    f32 pos[4];
    s32 i;
    s32 offset;
    s32 nearby;

    if (*(s32 *)(vars + 0x10) < 0)
        return;
    if (*(s32 *)(vars + 0x18) == -1)
        return;

    i = *(s32 *)(vars + 0x10);
    if (i >= *(s32 *)(moby + 0x4))
        return;
    offset = i * 0x1190;
    for (; i < *(s32 *)(moby + 0x4); i++, offset += 0x1190) {
        table = &g_camera_l04;
        nearby = 1;
        *(f32 *)((u8 *)(offset + *(s32 *)(moby + 0x8)) + 0x8) =
            *(f32 *)(*(u32 *)(moby + 0x28) + 0x18);
        pos[0] = *(f32 *)((u8 *)(offset + *(s32 *)(moby + 0x8)) + 0x0) + g_water_ripple_offset_x * 0.5f;
        pos[1] = *(f32 *)((u8 *)(offset + *(s32 *)(moby + 0x8)) + 0x4) + g_water_ripple_offset_y * 0.5f;
        pos[2] = *(f32 *)((u8 *)(offset + *(s32 *)(moby + 0x8)) + 0x8);
        pos[3] = 22.6f;
        if (fast_bsphere_check(pos, 71.5f) == -1 ||
            fast_vec_dist(pos, g_camera_eye_l04) > 71.5f)
            nearby = 0;
        *(f32 *)((u8 *)(offset + *(s32 *)(moby + 0x8)) + 0x4C) =
            1.0f - IntToFloat(*(s16 *)(vars + 0x16)) / IntToFloat(60);
        if (nearby)
            *(u16 *)((u8 *)(offset + *(s32 *)(moby + 0x8)) + 0x1E) =
                *(u16 *)(*(u8 **)(moby + 0x10) + i * 2);
        else
            *(u16 *)((u8 *)(offset + *(s32 *)(moby + 0x8)) + 0x1E) = 0;
        *(u32 *)((u8 *)(offset + *(s32 *)(moby + 0x8)) + 0x48) = *(u8 *)(vars + 0x14);
        if (i == 0) {
            water_advance_ripple_step(*(u8 **)(moby + 0x8), *(u32 *)(moby + 0x0));
            if ((u32)table->in_water != 0)
                func_3076D0(*(u32 *)(moby + 0x2C), *(u32 *)(moby + 0x28));
            else
                gfx_add_draw_callback_first(*(u32 *)(moby + 0x2C), *(u32 *)(moby + 0x28));
        }
    }
}
