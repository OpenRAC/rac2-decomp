#include "common.h"
#include "moby_classes.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/particles.h"
#include "globals/scene_objects.h"

/* feltzin_init_scene_objects_us2, the v2.00 copy of feltzin_init_scene_objects: the same C, with a new test of
   g_current_map_index against 0x33 before the class 0xFA0 update. class_id holds its constant before
   the load, so loop.c's lifetime test hoists it in the first pass, ahead of the array giv. */

extern void ship_update_parts_us2(char *);

extern ScenePlaybackState g_scene_playback_state_l05;
extern char g_scene_spawn_entries[];
extern int g_current_map_index __attribute__((sda));

/* Level setup pass: tweaks flags on a few scenery objects and, in the intro cutscene, spawns sparks around a target object. (USA v2.00) */
void feltzin_init_scene_objects_us2(void)
{
    float pos[4] __attribute__((aligned(16)));
    union {
        float matrix[12];
        struct { float dest[4], delta[4]; } vectors;
    } scratch __attribute__((aligned(16)));
    int i;
    Moby *obj;
    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l05.count; i++) {
        Moby *current = g_scene_playback_state_l05.objects[i];
        if (current && current->oclass == MOBY_CLASS_SCENE_ACTOR)
            current->flags |= 0x800;
        if (current->oclass == MOBY_CLASS_PLAYER_SHIP) ship_update_parts_us2(current);
        if (current) {
            int class_id = 0xFA0;
            if (current->oclass == class_id && g_current_map_index != 0x33) {
                char *state = current->pvars;
                if (state) moby_pulse_glow(current, state + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
            }
        }
    }
    if (g_current_map_index != LEVEL_FELTZIN_SYSTEM || g_scene_playback_state_l05.selected) return;
    obj = g_scene_playback_state_l05.objects[2];
    if (g_scene_playback_state_l05.frame == 0x62) {
        vec_fast_to_int_helper(obj->cur_frame_data + 0x10, scratch.matrix);
        quaternion_to_rotation_basis(scratch.matrix, obj->rot_rows);
        moby_compute_local_point(obj, pos, 4.0f, 3.0f, 5.0f);
        part_spawn_shockwave_burst(pos, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 1.5f);
        moby_compute_local_point(obj, pos, 9.0f, 4.0f, 4.0f);
        part_spawn_shockwave_burst(pos, 35, 50, 30, 30, 30, 50, 1, 1, 1, 1, 1.0f);
    }
    if ((unsigned int)(g_scene_playback_state_l05.frame - 0x29) < 0x72 && !math_random_int_below(4)) {
        float sign = 1.0f;
        float *entry;
        if (math_random_int_below(2)) sign = -1.0f;
        entry = (float *)(g_scene_spawn_entries + math_random_int_below(3) * 32);
        moby_compute_local_point(obj, pos, entry[0], entry[1], entry[2]);
        moby_compute_local_point(obj, scratch.vectors.dest, entry[4], entry[5], entry[6]);
        scratch.vectors.dest[0] += math_random_signed_float_range(0.5f, 1.5f);
        scratch.vectors.dest[1] += math_random_signed_float_range(0.5f, 1.5f);
        scratch.vectors.dest[2] += math_random_signed_float_range(0.5f, 1.5f);
        FastVecSub(scratch.vectors.delta, scratch.vectors.dest, pos);
        vec_scale_to_length(scratch.vectors.delta, scratch.vectors.delta, PER_SEC(70));
        moby_spawn_shot_effect(obj, pos, scratch.vectors.delta, 0x46BE20, 0x327814, 1, 0, 1, sign);
    }
}
