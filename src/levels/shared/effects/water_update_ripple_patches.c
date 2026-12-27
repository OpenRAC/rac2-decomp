#include "common.h"
#include "structs/moby.h"
#include "structs/water_pool.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/particles.h"
/* The -G8 sibling of hero_start_turn_sway_anim.c: this body reads the level's small-data angle
   g_water_ripple_offset_x through $gp, which needs -G8. */

extern f32 g_water_ripple_offset_x __attribute__((sda));
extern f32 g_water_ripple_offset_y;
extern CameraSystem g_camera_l04;
extern u8 g_camera_eye_l04[];

extern void func_3076D0(u32 a0, u32 a1);

/* advances every ripple patch of the record the object at +0x28 points to */
void water_update_ripple_patches(WaterBody *water) {
    WaterControl *control = water->moby->pvars;
    CameraSystem *table;
    f32 pos[4];
    s32 i;
    s32 nearby;

    if (control->first_tile < 0)
        return;
    if (control->tile_group == -1)
        return;

    i = control->first_tile;
    if (i >= water->tile_end)
        return;
    for (; i < water->tile_end; i++) {
        table = &g_camera_l04;
        nearby = 1;
        *(f32 *)((u8 *)&water->tiles[i] + 0x8) =
            water->moby->position[2];
        pos[0] = water->tiles[i].x + g_water_ripple_offset_x * 0.5f;
        pos[1] = water->tiles[i].y + g_water_ripple_offset_y * 0.5f;
        pos[2] = water->tiles[i].z;
        pos[3] = 22.6f;
        if (fast_bsphere_check(pos, 71.5f) == -1 ||
            fast_vec_dist(pos, g_camera_eye_l04) > 71.5f)
            nearby = 0;
        water->tiles[i].change_part =
            1.0f - IntToFloat(control->freeze_timer) / IntToFloat(60);
        if (nearby)
            water->tiles[i].blocks =
                water->tile_blocks[i];
        else
            water->tiles[i].blocks = 0;
        water->tiles[i].is_frozen = control->is_frozen;
        if (i == 0) {
            water_advance_ripple_step(water->tiles, water->tile_total);
            if ((u32)table->in_water != 0)
                func_3076D0(water->draw, water->moby);
            else
                gfx_add_draw_callback_first(water->draw, water->moby);
        }
    }
}
