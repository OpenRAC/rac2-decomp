#include "common.h"
#include "globals/scene_playback_state.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/animation.h"
#include "game/math.h"

/* level_update_objects_pal, the PAL copy of level_update_objects: the USA v2.00 C (a level test
   of 0x33 around the 0xFA0 objects' update, the object list read through a local base),
   where the 0xFA0 update's float goes from 0.061086535f to 0.07330384f (x 6/5) and the
   mode 7 timer test from 0x424 to 0x373 (x 5/6). */



extern ScenePlaybackState g_scene_playback_state_l03;
extern s32 g_current_map_index __attribute__((sda));
extern f32 g_object_scale SDATA(D_L03_001A9420);
extern s32 g_object_timer SDATA(D_L03_001A9424);
/* Four rows of three quadwords, filled from twelve joints of one object. */
extern VecQuad g_joint_world_matrices[][3];
extern void update_equipment_pieces_pal(void *);
extern void emit_scaled_object_particles_pal(void *);

/* Per-frame pass over the Endako objects: flags some, spins the 0xFA0 ones, and runs the map 3 sequence for objects 1 to 3. (PAL: 50 Hz timings) */
void level_update_objects_pal(void)
{
    Moby *object;
    s32 i;
    VecQuad copy_a, copy_b;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l03.count; i++) {
        u8 *base = (unsigned char *)&g_scene_playback_state_l03;
        object = *(u8 **)(base + i * 4 + 0x18C);
        if (object != 0 && object->oclass == 0xE29)
            object->flags |= 0x800;
        if (object->oclass == 0xD54)
            update_equipment_pieces_pal(object);
        if (object != 0 && object->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33) {
            u8 *vars = object->pvars;
            if (vars != 0)
                math_store_angle_update_result(object, vars + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
        }
    }
    if (g_current_map_index != LEVEL_ENDAKO)
        return;
    if ((u32)g_scene_playback_state_l03.selected < 3) {
        u8 *object2 = (u8 *)g_scene_playback_state_l03.objects[1];
        *(f32 *)(object2 + 0x2C) = *(f32 *)(*(u8 **)(object2 + 0x24) + 0x24) * g_object_scale;
    }
    if ((u32)g_scene_playback_state_l03.selected == 6)
        emit_scaled_object_particles_pal((u8 *)g_scene_playback_state_l03.objects[1]);
    if ((u32)g_scene_playback_state_l03.selected == 8)
        emit_scaled_object_particles_pal((u8 *)g_scene_playback_state_l03.objects[3]);
    if ((u32)g_scene_playback_state_l03.selected == 7 && g_scene_playback_state_l03.frame == 0x373) {
        u8 *target;
        s32 row, col, k_row;

        g_object_timer = g_scene_playback_state_l03.frame;
        target = (u8 *)g_scene_playback_state_l03.objects[2];
        for (row = 0; row < 4; row++)
            for (col = 0; col < 3; col++)
                moby_transform_joint_to_world(target, row * 3 + col, &g_joint_world_matrices[row][col]);
        for (k_row = 0; k_row < 4; k_row++) {
            VecQuad (*rows)[3] = g_joint_world_matrices;
            qcopy(&copy_a, rows[k_row]);
            qcopy(&copy_b, &rows[k_row][1]);
            qcopy(&copy_a, rows[k_row]);
            qcopy(&copy_b, &rows[k_row][2]);
        }
    }
}
