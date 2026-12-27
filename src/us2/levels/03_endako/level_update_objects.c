#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/hero.h"

/* level_update_objects_us2, the USA v2.00 copy of level_update_objects: the same C, with quad_a
   level test (0x33) added around the 0xFA0 objects' update, and the moby list read
   through quad_a local base in byte offsets, which leaves no separate list-address add in
   the loop: loop.c then hoists 0xFA0 on its first pass and 0x33 on its second. */



extern ScenePlaybackState g_scene_playback_state_l03;
extern s32 g_current_map_index __attribute__((sda));
extern f32 g_object_scale SDATA(D_L03_001A9420);
extern s32 g_object_timer SDATA(D_L03_001A9424);
/* Four matrices of three quadwords, filled from twelve joints of one moby. */
extern VecQuad g_joint_world_matrices[][3];
extern void UpdateEquipmentPieces_us2(void *);

/* Per-frame pass over the level's objects: starts the startup animations, updates special objects, and drives the Endako intro objects and particles. */
void level_update_objects_us2(void)
{
    Moby *moby;
    s32 i;
    VecQuad quad_a, quad_b;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l03.count; i++) {
        u8 *base = (unsigned char *)&g_scene_playback_state_l03;
        moby = *(u8 **)(base + i * 4 + 0x18C);
        if (moby != 0 && moby->oclass == 0xE29)
            moby->flags |= 0x800;
        if (moby->oclass == 0xD54)
            UpdateEquipmentPieces_us2(moby);
        if (moby != 0 && moby->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33) {
            u8 *vars = moby->pvars;
            if (vars != 0)
                math_store_angle_update_result(moby, vars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
        }
    }
    if (g_current_map_index != LEVEL_ENDAKO)
        return;
    if ((u32)g_scene_playback_state_l03.selected < 3) {
        u8 *pose = (u8 *)g_scene_playback_state_l03.objects[1];
        *(f32 *)(pose + 0x2C) = *(f32 *)(*(u8 **)(pose + 0x24) + 0x24) * g_object_scale;
    }
    if ((u32)g_scene_playback_state_l03.selected == 6)
        EmitScaledObjectParticles((u8 *)g_scene_playback_state_l03.objects[1]);
    if ((u32)g_scene_playback_state_l03.selected == 8)
        EmitScaledObjectParticles((u8 *)g_scene_playback_state_l03.objects[3]);
    if ((u32)g_scene_playback_state_l03.selected == 7 && g_scene_playback_state_l03.frame == 0x424) {
        u8 *target;
        s32 row_index, col_index, i;

        g_object_timer = g_scene_playback_state_l03.frame;
        target = (u8 *)g_scene_playback_state_l03.objects[2];
        for (row_index = 0; row_index < 4; row_index++)
            for (col_index = 0; col_index < 3; col_index++)
                moby_transform_joint_to_world(target, row_index * 3 + col_index, &g_joint_world_matrices[row_index][col_index]);
        for (i = 0; i < 4; i++) {
            VecQuad (*matrices)[3] = g_joint_world_matrices;
            qcopy(&quad_a, matrices[i]);
            qcopy(&quad_b, &matrices[i][1]);
            qcopy(&quad_a, matrices[i]);
            qcopy(&quad_b, &matrices[i][2]);
        }
    }
}
