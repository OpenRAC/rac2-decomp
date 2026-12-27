#include "common.h"
#include "moby_classes.h"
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
extern void ship_update_parts_us2(void *);

/* Per-frame pass over the level's objects: starts the startup animations, updates special objects, and drives the Endako intro objects and particles. */
void level_update_objects_us2(void)
{
    Moby *object;
    s32 i;
    VecQuad a, b;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l03.count; i++) {
        u8 *base = (unsigned char *)&g_scene_playback_state_l03;
        object = *(u8 **)(base + i * 4 + 0x18C);
        if (object != 0 && object->oclass == MOBY_CLASS_SCENE_ACTOR)
            object->flags |= 0x800;
        if (object->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts_us2(object);
        if (object != 0 && object->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33) {
            u8 *vars = object->pvars;
            if (vars != 0)
                moby_pulse_glow(object, vars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
        }
    }
    if (g_current_map_index != LEVEL_ENDAKO)
        return;
    if ((u32)g_scene_playback_state_l03.selected < 3) {
        Moby *main_object = g_scene_playback_state_l03.objects[1];
        main_object->scale = main_object->pclass->scale * g_object_scale;
    }
    if ((u32)g_scene_playback_state_l03.selected == 6)
        EmitScaledObjectParticles(g_scene_playback_state_l03.objects[1]);
    if ((u32)g_scene_playback_state_l03.selected == 8)
        EmitScaledObjectParticles(g_scene_playback_state_l03.objects[3]);
    if ((u32)g_scene_playback_state_l03.selected == 7 && g_scene_playback_state_l03.frame == 0x424) {
        u8 *target;
        s32 row, col, k;

        g_object_timer = g_scene_playback_state_l03.frame;
        target = g_scene_playback_state_l03.objects[2];
        for (row = 0; row < 4; row++)
            for (col = 0; col < 3; col++)
                moby_transform_joint_to_world(target, row * 3 + col, &g_joint_world_matrices[row][col]);
        for (k = 0; k < 4; k++) {
            VecQuad (*rows)[3] = g_joint_world_matrices;
            qcopy(&a, rows[k]);
            qcopy(&b, &rows[k][1]);
            qcopy(&a, rows[k]);
            qcopy(&b, &rows[k][2]);
        }
    }
}
